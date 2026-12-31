//-----------------------------------------------------------------------------
// File : asdxAssert.hlsli
// Desc : Assertion.
// Copyright(c) Project Asura. All right reserved.
//-----------------------------------------------------------------------------
#ifndef ASDX_ASSERT_HLSLI
#define ASDX_ASSERT_HLSLI


#if defined(ASDX_DEBUG) && (ASDX_DEBUG == 1)
#define ASSERT(x) { if(!!(x)){ DebugBreak(); }}
#else
#define ASSERT(x) /* DO_NOTHING */
#endif

#endif//ASDX_ASSERT_HLSLI
