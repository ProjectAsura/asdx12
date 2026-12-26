//-----------------------------------------------------------------------------
// File : asdxHlslMath.h
// Desc : HLSL-style math type aliases.
// Copyright(c) Project Asura. All right reserved.
//-----------------------------------------------------------------------------
#pragma once

//-----------------------------------------------------------------------------
// Includes
//-----------------------------------------------------------------------------
#include <fnd/asdxMath.h>
#include <fnd/asdxBit.h>


//-----------------------------------------------------------------------------
// Type Alias
//-----------------------------------------------------------------------------
using bool2 = asdx::Element2<bool>;
using bool3 = asdx::Element3<bool>;
using bool4 = asdx::Element4<bool>;

using short2 = asdx::Short2;
using short3 = asdx::Short3;
using short4 = asdx::Short4;

using ushort  = uint16_t;
using ushort2 = asdx::Ushort2;
using ushort3 = asdx::Ushort3;
using ushort4 = asdx::Ushort4;

using int2 = asdx::Int2;
using int3 = asdx::Int3;
using int4 = asdx::Int4;

using uint  = uint32_t;
using uint2 = asdx::Uint2;
using uint3 = asdx::Uint3;
using uint4 = asdx::Uint4;

using float2   = asdx::Vector2;
using float3   = asdx::Vector3;
using float4   = asdx::Vector4;
using float4x3 = asdx::Matrix4x3;
using float4x4 = asdx::Matrix4x4;


//-----------------------------------------------------------------------------
// Functions.
//-----------------------------------------------------------------------------

inline float2 abs(const float2& val)
{ return float2::Abs(val); }

inline float3 abs(const float3& val)
{ return float3::Abs(val); }

inline float4 abs(const float4& val)
{ return float4::Abs(val); }

inline bool all(const float2& value)
{ return float2::All(value); }

inline bool all(const float3& value)
{ return float3::All(value); }

inline bool all(const float4& value)
{ return float4::All(value); }

inline bool any(const float2& value)
{ return float2::Any(value); }

inline bool any(const float3& value)
{ return float3::Any(value); }

inline bool any(const float4& value)
{ return float4::Any(value); }

inline float asfloat(const int& value)
{ return asdx::bit_cast<float>(value); }

inline float2 asfloat(const int2& value)
{
    return float2(
        asdx::bit_cast<float>(value.x),
        asdx::bit_cast<float>(value.y));
}

inline float3 asfloat(const int3& value)
{
    return float3(
        asdx::bit_cast<float>(value.x),
        asdx::bit_cast<float>(value.y),
        asdx::bit_cast<float>(value.z));
}

inline float4 asfloat(const int4& value)
{
    return float4(
        asdx::bit_cast<float>(value.x),
        asdx::bit_cast<float>(value.y),
        asdx::bit_cast<float>(value.z),
        asdx::bit_cast<float>(value.w));
}

inline float asfloat(const uint& value)
{ return asdx::bit_cast<float>(value); }

inline float2 asfloat(const uint2& value)
{
    return float2(
        asdx::bit_cast<float>(value.x),
        asdx::bit_cast<float>(value.y));
}

inline float3 asfloat(const uint3& value)
{
    return float3(
        asdx::bit_cast<float>(value.x),
        asdx::bit_cast<float>(value.y),
        asdx::bit_cast<float>(value.z));
}

inline float4 asfloat(const uint4& value)
{
    return float4(
        asdx::bit_cast<float>(value.x),
        asdx::bit_cast<float>(value.y),
        asdx::bit_cast<float>(value.z),
        asdx::bit_cast<float>(value.w));
}

inline float2 asin(const float2& value)
{ return float2::Asin(value); }

inline float3 asin(const float3& value)
{ return float3::Asin(value); }

inline float4 asin(const float4& value)
{ return float4::Asin(value); }

inline int asint(const float& value)
{ return asdx::bit_cast<int>(value); }

inline int2 asint(const float2& value)
{
    return int2(
        asdx::bit_cast<int>(value.x),
        asdx::bit_cast<int>(value.y));
}

