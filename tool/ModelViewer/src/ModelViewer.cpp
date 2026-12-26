//-----------------------------------------------------------------------------
// File : ModelViewer.cpp
// Desc : Model Viewer.
// Copyright(c) Project Asura. All right reserved.
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Includes
//-----------------------------------------------------------------------------
#include <ModelViewer.h>
#include <fnd/asdxMacro.h>
#include <fnd/asdxLogger.h>
#include <fnd/asdxMisc.h>
#include <fnd/asdxPath.h>
#include <fnd/asdxFileIO.h>
#include <edit/asdxGuiMgr.h>
#include <gfx/asdxPresetState.h>
#include <res/asdxResTexture.h>
#include "ModelConverter.h"
#include "MotionConverter.h"
#include "TextureConverter.h"


namespace {

//-----------------------------------------------------------------------------
// Shaders
//-----------------------------------------------------------------------------
#include "../res/shaders/Compiled/MeshVS.inc"
#include "../res/shaders/Compiled/MeshPS.inc"

#include "../res/shaders/Compiled/ModelVS.inc"
#include "../res/shaders/Compiled/ModelPS.inc"

enum ROOT_PARAM
{
    ROOT_PARAM_B0,  // SceneParam.
    ROOT_PARAM_B1,  // ModelParam.
    ROOT_PARAM_B2,  // MaterialParam.

    ROOT_PARAM_T0,  // WorldMatrix
    ROOT_PARAM_T1,  // MatrixPallets.

    ROOT_PARAM_T5,  // DFG.
    ROOT_PARAM_T6,  // DiffuseLD.
    ROOT_PARAM_T7,  // SpecularLD.

    ROOT_PARAM_T10,  // BaseColor
    ROOT_PARAM_T11,  // Normal
    ROOT_PARAM_T12,  // ORM
    ROOT_PARAM_T13,  // Emissive.
    ROOT_PARAM_T14,  // Reserved0.
    ROOT_PARAM_T15,  // Reserved1.

