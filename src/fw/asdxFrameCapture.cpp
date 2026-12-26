//-----------------------------------------------------------------------------
// File : asdxFrameCapture.h
// Desc : Frame Capture.
// Copyright(c) Project Asura. All right reserved.
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Includes
//-----------------------------------------------------------------------------
#include <cassert>
#include <exception>
#include <memory>
#include <fnd/asdxLogger.h>
#include <gfx/asdxDevice.h>
#include <fw/asdxFrameCapture.h>

#include "../../external/fpng/src/fpng.h"
#include "../../external/fpng/src/fpng.cpp"


namespace {

//-----------------------------------------------------------------------------
//      リードバックテクスチャを生成します.
//-----------------------------------------------------------------------------
bool CreateReadBackBuffer
(
    uint32_t                        width,
    uint32_t                        height,
    asdx::RefPtr<ID3D12Resource>&   resource,
    uint32_t&                       rowPitch
)
{
    auto* device = asdx::GetD3D12Device();

    D3D12_RESOURCE_DESC textureDesc = {};
    textureDesc.Dimension           = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    textureDesc.Width               = width;
    textureDesc.Height              = height;
    textureDesc.DepthOrArraySize    = 1;
    textureDesc.MipLevels           = 1;
    textureDesc.Format              = DXGI_FORMAT_R8G8B8A8_UNORM;
    textureDesc.SampleDesc.Count    = 1;
    textureDesc.Layout              = D3D12_TEXTURE_LAYOUT_UNKNOWN;

    UINT   rowCount     = 0;
    UINT64 rowSize      = 0;
    UINT64 resourceSize = 0;
    D3D12_PLACED_SUBRESOURCE_FOOTPRINT footprint = {};
    device->GetCopyableFootprints(
        &textureDesc, 0, 1, 0, &footprint, &rowCount, &rowSize, &resourceSize);

    D3D12_RESOURCE_DESC bufferDesc = {};
    bufferDesc.Dimension        = D3D12_RESOURCE_DIMENSION_BUFFER;
    bufferDesc.Alignment        = D3D12_DEFAULT_RESOURCE_PLACEMENT_ALIGNMENT;
    bufferDesc.Width            = resourceSize;
    bufferDesc.Height           = 1;
    bufferDesc.DepthOrArraySize = 1;
    bufferDesc.MipLevels        = 1;
    bufferDesc.Format           = DXGI_FORMAT_UNKNOWN;
    bufferDesc.SampleDesc.Count = 1;
    bufferDesc.Layout           = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;

    D3D12_HEAP_PROPERTIES heapProps = {};
    heapProps.Type = D3D12_HEAP_TYPE_READBACK;

    const auto hr = device->CreateCommittedResource(
        &heapProps,
        D3D12_HEAP_FLAG_NONE,
        &bufferDesc,
        D3D12_RESOURCE_STATE_COPY_DEST,
        nullptr,
        IID_PPV_ARGS(resource.GetAddress()));
    if (FAILED(hr))
    {
        ELOGA("Error : Readback buffer creation failed. errcode = 0x%x", hr);
        return false;
    }

    rowPitch = footprint.Footprint.RowPitch;
    return true;
}

} // namespace