inline int3 asint(const float3& value)
{
    return int3(
        asdx::bit_cast<int>(value.x),
        asdx::bit_cast<int>(value.y),
        asdx::bit_cast<int>(value.z));
}

inline int4 asint(const float4& value)
{
    return int4(
        asdx::bit_cast<int>(value.x),
        asdx::bit_cast<int>(value.y),
        asdx::bit_cast<int>(value.z),
        asdx::bit_cast<int>(value.w));
}

inline int asint(const uint& value)
{ return asdx::bit_cast<int>(value); }

inline int2 asint(const uint2& value)
{
    return int2(
        asdx::bit_cast<int>(value.x),
        asdx::bit_cast<int>(value.y));
}

inline int3 asint(const uint3& value)
{
    return int3(
        asdx::bit_cast<int>(value.x),
        asdx::bit_cast<int>(value.y),
        asdx::bit_cast<int>(value.z));
}

inline int4 asint(const uint4& value)
{
    return int4(
        asdx::bit_cast<int>(value.x),
        asdx::bit_cast<int>(value.y),
        asdx::bit_cast<int>(value.z),
        asdx::bit_cast<int>(value.w));
}

inline float2 atan(const float2& value)
{ return float2::Atan(value); }

inline float3 atan(const float3& value)
{ return float3::Atan(value); }

inline float4 atan(const float4& value)
{ return float4::Atan(value); }

inline float2 atan2(const float2& b, const float2& a)
{ return float2::Atan2(b, a); }

inline float3 atan2(const float3& b, const float3& a)
{ return float3::Atan2(b, a); }

inline float4 atan2(const float4& b, const float4& a)
{ return float4::Atan2(b, a); }

inline float2 ceil(const float2& value)
{ return float2::Ceil(value); }

inline float3 ceil(const float3& value)
{ return float3::Ceil(value); }

inline float4 ceil(const float4& value)
{ return float4::Ceil(value); }

inline float2 clamp(const float2& val, const float2& mini, const float2& maxi)
{ return float2::Clamp(val, mini, maxi); }

inline float3 clamp(const float3& val, const float3& mini, const float3& maxi)
{ return float3::Clamp(val, mini, maxi); }

inline float4 clamp(const float4& val, const float4& mini, const float4& maxi)
{ return float4::Clamp(val, mini, maxi); }

inline float2 cos(const float2& value)
{ return float2::Cos(value); }

inline float3 cos(const float3& value)
{ return float3::Cos(value); }

inline float4 cos(const float4& value)
{ return float4::Cos(value); }

inline float3 cross(const float3& lhs, const float3& rhs)
{ return float3::Cross(lhs, rhs); }

inline float degrees(float rad)
{ return asdx::ToDegree(rad); }

inline float2 degrees(const float2& value)
{
    float2(
        asdx::ToDegree(value.x),
        asdx::ToDegree(value.y));
}

inline float3 degrees(const float3& value)
{
    float3(
        asdx::ToDegree(value.x),
        asdx::ToDegree(value.y),
        asdx::ToDegree(value.z));
}

inline float4 degrees(const float4& value)
{
    float4(
        asdx::ToDegree(value.x),
        asdx::ToDegree(value.y),
        asdx::ToDegree(value.z),
        asdx::ToDegree(value.w));
}

inline float distance(const float2& lhs, const float2& rhs)
{ return float2::Distance(lhs, rhs); }

inline float distance(const float3& lhs, const float3& rhs)
{ return float3::Distance(lhs, rhs); }

inline float distance(const float4& lhs, const float4& rhs)
{ return float4::Distance(lhs, rhs); }

inline float dot(const float2& lhs, const float2& rhs)
{ return float2::Dot(lhs, rhs); }

inline float dot(const float3& lhs, const float3& rhs)
{ return float3::Dot(lhs, rhs); }

inline float dot(const float4& lhs, const float4& rhs)
{ return float4::Dot(lhs, rhs); }

inline float2 exp(const float2& value)
{ return float2::Exp(value); }

inline float3 exp(const float3& value)
{ return float3::Exp(value); }

inline float4 exp(const float4& value)
{ return float4::Exp(value); }