    MAX_ROOT_PARAM_COUNT,
};


static const D3D12_INPUT_ELEMENT_DESC InputElements[] = {
    { "POSITION"   , 0, DXGI_FORMAT_R32G32B32_FLOAT   , 0, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
    { "NORMAL"     , 0, DXGI_FORMAT_R32G32B32_FLOAT   , 1, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
    { "TANGENT"    , 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 2, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
    { "TEXCOORD"   , 0, DXGI_FORMAT_R32G32_FLOAT      , 3, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
    { "COLOR"      , 0, DXGI_FORMAT_R8G8B8A8_UNORM    , 4, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
    { "BONEINDEX"  , 0, DXGI_FORMAT_R32G32B32A32_UINT , 5, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
    { "BONEWEIGHT" , 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 6, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
};
static const uint32_t kStaticMeshElementCount   = 5;
static const uint32_t kSkeletalMeshElementCount = 7;

///////////////////////////////////////////////////////////////////////////////
// ParamScene structure
///////////////////////////////////////////////////////////////////////////////
struct alignas(256) ParamScene
{
    asdx::Matrix4x4 View;
    asdx::Matrix4x4 Proj;
    asdx::Vector3   CameraPos;
    float           FieldOfView;
    float           NearClip;
    float           FarClip;
    float           TargetWidth;
    float           TargetHeight;
};

///////////////////////////////////////////////////////////////////////////////
// LineVertex structure
///////////////////////////////////////////////////////////////////////////////
struct LineVertex
{
    asdx::Vector3   Position;     //!< 位置座標です.
    asdx::Unorm4    Color;        //!< 頂点カラーです.

    LineVertex()
    { /* DO_NOTHING */ }

    LineVertex(const asdx::Vector3& position, const asdx::Vector4& color)
    : Position(position)
    , Color   (color)
    { /* DO_NOTHING */ }
};

} // namespace


///////////////////////////////////////////////////////////////////////////////
// ModelViewer class
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      コンストラクタです.
//-----------------------------------------------------------------------------
ModelViewer::ModelViewer()
: asdx::App(L"ModelViewer", 1920, 1080, nullptr, nullptr, nullptr)
, m_ModelTranslation(0.0f, 0.0f, 0.0f)
, m_ModelRotation   (0.0f, 0.0f, 0.0f)
, m_ModelScale      (1.0f, 1.0f, 1.0f)
{
    m_SwapChainFormat    = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
    m_DepthStencilFormat = DXGI_FORMAT_D32_FLOAT;

    m_ClearColor[0] = 0.1f;
    m_ClearColor[1] = 0.1f;
    m_ClearColor[2] = 0.1f;
    m_ClearColor[3] = 1.0f;

    m_DeviceDesc.MaxShaderResourceCount = 8192;
    m_DeviceDesc.MaxSamplerCount        = 128;
    m_DeviceDesc.MaxColorTargetCount    = 256;
    m_DeviceDesc.MaxDepthTargetCount    = 256;

#if ASDX_DEBUG
    m_DeviceDesc.EnableDebug   = true;
    m_DeviceDesc.EnableCapture = true;
#endif
}

//-----------------------------------------------------------------------------
//      デストラクタです.
//-----------------------------------------------------------------------------
ModelViewer::~ModelViewer()
{
}

//-----------------------------------------------------------------------------
//      初期化処理を行います.
//-----------------------------------------------------------------------------
bool ModelViewer::OnInit()
{
    auto pDevice = asdx::GetD3D12Device();

    m_GfxCmdList.Reset();
    auto pCmd = m_GfxCmdList.GetD3D12CommandList();

    // GUIマネージャの初期化処理.
    {
        if (!asdx::GuiMgr::Instance().Init(pCmd, m_hWnd, m_Width, m_Height, m_SwapChainFormat, nullptr))
        {
            ELOGA("Error : GuiMgr::Init() Failed.");
            return false;
        }
    }

    // ルートシグニチャの生成.
    {
        D3D12_DESCRIPTOR_RANGE ranges[9] = {};
        asdx::InitRangeAsSRV(ranges[0], 5);
        asdx::InitRangeAsSRV(ranges[1], 6);
        asdx::InitRangeAsSRV(ranges[2], 7);

        asdx::InitRangeAsSRV(ranges[3], 10);
        asdx::InitRangeAsSRV(ranges[4], 11);
        asdx::InitRangeAsSRV(ranges[5], 12);
        asdx::InitRangeAsSRV(ranges[6], 13);
        asdx::InitRangeAsSRV(ranges[7], 14);
        asdx::InitRangeAsSRV(ranges[8], 15);

        D3D12_ROOT_PARAMETER params[MAX_ROOT_PARAM_COUNT] = {};
        asdx::InitAsCBV(params[ROOT_PARAM_B0], 0, D3D12_SHADER_VISIBILITY_ALL);
        asdx::InitAsConstants(params[ROOT_PARAM_B1], 1, 4, D3D12_SHADER_VISIBILITY_ALL);
        asdx::InitAsCBV(params[ROOT_PARAM_B2], 2, D3D12_SHADER_VISIBILITY_ALL);
        asdx::InitAsSRV(params[ROOT_PARAM_T0], 0, D3D12_SHADER_VISIBILITY_ALL);
        asdx::InitAsSRV(params[ROOT_PARAM_T1], 1, D3D12_SHADER_VISIBILITY_VERTEX);

        asdx::InitAsTable(params[ROOT_PARAM_T5], 1, &ranges[0], D3D12_SHADER_VISIBILITY_PIXEL);
        asdx::InitAsTable(params[ROOT_PARAM_T6], 1, &ranges[1], D3D12_SHADER_VISIBILITY_PIXEL);
        asdx::InitAsTable(params[ROOT_PARAM_T7], 1, &ranges[2], D3D12_SHADER_VISIBILITY_PIXEL);

        asdx::InitAsTable(params[ROOT_PARAM_T10], 1, &ranges[3], D3D12_SHADER_VISIBILITY_PIXEL);
        asdx::InitAsTable(params[ROOT_PARAM_T11], 1, &ranges[4], D3D12_SHADER_VISIBILITY_PIXEL);
        asdx::InitAsTable(params[ROOT_PARAM_T12], 1, &ranges[5], D3D12_SHADER_VISIBILITY_PIXEL);
        asdx::InitAsTable(params[ROOT_PARAM_T13], 1, &ranges[6], D3D12_SHADER_VISIBILITY_PIXEL);
        asdx::InitAsTable(params[ROOT_PARAM_T14], 1, &ranges[7], D3D12_SHADER_VISIBILITY_PIXEL);
        asdx::InitAsTable(params[ROOT_PARAM_T15], 1, &ranges[8], D3D12_SHADER_VISIBILITY_PIXEL);

        D3D12_ROOT_SIGNATURE_DESC desc = {};
        desc.NumParameters      = _countof(params);
        desc.pParameters        = params;
        desc.NumStaticSamplers  = _countof(asdx::Preset::StaticSamplers);
        desc.pStaticSamplers    = asdx::Preset::StaticSamplers;
        desc.Flags              = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;

        if (!asdx::InitRootSignature(pDevice, &desc, m_RootSignature.GetAddress()))
        {
            ELOGA("Error : InitRootSignature() Failed.");
            return false;
        }
    }

    // パイプラインステートの生成,
    {
        D3D12_GRAPHICS_PIPELINE_STATE_DESC desc = {};
        desc.pRootSignature                 = m_RootSignature.GetPtr();
        desc.VS                             = { MeshVS, sizeof(MeshVS) };
        desc.PS                             = { MeshPS, sizeof(MeshPS) };
        desc.BlendState                     = asdx::Preset::Opaque;
        desc.SampleMask                     = D3D12_DEFAULT_SAMPLE_MASK;
        desc.RasterizerState                = asdx::Preset::CullNone;
        desc.DepthStencilState              = asdx::Preset::DepthReadWrite;
        desc.InputLayout.NumElements        = kStaticMeshElementCount;
        desc.InputLayout.pInputElementDescs = InputElements;
        desc.PrimitiveTopologyType          = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
        desc.NumRenderTargets               = 1;
        desc.RTVFormats[0]                  = m_SwapChainFormat;
        desc.DSVFormat                      = m_DepthStencilFormat;
        desc.SampleDesc.Count               = 1;
        desc.SampleDesc.Quality             = 0;

        if (!m_OpaqueState.StaticModel.Init(&desc))
        {
            ELOGA("Error : PipelineStateManager::Create() Failed.");
            return false;
        }

        desc.BlendState         = asdx::Preset::AlphaBlend;
        desc.DepthStencilState  = asdx::Preset::DepthReadOnly;
        if (!m_AlphaBlendState.StaticModel.Init(&desc))
        {
            ELOGA("Error : PipelineStateManager::Create() Failed.");
            return false;
        }

        desc.BlendState         = asdx::Preset::Opaque;
        desc.RasterizerState    = asdx::Preset::Wireframe;
        desc.DepthStencilState  = asdx::Preset::DepthReadWrite;
        if (!m_WireframeState.StaticModel.Init(&desc))
        {
            ELOGA("Error : PipelineStateManager::Create() Failed.");
            return false;
        }
    }

    // パイプラインステートの生成,
    {
        D3D12_GRAPHICS_PIPELINE_STATE_DESC desc = {};
        desc.pRootSignature                 = m_RootSignature.GetPtr();
        desc.VS                             = { ModelVS, sizeof(ModelVS) };
        desc.PS                             = { ModelPS, sizeof(ModelPS) };
        desc.BlendState                     = asdx::Preset::Opaque;
        desc.SampleMask                     = D3D12_DEFAULT_SAMPLE_MASK;
        desc.RasterizerState                = asdx::Preset::CullNone;
        desc.DepthStencilState              = asdx::Preset::DepthReadWrite;
        desc.InputLayout.NumElements        = kSkeletalMeshElementCount;
        desc.InputLayout.pInputElementDescs = InputElements;
        desc.PrimitiveTopologyType          = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
        desc.NumRenderTargets               = 1;
        desc.RTVFormats[0]                  = m_SwapChainFormat;
        desc.DSVFormat                      = m_DepthStencilFormat;
        desc.SampleDesc.Count               = 1;
        desc.SampleDesc.Quality             = 0;

        if (!m_OpaqueState.SkeletalModel.Init(&desc))
        {
            ELOGA("Error : PipelineStateManager::Create() Failed.");
            return false;
        }

        desc.BlendState         = asdx::Preset::AlphaBlend;
        desc.DepthStencilState  = asdx::Preset::DepthReadOnly;
        if (!m_AlphaBlendState.SkeletalModel.Init(&desc))
        {
            ELOGA("Error : PipelineStateManager::Create() Failed.");
            return false;
        }

        desc.BlendState         = asdx::Preset::Opaque;
        desc.RasterizerState    = asdx::Preset::Wireframe;
        desc.DepthStencilState  = asdx::Preset::DepthReadWrite;
        if (!m_WireframeState.SkeletalModel.Init(&desc))
        {
            ELOGA("Error : PipelineStateManager::Create() Failed.");
            return false;
        }
    }

    for(auto i=0; i<2; ++i)
    {
        if (!m_SceneCB[i].Init(sizeof(ParamScene)))
        {
            ELOGA("Error : ConstantBuffer::Init() Failed.");
            return false;
        }
    }

    m_Camera.Init(
        asdx::Vector3(0.0f, 0.0f, 5.0f),
        asdx::Vector3(0.0f, 0.0f, 0.0f),
        asdx::Vector3(0.0f, 1.0f, 0.0f),
        0.1f,
        10000.0f);

    if (!m_ShapeStates.Init(m_SwapChainFormat, m_DepthStencilFormat))
    {
        ELOGA("Error : ShapeStates::Init() Failed.");
        return false;
    }

    if (!m_ShapeParams.Init(UINT16_MAX))
    {
        ELOGA("Error : ShapeParams::Init() Failed.");
        return false;
    }

    if (!m_BoneShape.Init(1.0f, 0.25f))
    {
        ELOGA("Error : BoneShape::Init() Failed.");
        return false;
    }

    if (!m_SphereShape.Init(1.0f, 20))
    {
        ELOGA("Error : SphereShape::Init() Failed.");
        return false;
    }

    if (!m_LineRenderer.Init(12 * UINT16_MAX, m_SwapChainFormat, DXGI_FORMAT_UNKNOWN))
    {
        ELOGA("Error : LineRenderer::Init() Failed.");
        return false;
    }

    if (!CreateAxis(100.0f))
    {
        ELOGA("Error : CreateAxis() Failed.");
        return false;
    }

    if (!CreateGrid(1.0f, 200))
    {
        ELOGA("Error : CreateGrid() Failed.");
        return false;
    }

    if (!m_SkyContext.Init())
    {
        ELOGA("Error : SkyContext::Init() Failed.");
        return false;
    }

    if (!m_SkyBoxPS.Init(m_SkyContext, m_SwapChainFormat))
    {
        ELOGA("Error : SkyBoxPS::Init() Failed.");
        return false;
    }

    if (!m_SkySpherePS.Init(m_SkyContext, m_SwapChainFormat))
    {
        ELOGA("Error : SkySpherePS::Init() Failed.");
        return false;
    }

    // DFGテクスチャのロード.
    {
        asdx::fs::path path;
        if (!asdx::SearchFilePath("../../../res/textures/env_brdf.tga", path))
        {
            ELOGA("Error : File Not Found.");
            return false;
        }

        CreateTexture(path.string().c_str(), &m_DFG);
    }

    // EnvMapのロード.
    {
        asdx::fs::path path;
        if (!asdx::SearchFilePath("../res/textures/treasure_island.env.dds", path))
        {
            ELOGA("Error : File Not Found.");
            return false;
        }

        m_PathEnvMap = path.filename().string();
        CreateTexture(path.string().c_str(),&m_EnvMap);
    }

    // DiffuseLDテクスチャのロード.
    {
        asdx::fs::path path;
        if (!asdx::SearchFilePath("../res/textures/treasure_island.d.dds", path))
        {
            ELOGA("Error : File Not Found.");
            return false;
        }

        m_PathDiffuseLD = path.filename().string();
        CreateTexture(path.string().c_str(), &m_DiffuseLD);
    }

    // SpecularLDテクスチャのロード.
    {
        asdx::fs::path path;
        if (!asdx::SearchFilePath("../res/textures/treasure_island.s.dds", path))
        {
            ELOGA("Error : File Not Found.");
            return false;
        }

        m_PathSpecularLD = path.filename().string();
        CreateTexture(path.string().c_str(), &m_SpecularLD);
    }

    // デフォルトマテリアルを生成.
    {
        asdx::ResBasicMaterialParam param = {};
        param.BaseColor     = asdx::Float3(1.0f, 1.0f, 1.0f);
        param.Alpha         = 1.0f;
        param.Occlusion     = 1.0f;
        param.Roughness     = 1.0f;
        param.Metalness     = 1.0f;
        param.Ior           = 1.0f;
        param.Emissive      = asdx::Float3(0.0f, 0.0f, 0.0f);
        param.AlphaCutOff   = 0.0f;

        asdx::StringView views[4] = {
            "default.OpaqueWhite",
            "default.Normal",
            "default.Orm",
            "default.TransparentBlack",
        };

        asdx::ResMaterial res;
        res.Shader    = "DefaultPS";
        res.AlphaMode = asdx::AlphaMode::Opaque;
        res.CullMode  = asdx::CullMode::Back;
        res.Buffer    = asdx::ArrayView<uint8_t>(reinterpret_cast<uint8_t*>(&param), sizeof(param));
        res.Textures  = asdx::ArrayView<asdx::StringView>(views, 4);

        if (!asdx::Material::Create(res, m_DefaultMaterial.GetAddress()))
        {
            ELOGA("Error : Default Material Create Failed.");
            return false;
        }
    }

    // コマンドの記録を終了.
    pCmd->Close();

    // セットアップコマンド実行.
    {
        // グラフィックスキューを取得.
        auto pGraphicsQueue = asdx::GetGraphicsQueue();

        // コマンドを実行.
        if (asdx::TextureManager::Instance().HasCommand())
        {
            auto pTextureCmd = asdx::TextureManager::Instance().Swap();

            ID3D12CommandList* pCmds[] = { pCmd, pTextureCmd };
            pGraphicsQueue->Execute(_countof(pCmds), pCmds);
        }
        else
        {
            ID3D12CommandList* pCmds[] = { pCmd };
            pGraphicsQueue->Execute(_countof(pCmds), pCmds);
        }

        // 待機点を発行.
        m_FrameWaitPoint = pGraphicsQueue->Signal();

        // 完了を待機.
        pGraphicsQueue->Sync(m_FrameWaitPoint);
    }

    return true;
}

//-----------------------------------------------------------------------------
//      終了処理を行います.
//-----------------------------------------------------------------------------
void ModelViewer::OnTerm()
{
    m_LineRenderer.Term();
    m_MotionPlayer.Term();

    m_SphereShape.Term();
    m_BoneShape  .Term();
    m_ShapeParams.Term();
    m_ShapeStates.Term();

    for(auto i=0; i<2; ++i)
    {
        m_SceneCB[i].Term();
        m_WorldMatrixBuffer[i].Term();
        m_MatrixPalletBuffer[i].Term();
    }

    m_OpaqueState    .Reset();
    m_AlphaBlendState.Reset();

    m_WireframeState.Reset();

    m_RootSignature.Reset();

    m_Model.Reset();

    for(size_t i=0; i<m_Materials.size(); ++i)
    {
        m_Materials[i].Reset();
    }
    m_Materials.clear();
    m_EditMaterials.clear();
    m_DefaultMaterial.Reset();

    m_AxisVertexBuffer.Term();
    m_GridVertexBuffer.Term();

    m_SkyBoxPS   .Term();
    m_SkySpherePS.Term();
    m_SkyContext .Term();

    m_ModelBinary.clear();

    asdx::SafeRelease(m_EnvMap);
    asdx::SafeRelease(m_DiffuseLD);
    asdx::SafeRelease(m_SpecularLD);
    asdx::SafeRelease(m_DFG);

    // GUIマネージャの終了処理.
    asdx::GuiMgr::Instance().Term();
}

//-----------------------------------------------------------------------------
//      フレーム遷移処理です.
//-----------------------------------------------------------------------------
void ModelViewer::OnFrameMove(const asdx::App::FrameEventArgs& args)
{
    auto pCmd = m_GfxCmdList.Reset();

    auto root = m_MotionBinary.GetRootTransform();
    m_MotionPlayer.Update(float(args.ElapsedTimeSec), root);

    asdx::GuiMgr::Instance().Update(m_Width, m_Height);

    m_LineRenderer.Reset();

    ImGuizmo::BeginFrame();
    ImGuizmo::SetImGuiContext(ImGui::GetCurrentContext());

    // 情報表示.
    DrawModelInfo();
 
    // ギズモを描画.
    auto modelWorld = asdx::Matrix4x3::CreateIdentity();
    DrawGizmo(modelWorld);

    // コンテキストメニューを描画.
    DrawContextMenu(pCmd);

    // バウンディングスフィア描画.
    DrawBoundingSphere(modelWorld);

    // ボーン描画.
    DrawBones(modelWorld * root);

    // プロパティウィンドウを描画.
    DrawPropertyWindow();

    // ライセンスポップアップを描画.
    DrawLisence();

    // 射影行列を計算.
    constexpr auto fov = asdx::ToRadian(37.5f);
    const auto aspect = float(m_Width) / float(m_Height);
    m_Proj = asdx::Matrix4x4::CreatePerspectiveFieldOfView(fov, aspect, m_Camera.GetNearClip(), m_Camera.GetFarClip());

    // シェイプ用のカメラ行列を設定.
    m_ShapeStates.SetViewProj(m_Camera.GetView(), m_Proj);

    // スカイ用カメラ行列を更新.
    auto skyProj = asdx::Matrix4x4::CreatePerspectiveFieldOfView(fov, aspect, 1.0f, 10.0f);
    m_SkyContext.UpdateBuffer(m_Camera.GetView(), skyProj);

    // 定数バッファを更新.
    {
        auto idx = GetCurrentBackBufferIndex();

        auto param = m_SceneCB[idx].MapAs<ParamScene>();
        assert(param != nullptr);

        param->View         = m_Camera.GetView();
        param->Proj         = m_Proj;
        param->CameraPos    = m_Camera.GetPosition();
        param->FieldOfView  = fov;
        param->NearClip     = m_Camera.GetNearClip();
        param->FarClip      = m_Camera.GetFarClip();
        param->TargetWidth  = float(m_Width);
        param->TargetHeight = float(m_Height);

        m_SceneCB[idx].Unmap();
    }

    if (!!m_Model)
    {
        auto idx = GetCurrentBackBufferIndex();
        const auto& skeleton = m_Model->GetSkeleton();

        auto isSkeletal = (m_MotionBinary.GetClipCount() > 0) && skeleton.HasBone();

        // 行列パレットバッファ更新
        if (isSkeletal)
        {
            if (m_MatrixPalletBuffer[idx].GetResource() != nullptr)
            {
                auto& mtx = m_MotionPlayer.GetMatrixPalettes();
                auto  ptr = m_MatrixPalletBuffer[idx].Map();
                memcpy(ptr, mtx.data(), sizeof(asdx::Matrix4x3) * mtx.size());
                m_MatrixPalletBuffer[idx].Unmap();
            }
        }

        // ワールド行列バッファ更新.
        {
            auto worlds = m_WorldMatrixBuffer[idx].MapAs<asdx::Matrix4x3>();

            auto batchCount = m_Model->GetMeshBatchCount();
            size_t offset = 0;
            for(auto i=0u; i<batchCount; ++i)
            {
                const auto& batch = m_Model->GetMeshBatch(i);
                auto instanceCount = batch.Instances.size();
                for(auto j=0u; j<instanceCount; ++j)
                {
                    auto& instance = batch.Instances[j];
                    worlds[offset + j] = modelWorld * instance.Transform;
                }

                offset += instanceCount;
            }

            m_WorldMatrixBuffer[idx].Unmap();
        }
    }
}

//-----------------------------------------------------------------------------
//      フレーム描画処理です.
//-----------------------------------------------------------------------------
void ModelViewer::OnFrameRender(const asdx::App::FrameEventArgs& args)
{
    auto idx = GetCurrentBackBufferIndex();

    auto pCmd = m_GfxCmdList.GetD3D12CommandList();

    // 書き込み状態に遷移.
    m_ColorTarget[idx].ChangeState(pCmd, D3D12_RESOURCE_STATE_RENDER_TARGET);

    // レンダーターゲット設定.
    auto handleRTV = m_ColorTarget[idx].GetCpuHandleRTV();
    auto handleDSV = m_DepthTarget.GetCpuHandleDSV();
    pCmd->OMSetRenderTargets(1, &handleRTV, FALSE, &handleDSV);
    pCmd->ClearRenderTargetView(handleRTV, m_ClearColor, 0, nullptr);
    pCmd->ClearDepthStencilView(handleDSV, D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0, 0, nullptr);
    pCmd->RSSetViewports(1, &m_Viewport);
    pCmd->RSSetScissorRects(1, &m_ScissorRect);

    // スカイ描画.
    DrawSky(pCmd);

    // グリッド描画.
    DrawGrid(pCmd);

    // 軸描画.
    DrawAxis(pCmd);

    // モデルを描画
    if (m_ModelInfo.MeshCount > 0)
    {
        auto addressParam = m_ShapeParams.Update();

        pCmd->SetGraphicsRootSignature(m_RootSignature.GetPtr());

        const auto& skeleton = m_Model->GetSkeleton();

        auto isSkeletal = (m_MotionBinary.GetClipCount() > 0) 
            && skeleton.HasBone()
            && (m_MatrixPalletBuffer[idx].GetResource() != nullptr);

        pCmd->SetGraphicsRootConstantBufferView(ROOT_PARAM_B0, m_SceneCB[idx].GetGpuAddress());
        pCmd->SetGraphicsRootShaderResourceView(ROOT_PARAM_T0, m_WorldMatrixBuffer[idx].GetGpuAddress());
        pCmd->SetGraphicsRoot32BitConstants(ROOT_PARAM_B1, 1, &m_DrawMode, 1);
        pCmd->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        pCmd->SetGraphicsRootDescriptorTable(ROOT_PARAM_T5, m_DFG->GetHandleGPU());
        pCmd->SetGraphicsRootDescriptorTable(ROOT_PARAM_T6, m_DiffuseLD->GetHandleGPU());
        pCmd->SetGraphicsRootDescriptorTable(ROOT_PARAM_T7, m_SpecularLD->GetHandleGPU());

        if (isSkeletal)
        { pCmd->SetGraphicsRootShaderResourceView(ROOT_PARAM_T1, m_MatrixPalletBuffer[idx].GetGpuAddress()); }

        auto batchCount = m_Model->GetMeshInstanceCount();
        auto offset = 0u;
        for(auto i=0u; i<batchCount; ++i)
        {
            const auto& batch = m_Model->GetMeshBatch(i);
            auto meshIds = batch.Meshes;

            uint32_t matrixId = offset;

            pCmd->SetGraphicsRoot32BitConstants(ROOT_PARAM_B1, 1, &matrixId, 0);
            auto instanceCount = batch.Instances.size();

            for(auto j=0u; j<meshIds.size(); ++j)
            {
                const auto& mesh = m_Model->GetMesh(meshIds[j]);
                //if (!mesh->IsVisible())
                //    continue;

                const asdx::Material* pMaterial = m_DefaultMaterial.GetPtr();
                auto materialId = mesh.GetMaterialId();
                if (materialId != UINT32_MAX && !m_Materials.empty())
                {
                    auto mat = m_Materials[materialId].GetPtr();
                    if (mat != nullptr)
                        pMaterial = mat;
                }

                const auto alphaMode = pMaterial->GetAlphaMode();

                if (isSkeletal)
                {
                    if (m_EnableWireframe)
                    { m_WireframeState.SkeletalModel.SetState(pCmd); }
                    else if (alphaMode == asdx::AlphaMode::Opaque || alphaMode == asdx::AlphaMode::Mask)
                    { m_OpaqueState.SkeletalModel.SetState(pCmd); }
                    else if (alphaMode == asdx::AlphaMode::Blend)
                    { m_AlphaBlendState.SkeletalModel.SetState(pCmd); }
                }
                else
                {
                    if (m_EnableWireframe)
                    { m_WireframeState.StaticModel.SetState(pCmd); }
                    else if (alphaMode == asdx::AlphaMode::Opaque || alphaMode == asdx::AlphaMode::Mask)
                    { m_OpaqueState.StaticModel.SetState(pCmd); }
                    else if (alphaMode == asdx::AlphaMode::Blend)
                    { m_AlphaBlendState.StaticModel.SetState(pCmd); }
                }

                pCmd->SetGraphicsRootConstantBufferView(ROOT_PARAM_B2,  pMaterial->GetBuffer().GetGpuAddress());
                pCmd->SetGraphicsRootDescriptorTable   (ROOT_PARAM_T10, pMaterial->GetTexture(0)->GetHandleGPU());
                pCmd->SetGraphicsRootDescriptorTable   (ROOT_PARAM_T11, pMaterial->GetTexture(1)->GetHandleGPU());
                pCmd->SetGraphicsRootDescriptorTable   (ROOT_PARAM_T12, pMaterial->GetTexture(2)->GetHandleGPU());
                pCmd->SetGraphicsRootDescriptorTable   (ROOT_PARAM_T13, pMaterial->GetTexture(3)->GetHandleGPU());

                pCmd->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
                asdx::DrawMesh(pCmd, &mesh, uint32_t(instanceCount), isSkeletal);
            }

            offset += uint32_t(instanceCount);
        }

        if (m_DrawBoundingSphere)
        {
            m_ShapeStates.ApplyTranslucentState(pCmd);
            pCmd->SetGraphicsRootShaderResourceView(asdx::ShapeStates::SRV0, addressParam);

            for(size_t i=0; i<m_Model->GetMeshCount(); ++i)
            {
                uint32_t index = uint32_t(i);
                pCmd->SetGraphicsRoot32BitConstant(asdx::ShapeStates::CBV3, index, 0);
                m_SphereShape.Draw(pCmd);
            }

            {
                uint32_t index = uint32_t(m_Model->GetMeshCount());
                pCmd->SetGraphicsRoot32BitConstant(asdx::ShapeStates::CBV3, index, 0);
                m_SphereShape.Draw(pCmd);
            }
        }
    }

    if (m_DrawBones || m_DrawAxis)
    {
        auto addr = m_ShapeStates.GetBufferAddress();
        m_LineRenderer.SetPipelineState(pCmd);
        pCmd->SetGraphicsRootConstantBufferView(0, addr);
        m_LineRenderer.Draw(pCmd);
    }

    // GUIを描画.
    asdx::GuiMgr::Instance().Draw(pCmd);

    // 表示状態に遷移.
    m_ColorTarget[idx].ChangeState(pCmd, D3D12_RESOURCE_STATE_PRESENT);

    // コマンド記録終了.
    pCmd->Close();

    // コマンドを実行.
    {
        auto pGraphicsQueue = asdx::GetGraphicsQueue();

        // 前フレームの描画の完了を待機.
        if (m_FrameWaitPoint.IsValid())
        { pGraphicsQueue->Sync(m_FrameWaitPoint); }

        // コマンドを実行.
        if (asdx::TextureManager::Instance().HasCommand())
        {
            auto pTextureCmd = asdx::TextureManager::Instance().Swap();

            ID3D12CommandList* pCmds[] = { pCmd, pTextureCmd };
            pGraphicsQueue->Execute(_countof(pCmds), pCmds);
        }
        else
        {
            ID3D12CommandList* pCmds[] = { pCmd };
            pGraphicsQueue->Execute(_countof(pCmds), pCmds);
        }

        // 待機点を発行.
        m_FrameWaitPoint = pGraphicsQueue->Signal();
    }

    Present(1);

    asdx::FrameSync();
}

//-----------------------------------------------------------------------------
//      リサイズ処理です.
//-----------------------------------------------------------------------------
void ModelViewer::OnResize(const asdx::App::ResizeEventArgs& args)
{
}

//-----------------------------------------------------------------------------
//      キー処理です.
//-----------------------------------------------------------------------------
void ModelViewer::OnKey(const asdx::App::KeyEventArgs& args)
{
    asdx::GuiMgr::Instance().OnKey(args.KeyCode, args.IsKeyDown, args.IsAltDown);

    m_Camera.OnKey(args.KeyCode, args.IsKeyDown, args.IsAltDown);

    // 文字入力を誤検知しないようにチェック.
    auto itemActive = ImGui::IsAnyItemFocused() || ImGui::IsAnyItemActive();

    if (args.IsKeyDown)
    {
        switch(args.KeyCode)
        {
        // 移動ツール.
        case 'W':
            {
                if (!itemActive)
                {
                    if (m_EnableGuizmo && m_GuizmoOperation == ImGuizmo::OPERATION::TRANSLATE)
                    { m_EnableGuizmo = false; }
                    else
                    {
                        m_EnableGuizmo    = true;
                        m_GuizmoOperation = ImGuizmo::OPERATION::TRANSLATE;
                    }
                }
            }
            break;

        // 回転ツール.
        case 'E':
            {
                if (!itemActive)
                {
                    if (m_EnableGuizmo && m_GuizmoOperation == ImGuizmo::OPERATION::ROTATE)
                    { m_EnableGuizmo = false; }
                    else
                    {
                        m_EnableGuizmo    = true;
                        m_GuizmoOperation = ImGuizmo::OPERATION::ROTATE;
                    }
                }
            }
            break;

        // スケールツール.
        case 'R':
            {
                if (!itemActive)
                {
                    if (m_EnableGuizmo && m_GuizmoOperation == ImGuizmo::OPERATION::SCALE)
                    { m_EnableGuizmo = false; }
                    else
                    {
                        m_EnableGuizmo    = true;
                        m_GuizmoOperation = ImGuizmo::OPERATION::SCALE;
                    }
                }
            }
            break;

        // ワールド行列リセット.
        case 'Z':
            {
                if (!itemActive)
                {
                    m_ModelTranslation  = asdx::Vector3(0.0f, 0.0f, 0.0f);
                    m_ModelRotation     = asdx::Vector3(0.0f, 0.0f, 0.0f);
                    m_ModelScale        = asdx::Vector3(1.0f, 1.0f, 1.0f);
                    m_EnableGuizmo      = false;
                }
            }
            break;

        // ワイヤーフレーム.
        case '4':
            {
                m_EnableWireframe = true;
            }
            break;

        // シェーディング
        case '5':
            {
                m_EnableWireframe = false;
            }
            break;

        default:
            break;
        }
    }
}

//-----------------------------------------------------------------------------
//      マウス処理です.
//-----------------------------------------------------------------------------
void ModelViewer::OnMouse(const asdx::App::MouseEventArgs& args)
{
    if (args.IsAltDown)
    {
        m_Camera.OnMouse(
            args.X,
            args.Y,
            args.WheelDelta,
            args.IsDownL,
            args.IsDownR,
            args.IsDownM,
            args.IsDownX1,
            args.IsDownX2);
    }
    else
    {
        asdx::GuiMgr::Instance().OnMouse(
            args.X, args.Y, args.WheelDelta, args.IsDownL, args.IsDownM, args.IsDownR);
    }
}

//-----------------------------------------------------------------------------
//      タイピング処理です.
//-----------------------------------------------------------------------------
void ModelViewer::OnTyping(uint32_t keyCode)
{
    asdx::GuiMgr::Instance().OnTyping(keyCode);
}

//-----------------------------------------------------------------------------
//      ファイルドロップ時の処理です.
//-----------------------------------------------------------------------------
void ModelViewer::OnDrop(const wchar_t** dropFiles, uint32_t fileCount)
{
    if (dropFiles == nullptr || fileCount == 0)
        return;

    // 最初の1つだけ処理する.
    auto path = asdx::fs::path(dropFiles[0]);
    auto baseDir = path.parent_path().string();

    Binary modelBinary;
    if (path.extension().string() == ".mdb")
    {
        if (asdx::LoadA(path.string().c_str(), modelBinary))
        {
            // モデルパスをカレントディレクトリに変更に.
            m_ModelBaseDir = baseDir;

            m_ModelBinary = std::move(modelBinary);

            RecreateModel();
        }
    }
    else
    {
        if (ModelConverter::Convert(path.string().c_str(), true, true, modelBinary))
        {
            // モデルパスをカレントディレクトリに変更に.
            m_ModelBaseDir = baseDir;

            m_ModelBinary = std::move(modelBinary);

            RecreateModel();
        }
    }
}

//-----------------------------------------------------------------------------
//      ファイルメニュー処理です.
//-----------------------------------------------------------------------------
void ModelViewer::MenuFile(ID3D12GraphicsCommandList* pCmd)
{
    // モデルファイルを開く.
    if (ImGui::MenuItem(asdx::ToChar(u8"モデルファイルを開く")))
    { LoadModel(); }

    if (!m_ModelBinary.empty())
    {
        if (ImGui::MenuItem(asdx::ToChar(u8"名前を付けてモデルを保存")))
        {
            const char* filter = "Project Asura Model Binary (*.mdb)\0*.mdb\0\0";
            std::string base;
            std::string ext = ".mdb";

            asdx::fs::path path;
            if (asdx::SaveFileDlg(filter, path))
            {
                m_ModelOutputPath = path.string();
                SaveModelBinary(m_ModelOutputPath.c_str());
            }
        }

        if (!m_ModelOutputPath.empty())
        {
            if (ImGui::MenuItem(asdx::ToChar(u8"モデルを上書き保存")))
            { SaveModelBinary(m_ModelOutputPath.c_str()); }
        }
    }

    ImGui::Separator();

    // モーションファイルを開く.
    if (ImGui::MenuItem(asdx::ToChar(u8"モーションファイルを開く")))
    { LoadMotion(); }
}

//-----------------------------------------------------------------------------
//      表示メニュー処理です.
//-----------------------------------------------------------------------------
void ModelViewer::MenuView()
{
    ImGui::Checkbox(asdx::ToChar(u8"プロパティウィンドウ"), &m_ShowProperty);
    ImGui::Checkbox(asdx::ToChar(u8"情報パネル"), &m_ShowInfo);
}

//-----------------------------------------------------------------------------
//      ヘルプメニュー処理です.
//-----------------------------------------------------------------------------
void ModelViewer::MenuHelp()
{
    // バージョン情報.
    if (ImGui::MenuItem(asdx::ToChar(u8"バージョン情報")))
    {
        asdx::InfoDlg("Version Info",
            "ModelViewer ver 0.1\n"
            "Build 0.1\n"
            "Copyright(c) Project Asura.");
    }

    // ライセンス情報.
    if (ImGui::MenuItem(asdx::ToChar(u8"ライセンス情報")))
    {
        m_ShowLisence = true;
    }
}

//-----------------------------------------------------------------------------
//      モデルを再生成します.
//-----------------------------------------------------------------------------
void ModelViewer::RecreateModel()
{
    asdx::Model* pModel = nullptr;
    std::vector<asdx::RefPtr<asdx::Material>> materials;

    // モデルを生成をします.
    {
        std::vector<uint8_t> copyBinary = m_ModelBinary;
        asdx::ModelBinary bin;
        bin.Load(std::move(copyBinary));

        if (!asdx::Model::Create(bin, asdx::BUFFER_OPTION_NONE, &pModel))
        {
            ELOGA("Error : Model::Create() Failed.");
            return;
        }
    }

    // マテリアルを生成します.
    {
        auto count = pModel->GetMaterialCount();
        if (count > 0)
        {
            materials.resize(count);
            m_EditMaterials.resize(count);
            for(size_t i=0; i<count; ++i)
            {
                auto hash = pModel->GetMaterial(i);
                auto name = pModel->FindName(hash);

                if (name.IsNullOrEmpty())
                    continue;

                auto matPath = m_ModelBaseDir + "\\materials\\" + name.c_str() + ".mtb";
                Binary materialBinary;

                // マテリアルバイナリがあるかどうかチェック.
                if (!asdx::LoadA(matPath.c_str(), materialBinary))
                    continue;

                asdx::MaterialBinary bin;
                bin.Load(std::move(materialBinary), m_ModelBaseDir.c_str());

                auto res = bin.GetResource();

                const auto param = reinterpret_cast<const EditMaterialParam*>(res.Buffer.data());

                m_EditMaterials[i].Shader               = res.Shader.c_str();
                m_EditMaterials[i].AlphaMode            = res.AlphaMode;
                m_EditMaterials[i].CullMode             = res.CullMode;
                m_EditMaterials[i].Param.BaseColor      = param->BaseColor;
                m_EditMaterials[i].Param.Alpha          = param->Alpha;
                m_EditMaterials[i].Param.Occlusion      = param->Occlusion;
                m_EditMaterials[i].Param.Roughness      = param->Roughness;
                m_EditMaterials[i].Param.Metalness      = param->Metalness;
                m_EditMaterials[i].Param.Ior            = param->Ior;
                m_EditMaterials[i].Param.Emissive       = param->Emissive;
                m_EditMaterials[i].Param.AlphaCutOff    = param->AlphaCutOff;

                m_EditMaterials[i].Textures.resize(4);
                m_EditMaterials[i].Textures[MaterialConverter::kBaseColorMapIndex]  = res.Textures[MaterialConverter::kBaseColorMapIndex].c_str();
                m_EditMaterials[i].Textures[MaterialConverter::kNormalMapIndex]     = res.Textures[MaterialConverter::kNormalMapIndex].c_str();
                m_EditMaterials[i].Textures[MaterialConverter::kOrmMapIndex]        = res.Textures[MaterialConverter::kOrmMapIndex].c_str();
                m_EditMaterials[i].Textures[MaterialConverter::kEmissiveMapIndex]   = res.Textures[MaterialConverter::kEmissiveMapIndex].c_str();

                if (!asdx::Material::Create(res, materials[i].GetAddress()))
                    continue;
            }
        }
    }

    m_MotionPlayer.SetClip(nullptr);
    m_ClipIndex = 0;
    m_ClipNames.clear();
    m_MotionBinary.Term();

    // 成功したら差し替え.
    m_Model.Attach(pModel);
    m_Materials = std::move(materials);

    auto& skeleton = m_Model->GetSkeleton();

    m_ModelInfo.MeshCount     = m_Model->GetMeshCount();
    m_ModelInfo.MaterialCount = m_Model->GetMaterialCount();
    m_ModelInfo.BoneCount     = skeleton.GetBoneCount();

    m_ModelInfo.VertexCount = 0;
    m_ModelInfo.IndexCount  = 0;

    for(auto i=0u; i<m_Model->GetMeshCount(); ++i)
    {
        const auto& mesh = m_Model->GetMesh(i);
        m_ModelInfo.VertexCount += mesh.GetVertexCount();
        m_ModelInfo.IndexCount  += mesh.GetIndexCount();
    }

    asdx::BoundingSphere sphere;
    {
        for(size_t i=0; i<m_Model->GetMeshBatchCount(); ++i)
        {
            const auto& batch = m_Model->GetMeshBatch(i);

            asdx::BoundingSphere bs;
            for(size_t j=0; j<batch.Meshes.size(); ++j)
            {
                const auto& mesh = m_Model->GetMesh(batch.Meshes[j]);
                if (j == 0)
                    bs = mesh.GetSphere();
                else
                    bs = asdx::BoundingSphere::CreateMerged(bs, mesh.GetSphere());
            }

            for(size_t j=0; j<batch.Instances.size(); ++j)
            {
                auto translatedBS = asdx::BoundingSphere::Transform(bs, batch.Instances[j].Transform);
                sphere = asdx::BoundingSphere::CreateMerged(sphere, translatedBS);
            }
        }
    }

    // カメラを初期化.
    m_Camera.Init(
        asdx::Vector3(sphere.Center.x, sphere.Center.y, sphere.Center.z + sphere.Radius * 3.0f),
        sphere.Center,
        asdx::Vector3(0.0f, 0.0f, 1.0f),
        0.1f,
        10000.0f);
    m_Camera.Present();

    // モーションプレイヤーを初期化.
    m_MotionPlayer.Init(pModel);

    // 行列パレット用 SRV を生成.
    auto boneCount = skeleton.GetBoneCount();
    if (boneCount > 0)
    {
        for(auto i=0; i<2; ++i)
        {
            m_MatrixPalletBuffer[i].Term();

            if (!m_MatrixPalletBuffer[i].Init(boneCount, sizeof(asdx::Matrix4x3), D3D12_RESOURCE_STATE_COMMON, true))
            {
                ELOGA("Error : Matrix Pallet Buffer Init Failed. index = %u", i);
            }
        }
    }

    auto totalCount = m_Model->GetMeshInstanceCount();
    for(auto i=0; i<2; ++i)
    {
        m_WorldMatrixBuffer[i].Term();

        if (!m_WorldMatrixBuffer[i].Init(totalCount, sizeof(asdx::Matrix4x3), D3D12_RESOURCE_STATE_COMMON, true))
        {
            ELOGA("Error : WorldMatrix Buffer Init Failed. index = %u", i);
        }
    }

    auto ptr0 = m_WorldMatrixBuffer[0].MapAs<asdx::Matrix4x3>();
    auto ptr1 = m_WorldMatrixBuffer[1].MapAs<asdx::Matrix4x3>();

    auto batchCount = m_Model->GetMeshBatchCount();
    size_t offset = 0;
    for(auto i=0u; i<batchCount; ++i)
    {
        const auto batch = m_Model->GetMeshBatch(i);
        for(auto j=0u; j<batch.Instances.size(); ++j)
        {
            auto& mtx = batch.Instances[j].Transform;
            ptr0[offset] = mtx;
            ptr1[offset] = mtx;
            offset++;
        }
    }

    m_WorldMatrixBuffer[0].Unmap();
    m_WorldMatrixBuffer[1].Unmap();
}

//-----------------------------------------------------------------------------
//      モデルバイナリを保存します.
//-----------------------------------------------------------------------------
void ModelViewer::SaveModelBinary(const char* path)
{
    if (path == nullptr)
        return;

    if (!asdx::SaveA(path, m_ModelBinary))
    {
        ELOGA("Error : SaveA() Failed. path = %s", path);
        return;
    }

    ILOGA("Info : ModelBinary Output success. path = %s", path);
}

//-----------------------------------------------------------------------------
//      モデルファイルを読み込みます.
//-----------------------------------------------------------------------------
void ModelViewer::LoadModel()
{
    const char* filter = 
        "読み込み可能なモデルファイル\0*.mdb;*.dae;*.xml;*.blend;*.3ds;*.ase;*.gltf;*.glb;*.fbx;*.ply;*.dxf;*.smd;*.vta;*.mdl;*.md2;*.md3;*.md5mesh;*.md5anim;*.x;*.obj;*.ter;*.ms3d;*.lxo;*.lwo;*.lws;*.pmd;*.pmx;*.vmd;*.usd;*.usda;*.usdc;*.usdz\0"
        "Project Asura Model Binary (*.mdb)\0*.mdb\0"
        "Blender Format (*.blend)\0*.blend\0"
        "Collada (*.dae, *.xml)\0*.dae;*.xml\0"
        "3D Studio Max 3DS (*.3ds)\0*.3ds\0"
        "3D Studio Max ASE (*.ase)\0*.ase\0"
        "GL Transmission Format (*.gltf, *.glb)\0*.gltf;*.glb\0"
        "Film Box (*.fbx)\0*.fbx\0"
        "Standard Polygon Library (*.ply)\0*.ply\0"
        "Autodesk DXF (*.dxf)\0*.dxf\0"
        "Valve Model (*.smd, *.vta)\0*.smd;*.vta\0"
        "Quake1 Model (*.mdl)\0*.mdl\0"
        "Quake2 Model (*.md2)\0*.md2\0"
        "Quake3 Model (*.md3, *.md4)\0*.md3, *.md4\0"
        "Doom3 Model (*.md5mesh)\0*.md5mesh;\0"
        "DirectX X File (*.x)\0*.x\0"
        "Wavefront Object (*.obj)\0*.obj\0"
        "Terragen Terrain (*.ter)\0*.ter\0"
        "Milkshape 3D (*.ms3d)\0*.ms3d\0"
        "Modo Model (*.lxo)\0*.lxo\0"
        "LightWave Model (*.lwo)\0*.lwo\0"
        "LightWave Scene (*.lws)\0*.lws\0"
        "MikuMikuDance (*.pmd, *.pmx, *.vmd)\0*.pmd;*pmx;*.vmd\0"
        "Universal Scene Description (*.usd, *.usda, *.usdc, *.usdz)\0*.usd;*.usda;*.usdc;*.usdz\0"
        "全てのファイル (*.*)\0*.*\0\0";

    asdx::fs::path path;
    if (!asdx::OpenFileDlg(filter, path))
        return;

    auto input = path.string();

    std::vector<uint8_t> modelBinary;
    if (path.extension().string() == ".mdb")
    {
        if (!asdx::LoadA(input.c_str(), modelBinary))
        {
            ELOGA("Error : asdx::LoadA() Failed. path = %s", input.c_str());
            return;
        }

        m_ModelBaseDir = path.parent_path().string();

        m_ModelBinary = std::move(modelBinary);
        RecreateModel();
    }
    else
    {
        m_ModelBaseDir = path.parent_path().string();

       auto inputPath = path.replace_extension(".mdb").string();

        if (!ModelConverter::Convert(inputPath, true, true, modelBinary))
        {
            ELOGA("Error : ModelConverter::Convert() Failed.");
            return;
        }

        m_ModelBinary       = std::move(modelBinary);
        RecreateModel();
    }
}

//-----------------------------------------------------------------------------
//      モーションファイルを読み込みます.
//-----------------------------------------------------------------------------
void ModelViewer::LoadMotion()
{
    const char* filter = 
        "読み込み可能なモーションファイル\0*.mob;*.dae;*.xml;*.blend;*.3ds;*.ase;*.gltf;*.glb;*.fbx;*.ply;*.dxf;*.smd;*.vta;*.mdl;*.md2;*.md3;*.md5anim;*.x;*.ms3d;*.lws;*.pmd;*.pmx;*.vmd;*.usd;*.usda;*.usdc;*.usdz\0"
        "Project Asura Motion Binary (*.mob)\0*.mob\0"
        "Blender Format (*.blend)\0*.blend\0"
        "Collada (*.dae, *.xml)\0*.dae;*.xml\0"
        "3D Studio Max 3DS (*.3ds)\0*.3ds\0"
        "3D Studio Max ASE (*.ase)\0*.ase\0"
        "GL Transmission Format (*.gltf, *.glb)\0*.gltf;*.glb\0"
        "Film Box (*.fbx)\0*.fbx\0"
        "Autodesk DXF (*.dxf)\0*.dxf\0"
        "Valve Model (*.smd, *.vta)\0*.smd;*.vta\0"
        "Quake1 Model (*.mdl)\0*.mdl\0"
        "Quake2 Model (*.md2)\0*.md2\0"
        "Quake3 Model (*.md3, *.md4)\0*.md3, *.md4\0"
        "Doom3 Animation (*.md5anim)\0*.md5anim\0"
        "DirectX X File (*.x)\0*.x\0"
        "Milkshape 3D (*.ms3d)\0*.ms3d\0"
        "Modo Model (*.lxo)\0*.lxo\0"
        "LightWave Scene (*.lws)\0*.lws\0"
        "MikuMikuDance (*.pmd, *.pmx, *.vmd)\0*.pmd;*pmx;*.vmd\0"
        "Universal Scene Description (*.usd, *.usda, *.usdc, *.usdz)\0*.usd;*.usda;*.usdc;*.usdz\0"
        "全てのファイル (*.*)\0*.*\0\0";

    asdx::fs::path path;
    if (!asdx::OpenFileDlg(filter, path))
        return;

    auto input = path.string();

    std::vector<uint8_t> motionBinary;
    if (path.extension().string() == ".mob")
    {
        if (!asdx::LoadA(input.c_str(), motionBinary))
        {
            ELOGA("Error : asdx::LoadA() Failed. path = %s", input.c_str());
            return;
        }

        m_MotionBinary.Load(std::move(motionBinary));
    }
    else
    {
        if (!MotionConverter::Convert(input.c_str(), motionBinary))
        {
            ELOGA("Error : MotionConverter::Convert() Failed.");
            return;
        }

        m_MotionBinary.Load(std::move(motionBinary));
    }

    auto count = m_MotionBinary.GetClipCount();
    if (count == 0)
    {
        ELOGA("Error : Clip Count is zero.");
        return;
    }

    m_ClipNames.resize(count);

    for(auto i=0u; i<count; ++i)
    {
        auto hash = asdx::MotionClipProxy::GetHash(m_MotionBinary.GetClip(i));
        auto name = m_MotionBinary.FindName(hash);
        m_ClipNames[i] = name.c_str();
    }

    auto clip = m_MotionBinary.GetClip(0);
    m_MotionPlayer.SetClip(clip);
    m_ClipIndex = 0;
}

//-----------------------------------------------------------------------------
//      軸を生成します.
//-----------------------------------------------------------------------------
bool ModelViewer::CreateAxis(float length)
{
    LineVertex vertices[] = {
        // X軸.
        LineVertex( asdx::Vector3( 0.0f,   0.0f,  0.0f ), asdx::Vector4( 1.0f, 0.0f, 0.0f, 1.0f ) ),
        LineVertex( asdx::Vector3( length, 0.0f,  0.0f ), asdx::Vector4( 1.0f, 0.0f, 0.0f, 1.0f ) ),
        // Y軸.
        LineVertex( asdx::Vector3( 0.0f,   0.0f,  0.0f  ), asdx::Vector4( 0.0f, 1.0f, 0.0f, 1.0f ) ),
        LineVertex( asdx::Vector3( 0.0f,   length, 0.0f ), asdx::Vector4( 0.0f, 1.0f, 0.0f, 1.0f ) ),
        // Z軸.
        LineVertex( asdx::Vector3( 0.0f,   0.0f,  0.0f  ), asdx::Vector4( 0.0f, 0.0f, 1.0f, 1.0f ) ),
        LineVertex( asdx::Vector3( 0.0f,   0.0f, length ), asdx::Vector4( 0.0f, 0.0f, 1.0f, 1.0f ) )
    };

    if (!m_AxisVertexBuffer.Init(sizeof(LineVertex) * 6, sizeof(LineVertex), asdx::BUFFER_OPTION_NONE))
    {
        ELOGA("Error : VertexBuffer::Init() Failed.");
        return false;
    }

    auto dstPtr = m_AxisVertexBuffer.MapAs<LineVertex>();
    memcpy(dstPtr, vertices, sizeof(vertices));
    m_AxisVertexBuffer.Unmap();

    m_AxisVertexCount = 6;

    return true;
}

//-----------------------------------------------------------------------------
//      グリッドを生成します.
//-----------------------------------------------------------------------------
bool ModelViewer::CreateGrid(float step, uint32_t count)
{
    auto vertexCount = (count + 1) * 4;

    std::vector<LineVertex> vertices;
    vertices.resize(vertexCount);

    auto w = ( count / 2.0f ) * step;
    auto h = ( count / 2.0f ) * step;
    auto idx = 0;

    auto color      = asdx::Unorm4(0.75f, 0.75f, 0.75f, 1.0f);
    auto thin_color = asdx::Unorm4(0.25f, 0.25f, 0.25f, 1.0f);

    // 縦線.
    for( auto i=0u; i<=count; i++ )
    {
        auto x = -w + ( i * step );

        vertices[idx].Position = asdx::Vector3(  x, 0.0f, -h );
        vertices[idx].Color    = ( i % 10 == 0 ) ? color : thin_color;
        idx++;

        vertices[idx].Position = asdx::Vector3(  x, 0.0f,  h ); 
        vertices[idx].Color    = ( i % 10 == 0 ) ? color : thin_color;
        idx++;
    }

    // 横線.
    for( auto i=0u; i<=count; i++ )
    {
        auto z = -h + ( i * step );
        vertices[idx].Position = asdx::Vector3( -w, 0.0f, z );
        vertices[idx].Color    = ( i % 10 == 0 ) ? color : thin_color;
        idx++;

        vertices[idx].Position = asdx::Vector3(  w, 0.0f, z ); 
        vertices[idx].Color    = ( i % 10 == 0 ) ? color : thin_color;
        idx++;
    }

    auto ret = m_GridVertexBuffer.Init(sizeof(LineVertex) * vertexCount, sizeof(LineVertex), asdx::BUFFER_OPTION_NONE);
    if (!ret)
    {
        ELOGA("Error : VertexBuffer::Init() Failed.");
        return false;
    }

    auto dstPtr = m_GridVertexBuffer.MapAs<LineVertex>();
    memcpy(dstPtr, vertices.data(), sizeof(LineVertex) * vertices.size());
    m_GridVertexBuffer.Unmap();

    m_GridVertexCount = vertexCount;

    return true;
}

//-----------------------------------------------------------------------------
//      軸を描画します.
//-----------------------------------------------------------------------------
void ModelViewer::DrawAxis(ID3D12GraphicsCommandList* pCmd)
{
    if (!m_DrawAxis || pCmd == nullptr)
        return;

    auto addr = m_ShapeStates.GetBufferAddress();
    m_LineRenderer.SetPipelineState(pCmd);
    pCmd->SetGraphicsRootConstantBufferView(0, addr);
    auto vbv = m_AxisVertexBuffer.GetVBV();
    pCmd->IASetVertexBuffers(0, 1, &vbv);
    pCmd->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_LINELIST);
    pCmd->DrawInstanced(m_AxisVertexCount, 1, 0, 0);
}

//-----------------------------------------------------------------------------
//      グリッドを描画します.
//-----------------------------------------------------------------------------
void ModelViewer::DrawGrid(ID3D12GraphicsCommandList* pCmd)
{
    if (!m_DrawGrid || pCmd == nullptr)
        return;

    auto addr = m_ShapeStates.GetBufferAddress();
    m_LineRenderer.SetPipelineState(pCmd);
    pCmd->SetGraphicsRootConstantBufferView(0, addr);
    auto vbv = m_GridVertexBuffer.GetVBV();
    pCmd->IASetVertexBuffers(0, 1, &vbv);
    pCmd->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_LINELIST);
    pCmd->DrawInstanced(m_GridVertexCount, 1, 0, 0);
}

//-----------------------------------------------------------------------------
//      スカイを描画します.
//-----------------------------------------------------------------------------
void ModelViewer::DrawSky(ID3D12GraphicsCommandList* pCmd)
{
    if (!m_DrawSky || pCmd == nullptr)
        return;

    if (!m_EnvMap)
        return;

    auto desc = m_EnvMap->GetDesc();
    if (desc.Dimension != D3D12_RESOURCE_DIMENSION_TEXTURE2D)
        return;

    if (desc.DepthOrArraySize == 1)
        m_SkySpherePS.Draw(pCmd, m_SkyContext, m_EnvMap->GetHandleGPU());
    else
        m_SkyBoxPS.Draw(pCmd, m_SkyContext, m_EnvMap->GetHandleGPU());
}

//-----------------------------------------------------------------------------
//      テクスチャを生成します.
//-----------------------------------------------------------------------------
void ModelViewer::CreateTexture(const char* path, asdx::Texture** ppTexture)
{
    if (path == nullptr || ppTexture == nullptr)
    {
        ELOGA("Error : Invalid Argument.");
        return;
    }

    std::vector<uint8_t> binary;
    if (!TextureConverter::Convert(path, binary))
    {
        ELOGA("Error : TextureConvert::Convert() Failed. path = %s", path);
        return;
    }

    asdx::TextureBinary texBin;
    texBin.Load(std::move(binary));

    asdx::ResTexture res = texBin.GetResource();
    asdx::Texture* pTempTexture = nullptr;
    if (!asdx::Texture::Create(res, &pTempTexture))
    {
        ELOGA("Error : asdx::Texture::Create() Failed. path = %s", path);
    }
    else
    {
        // 既に作成されている奴がいたら解放.
        if ((*ppTexture) != nullptr)
        {
            (*ppTexture)->Release();
            (*ppTexture) = nullptr;
        }

        // 差し替え.
        (*ppTexture) = pTempTexture;
        pTempTexture = nullptr;
    }
}