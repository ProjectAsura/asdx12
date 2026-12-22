//-----------------------------------------------------------------------------
// File : asdxEnhancedBarrier.cpp
// Desc : Enhanced Barrier.
// Copyright(c) Project Asura. All right reserved.
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Includes
//-----------------------------------------------------------------------------
#include <cassert>
#include <gfx/asdxEnhancedBarrier.h>


namespace {

void Convert
(
    D3D12_RESOURCE_STATES   states,
    D3D12_BARRIER_SYNC&     sync,
    D3D12_BARRIER_ACCESS&   access,
    D3D12_BARRIER_LAYOUT&   layout
)
{
    switch(states)
    {
    case D3D12_RESOURCE_STATE_COMMON:
        {
            sync   = D3D12_BARRIER_SYNC_ALL;
            access = D3D12_BARRIER_ACCESS_COMMON;
            layout = D3D12_BARRIER_LAYOUT_COMMON;
        }
        break;

    case D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER:
        {
            sync   = D3D12_BARRIER_SYNC_VERTEX_SHADING;
            access = D3D12_BARRIER_ACCESS_VERTEX_BUFFER;
            layout = D3D12_BARRIER_LAYOUT_UNDEFINED;
        }
        break;

    case D3D12_RESOURCE_STATE_INDEX_BUFFER:
        {
            sync   = D3D12_BARRIER_SYNC_INDEX_INPUT;
            access = D3D12_BARRIER_ACCESS_INDEX_BUFFER;
            layout = D3D12_BARRIER_LAYOUT_UNDEFINED;
        }
        break;

    case D3D12_RESOURCE_STATE_RENDER_TARGET:
        {
            sync   = D3D12_BARRIER_SYNC_RENDER_TARGET;
            access = D3D12_BARRIER_ACCESS_RENDER_TARGET;
            layout = D3D12_BARRIER_LAYOUT_RENDER_TARGET;
        }
        break;

    case D3D12_RESOURCE_STATE_UNORDERED_ACCESS:
        {
            sync   = D3D12_BARRIER_SYNC_ALL_SHADING | D3D12_BARRIER_SYNC_BUILD_RAYTRACING_ACCELERATION_STRUCTURE | D3D12_BARRIER_SYNC_COPY_RAYTRACING_ACCELERATION_STRUCTURE;
            access = D3D12_BARRIER_ACCESS_UNORDERED_ACCESS;
            layout = D3D12_BARRIER_LAYOUT_UNORDERED_ACCESS;
        }
        break;

    case D3D12_RESOURCE_STATE_DEPTH_WRITE:
        {
            sync   = D3D12_BARRIER_SYNC_DEPTH_STENCIL;
            access = D3D12_BARRIER_ACCESS_DEPTH_STENCIL_WRITE;
            layout = D3D12_BARRIER_LAYOUT_DEPTH_STENCIL_WRITE;
        }
        break;

    case D3D12_RESOURCE_STATE_DEPTH_READ:
        {
            sync   = D3D12_BARRIER_SYNC_DEPTH_STENCIL;
            access = D3D12_BARRIER_ACCESS_DEPTH_STENCIL_READ;
            layout = D3D12_BARRIER_LAYOUT_DEPTH_STENCIL_READ;
        }
        break;

    case D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE:
        {
            sync   = D3D12_BARRIER_SYNC_NON_PIXEL_SHADING;
            access = D3D12_BARRIER_ACCESS_SHADER_RESOURCE;
            layout = D3D12_BARRIER_LAYOUT_SHADER_RESOURCE;
        }
        break;

    case D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE:
        {
            sync   = D3D12_BARRIER_SYNC_PIXEL_SHADING;
            access = D3D12_BARRIER_ACCESS_SHADER_RESOURCE;
            layout = D3D12_BARRIER_LAYOUT_SHADER_RESOURCE;
        }
        break;

    case D3D12_RESOURCE_STATE_ALL_SHADER_RESOURCE:
        {
            sync   = D3D12_BARRIER_SYNC_NON_PIXEL_SHADING | D3D12_BARRIER_SYNC_PIXEL_SHADING;
            access = D3D12_BARRIER_ACCESS_SHADER_RESOURCE;
            layout = D3D12_BARRIER_LAYOUT_SHADER_RESOURCE;
        }
        break;

    case D3D12_RESOURCE_STATE_STREAM_OUT:
        {
            sync   = D3D12_BARRIER_SYNC_VERTEX_SHADING;
            access = D3D12_BARRIER_ACCESS_STREAM_OUTPUT;
            layout = D3D12_BARRIER_LAYOUT_UNDEFINED;
        }
        break;

    case D3D12_RESOURCE_STATE_INDIRECT_ARGUMENT:
    //case D3D12_RESOURCE_STATE_PREDICATION:
        {
            sync   = D3D12_BARRIER_SYNC_EXECUTE_INDIRECT;
            access = D3D12_BARRIER_ACCESS_INDIRECT_ARGUMENT;
            layout = D3D12_BARRIER_LAYOUT_UNDEFINED;
        }
        break;

    case D3D12_RESOURCE_STATE_COPY_DEST:
        {
            sync   = D3D12_BARRIER_SYNC_COPY;
            access = D3D12_BARRIER_ACCESS_COPY_DEST;
            layout = D3D12_BARRIER_LAYOUT_COPY_DEST;
        }
        break;

    case D3D12_RESOURCE_STATE_COPY_SOURCE:
        {
            sync   = D3D12_BARRIER_SYNC_COPY;
            access = D3D12_BARRIER_ACCESS_COPY_SOURCE;
            layout = D3D12_BARRIER_LAYOUT_COPY_DEST;
        }
        break;

    case D3D12_RESOURCE_STATE_RESOLVE_DEST:
        {
            sync   = D3D12_BARRIER_SYNC_RESOLVE;
            access = D3D12_BARRIER_ACCESS_RESOLVE_DEST;
            layout = D3D12_BARRIER_LAYOUT_RESOLVE_DEST;
        }
        break;

    case D3D12_RESOURCE_STATE_RESOLVE_SOURCE:
        {
            sync   = D3D12_BARRIER_SYNC_RESOLVE;
            access = D3D12_BARRIER_ACCESS_RESOLVE_SOURCE;
            layout = D3D12_BARRIER_LAYOUT_RESOLVE_SOURCE;
        }
        break;

    case D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE:
        {
            sync   = D3D12_BARRIER_SYNC_RAYTRACING;
            access = D3D12_BARRIER_ACCESS_RAYTRACING_ACCELERATION_STRUCTURE_READ | D3D12_BARRIER_ACCESS_RAYTRACING_ACCELERATION_STRUCTURE_WRITE;
            layout = D3D12_BARRIER_LAYOUT_UNDEFINED;
        }
        break;

    case D3D12_RESOURCE_STATE_GENERIC_READ:
        {
            sync   = D3D12_BARRIER_SYNC_ALL;
            access = D3D12_BARRIER_ACCESS_VERTEX_BUFFER | D3D12_BARRIER_ACCESS_INDEX_BUFFER | D3D12_BARRIER_ACCESS_SHADER_RESOURCE | D3D12_BARRIER_ACCESS_INDIRECT_ARGUMENT | D3D12_BARRIER_ACCESS_COPY_SOURCE;
            layout = D3D12_BARRIER_LAYOUT_GENERIC_READ;
        }
        break;

    case D3D12_RESOURCE_STATE_SHADING_RATE_SOURCE:
        {
            sync   = D3D12_BARRIER_SYNC_PIXEL_SHADING;
            access = D3D12_BARRIER_ACCESS_SHADING_RATE_SOURCE;
            layout = D3D12_BARRIER_LAYOUT_SHADING_RATE_SOURCE;
        }
        break;

    case D3D12_RESOURCE_STATE_VIDEO_DECODE_READ:
        {
            sync   = D3D12_BARRIER_SYNC_VIDEO_DECODE;
            access = D3D12_BARRIER_ACCESS_VIDEO_DECODE_READ;
            layout = D3D12_BARRIER_LAYOUT_VIDEO_DECODE_READ;
        }
        break;

    case D3D12_RESOURCE_STATE_VIDEO_DECODE_WRITE:
        {
            sync   = D3D12_BARRIER_SYNC_VIDEO_DECODE;
            access = D3D12_BARRIER_ACCESS_VIDEO_DECODE_WRITE;
            layout = D3D12_BARRIER_LAYOUT_VIDEO_DECODE_WRITE;
        }
        break;

    case D3D12_RESOURCE_STATE_VIDEO_PROCESS_READ:
        {
            sync   = D3D12_BARRIER_SYNC_VIDEO_PROCESS;
            access = D3D12_BARRIER_ACCESS_VIDEO_PROCESS_READ;
            layout = D3D12_BARRIER_LAYOUT_VIDEO_PROCESS_READ;
        }
        break;

    case D3D12_RESOURCE_STATE_VIDEO_PROCESS_WRITE:
        {
            sync   = D3D12_BARRIER_SYNC_VIDEO_PROCESS;
            access = D3D12_BARRIER_ACCESS_VIDEO_PROCESS_WRITE;
            layout = D3D12_BARRIER_LAYOUT_VIDEO_PROCESS_WRITE;
        }
        break;

    case D3D12_RESOURCE_STATE_VIDEO_ENCODE_READ:
        {
            sync   = D3D12_BARRIER_SYNC_VIDEO_ENCODE;
            access = D3D12_BARRIER_ACCESS_VIDEO_ENCODE_READ;
            layout = D3D12_BARRIER_LAYOUT_VIDEO_ENCODE_READ;
        }
        break;

    case D3D12_RESOURCE_STATE_VIDEO_ENCODE_WRITE:
        {
            sync   = D3D12_BARRIER_SYNC_VIDEO_ENCODE;
            access = D3D12_BARRIER_ACCESS_VIDEO_ENCODE_WRITE;
            layout = D3D12_BARRIER_LAYOUT_VIDEO_ENCODE_WRITE;
        }
        break;

    default:
        assert(false);
        break;
    }
}


} // namespace