inline float2 exp2(const float2& value)
{ return float2::Exp2(value); }

inline float3 exp2(const float3& value)
{ return float3::Exp2(value); }

inline float4 exp2(const float4& value)
{ return float4::Exp2(value); }

inline float2 floor(const float2& value)
{ return float2::Floor(value); }

inline float3 floor(const float3& value)
{ return float3::Floor(value); }

inline float4 floor(const float4& value)
{ return float4::Floor(value); }

inline float2 fmod(const float2& a, const float2& b)
{ return float2::Fmod(a, b); }

inline float3 fmod(const float3& a, const float3& b)
{ return float3::Fmod(a, b); }

inline float4 fmod(const float4& a, const float4& b)
{ return float4::Fmod(a, b); }

inline float frac(const float& value)
{ return value - std::floor(value); }

inline float2 frac(const float2& value)
{ return float2::Frac(value); }

inline float3 frac(const float3& value)
{ return float3::Frac(value); }

inline float4 frac(const float4& value)
{ return float4::Frac(value); }

inline float lerp(float a, float b, float t)
{ return asdx::Lerp(a, b, t); }

inline float2 lerp(const float2& a, const float2& b, float t)
{ return float2::Lerp(a, b, t); }

inline float3 lerp(const float3& a, const float3& b, float t)
{ return float3::Lerp(a, b, t); }

inline float4 lerp(const float4& a, const float4& b, float t)
{ return float4::Lerp(a, b, t); }

inline float2 log(const float2& value)
{ return float2::Log(value); }

inline float3 log(const float3& value)
{ return float3::Log(value); }

inline float4 log(const float4& value)
{ return float4::Log(value); }

inline float2 log10(const float2& value)
{ return float2::Log10(value); }

inline float3 log10(const float3& value)
{ return float3::Log10(value); }

inline float4 log10(const float4& value)
{ return float4::Log10(value); }

inline float2 log2(const float2& value)
{ return float2::Log2(value); }

inline float3 log2(const float3& value)
{ return float3::Log2(value); }

inline float4 log2(const float4& value)
{ return float4::Log2(value); }

inline float2 max(const float2& lhs, const float2& rhs)
{ return float2::Max(lhs, rhs); }

inline float3 max(const float3& lhs, const float3& rhs)
{ return float3::Max(lhs, rhs); }

inline float4 max(const float4& lhs, const float4& rhs)
{ return float4::Max(lhs, rhs); }

inline float2 min(const float2& lhs, const float2& rhs)
{ return float2::Min(lhs, rhs); }

inline float3 min(const float3& lhs, const float3& rhs)
{ return float3::Min(lhs, rhs); }

inline float4 min(const float4& lhs, const float4& rhs)
{ return float4::Min(lhs, rhs); }

inline float mul(float lhs, float rhs)
{ return lhs * rhs; }

inline float2 mul(float lhs, const float2& rhs)
{ return rhs * lhs; }

inline float3 mul(float lhs, const float3& rhs)
{ return rhs * lhs; }

inline float4 mul(float lhs, const float4& rhs)
{ return rhs * lhs; }

inline float2 mul(const float2& lhs, float rhs)
{ return lhs * rhs; }

inline float3 mul(const float3& lhs, float rhs)
{ return lhs * rhs; }

inline float4 mul(const float4& lhs, float rhs)
{ return lhs * rhs; }

inline float4x3 mul(float lhs, const float4x3& rhs)
{
    float4x3 result;
    for (uint32_t column = 0; column < 3; ++column)
    {
        for (uint32_t row = 0; row < 4; ++row)
        { result.m[column][row] = lhs * rhs.m[column][row]; }
    }
    return result;
}

inline float4x3 mul(const float4x3& lhs, float rhs)
{ return mul(rhs, lhs); }

inline float4x4 mul(float lhs, const float4x4& rhs)
{ return lhs * rhs; }

inline float4x4 mul(const float4x4& lhs, float rhs)
{ return lhs * rhs; }

inline float mul(const float2& lhs, const float2& rhs)
{ return float2::Dot(lhs, rhs); }

inline float mul(const float3& lhs, const float3& rhs)
{ return float3::Dot(lhs, rhs); }

