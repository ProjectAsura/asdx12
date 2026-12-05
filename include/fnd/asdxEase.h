//-----------------------------------------------------------------------------
// File : asdxEase.h
// Desc : Easing Functions.
// Copyright(c) Project Asura. All right reserved.
//-----------------------------------------------------------------------------
#pragma once

//-----------------------------------------------------------------------------
// Includes
//-----------------------------------------------------------------------------
#include <fnd/asdxMath.h>


namespace asdx {

inline float EaseInSine(float t)
{ return 1.0f - cos(t * F_PIDIV2); }

inline float EaseOutSine(float t)
{ return sin(t * F_PIDIV2); }

inline float EaseInOutSine(float t)
{ return -(cos(F_PI * t) - 1.0f) * 0.5f; }

inline constexpr float EaseInQuad(float t) noexcept
{ return Pow2(t); }

inline constexpr float EaseOutQuad(float t) noexcept
{ return 1.0f - Pow2(1.0f - t); }

inline constexpr float EaseInOutQuad(float t) noexcept
{ return (t < 0.5f) ? (2.0f * Pow2(t)) : (1.0f - Pow2(-2.0f * t + 2.0f) * 0.5f); }

inline constexpr float EaseInCubic(float t) noexcept
{ return Pow3(t); }

inline constexpr float EaseOutCubic(float t) noexcept
{ return 1.0f - Pow3(1.0f - t); }

inline constexpr float EaseInOutCubic(float t) noexcept
{ return (t < 0.5f) ? (4.0f * Pow3(t)) : (1.0f - Pow3(-2.0f * t + 2.0f) * 0.5f); }

inline constexpr float EaseInQuart(float t) noexcept
{ return Pow4(t); }

inline constexpr float EaseOutQuart(float t) noexcept
{ return 1.0f - Pow4(1.0f - t); }

inline constexpr float EaseInOutQuart(float t) noexcept
{ return (t < 0.5f) ? (8.0f * Pow4(t)) : (1.0f - Pow4(-2.0f * t + 2.0f) * 0.5f); }

inline constexpr float EaseInQuint(float t) noexcept
{ return Pow5(t); }

inline constexpr float EaseOutQuint(float t) noexcept
{ return 1.0f - Pow5(1.0f - t); }

inline constexpr float EaseInOutQuint(float t) noexcept
{ return (t < 0.5f) ? (16.0f * Pow5(t)) : (1.0f - Pow5(-2.0f * t + 2.0f) * 0.5f); }

inline constexpr float EaseInExpo(float t) noexcept
{ return (t == 0.0f) ? 0.0f : pow(2.0f, 10.0f * t - 10.0f); }

inline constexpr float EaseOutExpo(float t) noexcept
{ return (t == 1.0f) ? 1.0f : 1.0f - pow(2.0f, -10.0f * t); }

inline constexpr float EaseInOutExpo(float t) noexcept
{
    return (t == 0.0f) ? 0.0f 
         : (t == 1.0f) ? 1.0f 
         : (t < 0.5f) ? pow(2.0f, 20.0f * t - 10.0f) * 0.5f
         : 2.0f - pow(2.0f, -20.0f * t + 10.0f) * 0.5f;
}

inline float EaseInCirc(float t)
{ return 1.0f - sqrt(1.0f - Pow2(t)); }

inline float EaseOutCirc(float t)
{ return sqrt(1.0f - Pow2(t - 1.0f)); }

inline float EaseInOutCirc(float t)
{
    return (t < 0.5f) 
         ? (1.0f - sqrt(1.0f - Pow2(-2.0f * t + 2.0f) + 1.0f)) * 0.5f
         : (sqrt(1.0f - Pow2(-2.0f * t + 2.0f)) + 1.0f) * 0.5f;
}

inline constexpr float EaseInBack(float t) noexcept
{
    const auto c1 = 1.70158f;
    const auto c3 = c1 + 1.0f;
    return c3 * Pow3(t) - c1 * Pow2(t);
}

inline constexpr float EaseOutBack(float t) noexcept
{
    const auto c1 = 1.70158f;
    const auto c3 = c1 + 1.0f;
    return 1.0f * c3 * Pow3(t - 1.0f) + c1 * Pow2(t - 1.0f);
}

inline constexpr float EaseInOutBack(float t) noexcept
{
    const auto c1 = 1.70158f;
    const auto c2 = c1 * 1.525f;
    return (t < 0.5f)
         ? (Pow2(2.0f * t) * ((c2 + 1.0f) * 2.0f * t - c2)) * 0.5f
         : (Pow2(2.0f * t - 2.0f) * ((c2 + 1.0f) * (t * 2.0f - 2.0f) + c2) + 2.0f) * 0.5f; 
}

inline constexpr float EaseInElastic(float t) noexcept
{
    const auto c4 = F_2PI / 3.0f;
    return (t == 0.0f) ? 0.0f
         : (t == 1.0f) ? 1.0f
         : -pow(2.0f, 10.0f * t - 10.0f) * sin((t * 10.0f - 10.75f) * c4);
}

inline constexpr float EaseOutElastic(float t) noexcept
{
    const auto c4 = F_2PI / 3.0f;
    return (t == 0.0f) ? 0.0f
         : (t == 1.0f) ? 1.0f
         : pow(2.0f, -10.0f * t) * sin((t * 10.0f - 0.75f) * c4) + 1.0f; 
}

inline constexpr float EaseInOutElastic(float t) noexcept
{
    const auto c5 = F_2PI / 4.5f;
    return (t == 0.0f) ? 0.0f
         : (t == 1.0f) ? 1.0f
         : (t < 0.5f) 
         ? -pow(2.0f, 20.0f * t - 10.0f) * sin((20.0f * t - 11.125f) * c5) * 0.5f
         :  pow(2.0f, -2.0f * t + 10.0f) * sin((20.0f * t - 11.125f) * c5) * 0.5f + 1.0f; 
}

inline constexpr float EaseOutBounce(float t) noexcept
{
    const auto n1 = 7.5625f;
    const auto d1 = 2.75f;

    if (t < 1.0f / d1)
    { return n1 * Pow2(t); }
    else if (t < 2.0f / d1)
    { return n1 * (t -= 1.5f / d1) * t + 0.75f; }
    else if (t < 2.5f / d1)
    { return n1 * (t -= 2.25f / d1) * t + 0.9375f; }
    else
    { return n1 * (t -= 2.625f / d1) * t + 0.984375f; }
}

inline constexpr float EaseInBounce(float t) noexcept
{ return 1.0f - EaseOutBounce(1.0f - t); }

inline constexpr float EaseInOutBounce(float t) noexcept
{
    return (t < 0.5f)
         ? (1.0f - EaseOutBounce(1.0f - 2.0f * t)) * 0.5f
         : (1.0f + EaseOutBounce(2.0f * t + 1.0f)) * 0.5f; 
}

} // namespace asdx