namespace asdx {

///////////////////////////////////////////////////////////////////////////////
// EnhancedBarrier class
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      リセット処理を行います.
//-----------------------------------------------------------------------------
void EnhancedBarrier::Reset()
{
    m_GlobalCount  = 0;
    m_TextureCount = 0;
    m_BufferCount  = 0;

    memset(m_Global,  0, sizeof(D3D12_GLOBAL_BARRIER)  * 16);
    memset(m_Texture, 0, sizeof(D3D12_TEXTURE_BARRIER) * 16);
    memset(m_Buffer,  0, sizeof(D3D12_BUFFER_BARRIER)  * 16);
}

//-----------------------------------------------------------------------------
//      グローバルバリアを設定します.
//-----------------------------------------------------------------------------
void EnhancedBarrier::Global
(
    D3D12_BARRIER_SYNC   syncBefore,
    D3D12_BARRIER_SYNC   syncAfter,
    D3D12_BARRIER_ACCESS accessBefore,
    D3D12_BARRIER_ACCESS accessAfter
)
{
    auto& barrier = m_Global[m_GlobalCount++];
    assert(m_GlobalCount <= 16);

    barrier.SyncBefore   = syncBefore;
    barrier.SyncAfter    = syncAfter;
    barrier.AccessBefore = accessBefore;
    barrier.AccessAfter  = accessAfter;
}

//-----------------------------------------------------------------------------
//      テクスチャバリアを設定します.
//-----------------------------------------------------------------------------
void EnhancedBarrier::Texture
(
    ID3D12Resource*             pResource,
    D3D12_BARRIER_SYNC          syncBefore,
    D3D12_BARRIER_SYNC          syncAfter,
    D3D12_BARRIER_ACCESS        accessBefore,
    D3D12_BARRIER_ACCESS        accessAfter,
    D3D12_BARRIER_LAYOUT        layoutBefore,
    D3D12_BARRIER_LAYOUT        layoutAfter,
    D3D12_TEXTURE_BARRIER_FLAGS flags,
    const D3D12_BARRIER_SUBRESOURCE_RANGE* pRange
)
{
    if (!pResource)
        return;

    auto& barrier = m_Texture[m_TextureCount++];
    assert(m_TextureCount <= 16);

    barrier.pResource       = pResource;
    barrier.SyncBefore      = syncBefore;
    barrier.SyncAfter       = syncAfter;
    barrier.AccessBefore    = accessBefore;
    barrier.AccessAfter     = accessAfter;
    barrier.LayoutBefore    = layoutBefore;
    barrier.LayoutAfter     = layoutAfter;
    barrier.Flags           = flags;

    if (pRange == nullptr)
    {
        auto desc = pResource->GetDesc();

        barrier.Subresources.IndexOrFirstMipLevel   = 0;
        barrier.Subresources.NumMipLevels           = desc.MipLevels;
        barrier.Subresources.FirstArraySlice        = 0;
        barrier.Subresources.NumMipLevels           = desc.DepthOrArraySize;
        barrier.Subresources.FirstPlane             = 0;
        barrier.Subresources.NumPlanes              = 1;
    }
    else
    {
        barrier.Subresources = *pRange;
    }
}

//-----------------------------------------------------------------------------
//      バッファバリアを設定します.
//-----------------------------------------------------------------------------
void EnhancedBarrier::Buffer
(
    ID3D12Resource*      pResource,
    D3D12_BARRIER_SYNC   syncBefore,
    D3D12_BARRIER_SYNC   syncAfter,
    D3D12_BARRIER_ACCESS accessBefore,
    D3D12_BARRIER_ACCESS accessAfter,
    UINT64               offset,
    UINT64               size
)
{
    if (!pResource)
        return;

    auto& barrier = m_Buffer[m_BufferCount++];
    assert(m_BufferCount <= 16);

    barrier.pResource       = pResource;
    barrier.SyncBefore      = syncBefore;
    barrier.SyncAfter       = syncAfter;
    barrier.AccessBefore    = accessBefore;
    barrier.AccessAfter     = accessAfter;
    barrier.Offset          = offset;

    if (size == 0)
    {
        auto desc = pResource->GetDesc();
        barrier.Size = desc.Width;
    }
    else
    {
        barrier.Size = size;
    }
}

//-----------------------------------------------------------------------------
//      遷移バリアを設定します.
//-----------------------------------------------------------------------------
void EnhancedBarrier::Transition
(
    ID3D12Resource*         pResource,
    D3D12_RESOURCE_STATES   stateBefore,
    D3D12_RESOURCE_STATES   stateAfter
)
{
    if (!pResource)
        return;

    if (stateBefore == stateAfter)
        return;

    auto isBuffer = (pResource->GetDesc().Dimension == D3D12_RESOURCE_DIMENSION_BUFFER);
    if (isBuffer)
    {
        D3D12_BARRIER_LAYOUT dummy = {};

        D3D12_BARRIER_SYNC   syncBefore;
        D3D12_BARRIER_ACCESS accessBefore;
        Convert(stateBefore, syncBefore, accessBefore, dummy);

        D3D12_BARRIER_SYNC   syncAfter;
        D3D12_BARRIER_ACCESS accessAfter;
        Convert(stateAfter, syncAfter, accessAfter, dummy);

        Buffer(pResource, syncBefore, syncAfter, accessBefore, accessAfter, 0, 0);
    }
    else
    {
        D3D12_BARRIER_SYNC   syncBefore;
        D3D12_BARRIER_ACCESS accessBefore;
        D3D12_BARRIER_LAYOUT layoutBefore;
        Convert(stateBefore, syncBefore, accessBefore, layoutBefore);

        D3D12_BARRIER_SYNC   syncAfter;
        D3D12_BARRIER_ACCESS accessAfter;
        D3D12_BARRIER_LAYOUT layoutAfter;
        Convert(stateAfter, syncAfter, accessAfter, layoutAfter);

        Texture(
            pResource,
            syncBefore,
            syncAfter,
            accessBefore,
            accessAfter,
            layoutBefore,
            layoutAfter,
            D3D12_TEXTURE_BARRIER_FLAG_NONE,
            nullptr);
    }
}

//-----------------------------------------------------------------------------
//      エイリアシング前バリアを設定します.
//-----------------------------------------------------------------------------
void EnhancedBarrier::AliasingBefore(ID3D12Resource* pResource, D3D12_RESOURCE_STATES stateBefore)
{
    if (!pResource)
        return;

    auto isBuffer = (pResource->GetDesc().Dimension == D3D12_RESOURCE_DIMENSION_BUFFER);
    if (isBuffer)
    {
        D3D12_BARRIER_LAYOUT dummy = {};
        D3D12_BARRIER_SYNC   syncBefore;
        D3D12_BARRIER_ACCESS accessBefore;
        Convert(stateBefore, syncBefore, accessBefore, dummy);

        Buffer(pResource, syncBefore, D3D12_BARRIER_SYNC_NONE, accessBefore, D3D12_BARRIER_ACCESS_NO_ACCESS, 0, 0);
    }
    else
    {
        D3D12_BARRIER_SYNC   syncBefore;
        D3D12_BARRIER_ACCESS accessBefore;
        D3D12_BARRIER_LAYOUT layoutBefore;
        Convert(stateBefore, syncBefore, accessBefore, layoutBefore);

        Texture(
            pResource,
            syncBefore,
            D3D12_BARRIER_SYNC_NONE,
            accessBefore,
            D3D12_BARRIER_ACCESS_NO_ACCESS,
            layoutBefore,
            D3D12_BARRIER_LAYOUT_UNDEFINED,
            D3D12_TEXTURE_BARRIER_FLAG_NONE,
            nullptr);
    }
}

//-----------------------------------------------------------------------------
//      エイリアシング後バリアを設定します.
//-----------------------------------------------------------------------------
void EnhancedBarrier::AliasingAfter(ID3D12Resource* pResource, D3D12_RESOURCE_STATES stateAfter)
{
    if (!pResource)
        return;

    auto isBuffer = (pResource->GetDesc().Dimension == D3D12_RESOURCE_DIMENSION_BUFFER);
    if (isBuffer)
    {
        D3D12_BARRIER_LAYOUT dummy = {};
        D3D12_BARRIER_SYNC   syncAfter;
        D3D12_BARRIER_ACCESS accessAfter;
        Convert(stateAfter, syncAfter, accessAfter, dummy);

        Buffer(pResource, D3D12_BARRIER_SYNC_NONE, syncAfter, D3D12_BARRIER_ACCESS_NO_ACCESS, accessAfter, 0, 0);
    }
    else
    {
        D3D12_BARRIER_SYNC   syncAfter;
        D3D12_BARRIER_ACCESS accessAfter;
        D3D12_BARRIER_LAYOUT layoutAfter;
        Convert(stateAfter, syncAfter, accessAfter, layoutAfter);

        Texture(
            pResource,
            D3D12_BARRIER_SYNC_NONE,
            syncAfter,
            D3D12_BARRIER_ACCESS_NO_ACCESS,
            accessAfter,
            D3D12_BARRIER_LAYOUT_UNDEFINED,
            layoutAfter,
            D3D12_TEXTURE_BARRIER_FLAG_DISCARD,
            nullptr);
    }
}

//-----------------------------------------------------------------------------
//      UAVバリアを設定します.
//-----------------------------------------------------------------------------
void EnhancedBarrier::UAV(ID3D12Resource* pResource)
{

    auto sync =  
        D3D12_BARRIER_SYNC_ALL_SHADING |
        D3D12_BARRIER_SYNC_BUILD_RAYTRACING_ACCELERATION_STRUCTURE |
        D3D12_BARRIER_SYNC_COPY_RAYTRACING_ACCELERATION_STRUCTURE |
        D3D12_BARRIER_SYNC_EMIT_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO;

    auto access = 
        D3D12_BARRIER_ACCESS_UNORDERED_ACCESS |
        D3D12_BARRIER_ACCESS_RAYTRACING_ACCELERATION_STRUCTURE_WRITE |
        D3D12_BARRIER_ACCESS_RAYTRACING_ACCELERATION_STRUCTURE_READ;

    auto isBuffer = (pResource->GetDesc().Dimension == D3D12_RESOURCE_DIMENSION_BUFFER);
    if (isBuffer)
    {
        Buffer(pResource, sync, sync, access, access, 0, 0);
    }
    else if (pResource == nullptr)
    {
        Global(sync, sync, access, access);
    }
    else
    {
        Texture(
            pResource,
            sync,
            sync,
            access,
            access,
            D3D12_BARRIER_LAYOUT_UNORDERED_ACCESS,
            D3D12_BARRIER_LAYOUT_UNORDERED_ACCESS,
            D3D12_TEXTURE_BARRIER_FLAG_NONE,
            nullptr);
    }
}

//-----------------------------------------------------------------------------
//      バリアを適用します.
//-----------------------------------------------------------------------------
void EnhancedBarrier::Apply(ID3D12GraphicsCommandList7* pCmd)
{
    if (!pCmd)
        return;

    if ((m_GlobalCount + m_TextureCount + m_BufferCount) == 0)
        return;

    UINT count = 0;
    D3D12_BARRIER_GROUP group[3] = {};

    if (m_GlobalCount > 0)
    {
        auto& g = group[count++];
        g.Type              = D3D12_BARRIER_TYPE_GLOBAL;
        g.NumBarriers       = m_GlobalCount;
        g.pGlobalBarriers   = m_Global;
    }

    if (m_TextureCount > 0)
    {
        auto& g = group[count++];
        g.Type              = D3D12_BARRIER_TYPE_TEXTURE;
        g.NumBarriers       = m_TextureCount;
        g.pTextureBarriers  = m_Texture;
    }

    if (m_BufferCount > 0)
    {
        auto& g = group[count++];
        g.Type              = D3D12_BARRIER_TYPE_BUFFER;
        g.NumBarriers       = m_BufferCount;
        g.pBufferBarriers   = m_Buffer;
    }

    pCmd->Barrier(count, group);
    Reset();
}

} // namespace asdx
