//-----------------------------------------------------------------------------
// File : asdxBindless.hlsli
// Desc : Bindless Resource Utility.
// Copyright(c) Project Asura. All right reserved.
//-----------------------------------------------------------------------------
#ifndef ASDX_BINDLESS_HLSLI
#define ASDX_BINDLESS_HLSLI


//-----------------------------------------------------------------------------
// Type Definitions.
//-----------------------------------------------------------------------------
typedef uint BindlessID;

//-----------------------------------------------------------------------------
// Constants.
//-----------------------------------------------------------------------------
static const BindlessID kInvalidBindlessId = 0xffffffff;


// バインドレスリソースを取得します.
#define GetBindlessResource(id) ResourceDescriptorHeap[NonUniformResourceIndex(id)]

#endif//ASDX_BINDLESS_HLSLI