inline float mul(const float4& lhs, const float4& rhs)
{ return float4::Dot(lhs, rhs); }

inline float4x4 mul(const float4x4& lhs, const float4x4& rhs)
{ return lhs * rhs; }

inline float4x3 mul(const float4x4& lhs, const float4x3& rhs)
{
    float4x3 result;
    for (uint32_t column = 0; column < 3; ++column)
    {
        for (uint32_t row = 0; row < 4; ++row)
        {
            result.m[column][row] =
                lhs(row, 0) * rhs.m[column][0] +
                lhs(row, 1) * rhs.m[column][1] +
                lhs(row, 2) * rhs.m[column][2] +
                lhs(row, 3) * rhs.m[column][3];
        }
    }
    return result;
}

inline float3 mul(const float4& lhs, const float4x3& rhs)
{
    return float3(
        lhs.x * rhs.col[0].x + lhs.y * rhs.col[0].y + lhs.z * rhs.col[0].z + lhs.w * rhs.col[0].w,
        lhs.x * rhs.col[1].x + lhs.y * rhs.col[1].y + lhs.z * rhs.col[1].z + lhs.w * rhs.col[1].w,
        lhs.x * rhs.col[2].x + lhs.y * rhs.col[2].y + lhs.z * rhs.col[2].z + lhs.w * rhs.col[2].w);
}

inline float4 mul(const float4& lhs, const float4x4& rhs)
{ return float4::Transform(lhs, rhs); }

inline float4 mul(const float4x3& lhs, const float3& rhs)
{
    return float4(
        lhs._11 * rhs.x + lhs._12 * rhs.y + lhs._13 * rhs.z,
        lhs._21 * rhs.x + lhs._22 * rhs.y + lhs._23 * rhs.z,
        lhs._31 * rhs.x + lhs._32 * rhs.y + lhs._33 * rhs.z,
        lhs._41 * rhs.x + lhs._42 * rhs.y + lhs._43 * rhs.z);
}

inline float4 mul(const float4x4& lhs, const float4& rhs)
{
    return float4(
        lhs._11 * rhs.x + lhs._12 * rhs.y + lhs._13 * rhs.z + lhs._14 * rhs.w,
        lhs._21 * rhs.x + lhs._22 * rhs.y + lhs._23 * rhs.z + lhs._24 * rhs.w,
        lhs._31 * rhs.x + lhs._32 * rhs.y + lhs._33 * rhs.z + lhs._34 * rhs.w,
        lhs._41 * rhs.x + lhs._42 * rhs.y + lhs._43 * rhs.z + lhs._44 * rhs.w);
}

inline float2 normalize(const float2& value)
{ return float2::SafeNormalize(value, float2(0.0f, 0.0f)); }

inline float3 normalize(const float3& value)
{ return float3::SafeNormalize(value, float3(0.0f, 0.0f, 0.0f)); }

inline float4 normalize(const float4& value)
{ return float4::SafeNormalize(value, float4(0.0f, 0.0f, 0.0f, 0.0f)); }

inline float2 pow(const float2& a, const float2& b)
{ return float2::Pow(a, b); }

inline float3 pow(const float3& a, const float3& b)
{ return float3::Pow(a, b); }

inline float4 pow(const float4& a, const float4& b)
{ return float4::Pow(a, b); }

inline float radians(float deg)
{ return asdx::ToRadian(deg); }

inline float2 radians(const float2& value)
{
    float2(
        asdx::ToRadian(value.x),
        asdx::ToRadian(value.y));
}

inline float3 radians(const float3& value)
{
    float3(
        asdx::ToRadian(value.x),
        asdx::ToRadian(value.y),
        asdx::ToRadian(value.z));
}

inline float4 radians(const float4& value)
{
    float4(
        asdx::ToRadian(value.x),
        asdx::ToRadian(value.y),
        asdx::ToRadian(value.z),
        asdx::ToRadian(value.w));
}

inline float rcp(float value)
{
    assert(value > 0.0f);
    return 1.0f / value;
}

inline float2 rcp(const float2& value)
{ return float2::Rcp(value); }