namespace asdx {

///////////////////////////////////////////////////////////////////////////////
// FrameCapture class
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      デストラクタです.
//-----------------------------------------------------------------------------
FrameCapture::~FrameCapture()
{ Term(); }

//-----------------------------------------------------------------------------
//      初期化処理を行います.
//-----------------------------------------------------------------------------
bool FrameCapture::Init(uint32_t width, uint32_t height)
{
    // PNGライブラリ初期化.
    fpng::fpng_init();

    m_Width                     = width;
    m_Height                    = height;
    m_FrameIndex                = 0;
    m_PendingFrameIndex         = 0;
    m_CaptureTargetIndex        = 0;
    m_LastRenderedReadBackIndex = 0;
    m_CapturePending            = false;
    m_HasRenderedFrame          = false;

    for (auto i=0u; i<_countof(m_ReadBackTexture); ++i)
    {
        if (!CreateReadBackBuffer(width, height, m_ReadBackTexture[i], m_RowPitch))
        { return false; }

    #if defined(DEBUG) || defined(_DEBUG)
        wchar_t name[32] = {};
        swprintf_s(name, L"ReadBackTexture%u", i);
        m_ReadBackTexture[i]->SetName(name);
    #endif
    }

    assert(m_ThreadPool == nullptr);
    if (!asdx::CreateThreadPool(1, &m_ThreadPool))
    {
        ELOG("Error : Capture export thread pool creation failed.");
        return false;
    }

    return true;
}

//-----------------------------------------------------------------------------
//      終了処理を行います.
//-----------------------------------------------------------------------------
void FrameCapture::Term()
{
    // PNG 出力タスクが完了してから、スレッドプールを解放する。
    if (m_ThreadPool != nullptr)
    {
        // タスクは CPU readback 済みの画素データだけを使う。
        m_ThreadPool->Wait();
        m_ThreadPool->Release();
        m_ThreadPool = nullptr;
    }
}

//-----------------------------------------------------------------------------
//      コピーコマンドを実行します.
//-----------------------------------------------------------------------------
void FrameCapture::RecordReadback
(
    ID3D12GraphicsCommandList*  pCommandList,
    ID3D12Resource*             pSrcResource
)
{
    if (pCommandList == nullptr || pSrcResource == nullptr)
    {
        ELOG("Error : Invalid argument for readback copy recording.");
        return;
    }

    auto pDstResource = m_ReadBackTexture[m_CaptureTargetIndex].GetPtr();
    assert(pDstResource != nullptr);

    D3D12_TEXTURE_COPY_LOCATION dst = {};
    dst.Type                                = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;
    dst.pResource                           = pDstResource;
    dst.PlacedFootprint.Footprint.Width     = m_Width;
    dst.PlacedFootprint.Footprint.Height    = m_Height;
    dst.PlacedFootprint.Footprint.Depth     = 1;
    dst.PlacedFootprint.Footprint.RowPitch  = m_RowPitch;
    dst.PlacedFootprint.Footprint.Format    = DXGI_FORMAT_R8G8B8A8_UNORM;

    D3D12_TEXTURE_COPY_LOCATION src = {};
    src.Type                = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
    src.pResource           = pSrcResource;
    src.SubresourceIndex    = 0;

    D3D12_BOX box = {};
    box.right   = m_Width;
    box.bottom  = m_Height;
    box.back    = 1;

    pCommandList->CopyTextureRegion(&dst, 0, 0, 0, &src, &box);
}

//-----------------------------------------------------------------------------
//      フレームをコマンドキューへ投入したことを記録します.
//-----------------------------------------------------------------------------
void FrameCapture::OnFrameSubmitted()
{
    m_LastRenderedReadBackIndex = m_CaptureTargetIndex;
    m_HasRenderedFrame = true;
    m_CaptureTargetIndex = (m_CaptureTargetIndex + 1) % _countof(m_ReadBackTexture);
}

//-----------------------------------------------------------------------------
//      キャプチャーを予約します.
//-----------------------------------------------------------------------------
bool FrameCapture::RequestCapture()
{
    if (!m_HasRenderedFrame || m_CapturePending)
    { return false; }

    m_PendingFrameIndex = m_FrameIndex++;
    m_CapturePending = true;
    return true;
}

//-----------------------------------------------------------------------------
//      キャプチャー予約が存在するか確認します.
//-----------------------------------------------------------------------------
bool FrameCapture::HasPendingCapture() const
{ return m_CapturePending; }

//-----------------------------------------------------------------------------
//      次に描画するフレーム番号を取得します.
//-----------------------------------------------------------------------------
uint32_t FrameCapture::GetFrameIndex() const
{ return m_FrameIndex; }

//-----------------------------------------------------------------------------
//      キャプチャー処理を行います.
//-----------------------------------------------------------------------------
bool FrameCapture::Capture(uint32_t readBackIndex, uint32_t frameIndex)
{
    if (readBackIndex >= _countof(m_ReadBackTexture) || m_ThreadPool == nullptr)
    { return false; }

    auto pResource = m_ReadBackTexture[readBackIndex].GetPtr();
    if (pResource == nullptr)
    { return false; }

    // 呼び出し元が GPU 完了を確認済みのため、ここで readback を済ませ、resource の再利用を可能にする.
    auto pixels = std::make_shared<std::vector<uint8_t>>();

    // CPUリソースからリードバックしてピクセルデータをコピー.
    {
        const auto rowSize = static_cast<size_t>(m_Width) * 4;
        pixels->resize(rowSize * m_Height);

        D3D12_RANGE readRange = { 0, static_cast<SIZE_T>(m_RowPitch) * m_Height };
        uint8_t* mapped = nullptr;
        auto hr = pResource->Map(0, &readRange, reinterpret_cast<void**>(&mapped));
        if (FAILED(hr))
        {
            ELOGA("Error : Readback resource Map failed. errcode = 0x%x", hr);
            return false;
        }

        for (auto row=0u; row<m_Height; ++row)
        {
            std::memcpy(
                pixels->data() + static_cast<size_t>(row) * rowSize,
                mapped + static_cast<size_t>(row) * m_RowPitch,
                rowSize);
        }

        D3D12_RANGE writtenRange = { 0, 0 };
        pResource->Unmap(0, &writtenRange);
    }

    // 重いエンコード・保存だけをバックグラウンドへ渡す。shared_ptr のみをコピーし画素複製を避ける。
    const auto width  = m_Width;
    const auto height = m_Height;
    m_ThreadPool->Push([pixels, frameIndex, width, height]()
    {
        ExportCapture(*pixels, width, height, frameIndex);
    });

    return true;
}

//-----------------------------------------------------------------------------
//      GPU 完了後に予約済みキャプチャーを処理します.
//-----------------------------------------------------------------------------
void FrameCapture::ProcessPendingCapture()
{
    if (!m_CapturePending)
    { return; }

    // 呼び出し元が直前の fence wait を完了しているため、このスロットは CPU から安全に読める。
    if (!Capture(m_LastRenderedReadBackIndex, m_PendingFrameIndex))
    { ELOGA("Error : Failed to read back capture frame %u.", m_PendingFrameIndex); }

    m_CapturePending = false;
}

//-----------------------------------------------------------------------------
//      キャプチャー結果を出力します.
//-----------------------------------------------------------------------------
void FrameCapture::ExportCapture
(
    const std::vector<uint8_t>& pixels,
    uint32_t                    width,
    uint32_t                    height,
    uint32_t                    frameIndex
)
{
    std::vector<uint8_t> encoded;
    if (!fpng::fpng_encode_image_to_memory(pixels.data(), width, height, 4, encoded))
    {
        ELOGA("Error : PNG encoding failed for frame %u.", frameIndex);
        return;
    }

    char path[16] = {};
    sprintf_s(path, "%03u.png", frameIndex);

    FILE* pFile = nullptr;
    auto err = fopen_s(&pFile, path, "wb");
    if (err != 0 || pFile == nullptr)
    {
        ELOGA("Error : Failed to open capture output '%s'.", path);
        return;
    }

    fwrite(encoded.data(), 1, encoded.size(), pFile);
    fclose(pFile);
    pFile = nullptr;
}

} // namespace asdx