inline float3 rcp(const float3& value)
{ return float3::Rcp(value); }

inline float4 rcp(const float4& value)
{ return float4::Rcp(value); }

inline float2 reflect(const float2& i, const float2& n)
{ return float2::Reflect(i, n); }

inline float3 reflect(const float3& i, const float3& n)
{ return float3::Reflect(i, n); }

inline float2 refract(const float2& i, const float2& n, float eta)
{ return float2::Refract(i, n, eta); }

inline float3 refract(const float3& i, const float3& n, float eta)
{ return float3::Refract(i, n, eta); }

inline float2 round(const float2& value)
{ return float2::RoundToEven(value); }

inline float3 round(const float3& value)
{ return float3::RoundToEven(value); }

inline float4 round(const float4& value)
{ return float4::RoundToEven(value); }

inline float rsqrt(float value)
{
    assert(value > 0.0f);
    return 1.0f / std::sqrt(value);
}

inline float2 rsqrt(const float2& value)
{ return float2::Rsqrt(value); }

inline float3 rsqrt(const float3& value)
{ return float3::Rsqrt(value); }

inline float4 rsqrt(const float4& value)
{ return float4::Rsqrt(value); }

inline float2 saturate(const float2& val)
{ return float2::Saturate(val); }

inline float3 saturate(const float3& val)
{ return float3::Saturate(val); }

inline float4 saturate(const float4& val)
{ return float4::Saturate(val); }

inline void sincos(float value, float& s, float& c)
{
    s = std::sin(value);
    c = std::cos(value);
}

inline void sincos(const float2& value, float2& s, float2& c)
{ float2::SinCos(value, s, c); }

inline void sincos(const float3& value, float3& s, float3& c)
{ float3::SinCos(value, s, c); }

inline void sincos(const float4& value, float4& s, float4& c)
{ float4::SinCos(value, s, c); }

inline float smoothstep(float a, float b, float t)
{
    auto s = asdx::Saturate(t);
    auto u = (3.0f * s * s) - (2.0f * s * s * s);
    return a + u * (b - a);
}

inline float2 smoothstep(const float2& a, const float2& b, float t)
{ return float2::SmoothStep(a, b, t); }

inline float3 smoothstep(const float3& a, const float3& b, float t)
{ return float3::SmoothStep(a, b, t); }

inline float4 smoothstep(const float4& a, const float4& b, float t)
{ return float4::SmoothStep(a, b, t); }

inline float step(float a, float v)
{ return (v >= a) ? 1.0f : 0.0f; }

inline float2 step(const float2& a, const float2& v)
{
    return float2(
        (v.x >= a.x) ? 1.0f : 0.0f,
        (v.y >= a.y) ? 1.0f : 0.0f);
}

inline float3 step(const float3& a, const float3& v)
{
    return float3(
        (v.x >= a.x) ? 1.0f : 0.0f,
        (v.y >= a.y) ? 1.0f : 0.0f,
        (v.z >= a.z) ? 1.0f : 0.0f);
}

inline float4 step(const float4& a, const float4& v)
{
    return float4(
        (v.x >= a.x) ? 1.0f : 0.0f,
        (v.y >= a.y) ? 1.0f : 0.0f,
        (v.z >= a.z) ? 1.0f : 0.0f,
        (v.w >= a.w) ? 1.0f : 0.0f);
}

inline float2 sqrt(const float2& value)
{ return float2::Sqrt(value); }

inline float3 sqrt(const float3& value)
{ return float3::Sqrt(value); }

inline float4 sqrt(const float4& value)
{ return float4::Sqrt(value); }

inline float2 tan(const float2& value)
{ return float2::Tan(value); }

inline float3 tan(const float3& value)
{ return float3::Tan(value); }

inline float4 tan(const float4& value)
{ return float4::Tan(value); }

inline float4x4 transpose(const float4x4& value)
{ return float4x4::Transpose(value); }

inline float2 trunc(const float2& value)
{ return float2::Trunc(value); }

inline float3 trunc(const float3& value)
{ return float3::Trunc(value); }

inline float4 trunc(const float4& value)
{ return float4::Trunc(value); }
