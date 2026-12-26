//-----------------------------------------------------------------------------
// File : asdxMath.inl
// Desc : Math Module.
// Copyright(c) Project Asura All right reserved.
//-----------------------------------------------------------------------------
#pragma once


namespace asdx {
namespace math {

//-----------------------------------------------------------------------------
//      HLSL互換となるように偶数丸めします.
//-----------------------------------------------------------------------------
inline float RoundToEven(float value)
{
    if (!std::isfinite(value))
    { return value; }

    const auto lower = std::floor(value);
    const auto fraction = value - lower;
    auto rounded = lower;
    if (fraction > 0.5f || (fraction == 0.5f && std::fmod(lower, 2.0f) != 0.0f))
    { rounded = lower + 1.0f; }

    return (rounded == 0.0f) ? std::copysign(0.0f, value) : rounded;
}

//-----------------------------------------------------------------------------
//      3次方程式を解きます.
//-----------------------------------------------------------------------------
inline bool SolveCubic(float e, float f, float g, float* t, float* u, float* v)
{
    // 三次方程式
    //
    //     x^3 + e*x^2 + f*x + g = 0
    //
    // の実数解を求める。
    //
    // x = y - e/3 と置いて二次項を消去すると、
    //
    //     y^3 + p*y + q = 0
    //
    // という減次三次方程式 (depressed cubic) が得られる。
    //
    // 本関数では、3つの実数解が存在する場合に
    // t, u, v へそれぞれの解を格納する。
    // 実数解が1つしか存在しない場合は false を返す。
    float p, q, h, rc, d, theta, costh3, sinth3;

    // 二次項を消去した三次方程式
    //
    //     y^3 + p*y + q = 0
    //
    // の係数 p, q を求める。
    p = f - e * e / 3.0f;
    q = g - e * f / 3.0f + e * e * e * 2.0f / 27.0f;

    // Cardano の公式における判別用の値を求める。
    //
    //     h = (q/2)^2 + (p/3)^3
    //
    // h > 0  : 実数解が1つ、複素数解が2つ
    // h = 0  : 重解を持つ
    // h < 0  : 異なる3つの実数解を持つ
    h = q * q / 4.0f + p * p * p / 27.0f;

    // 実数解が1つしかない場合。
    // この関数では3つの実数解を求めることを目的としているため、
    // 解を0で初期化して失敗を返す。
    if (h > 0)
    {
        (*t) = (*u) = (*v) = 0.0f;
        return false;
    }

    // h == 0 かつ q == 0 の場合は三重根となる。
    //
    // 減次三次方程式では y = 0 なので、
    // x = y - e/3 = -e/3
    //
    // が3つすべての解となる。
    if ((h == 0) && (q == 0))
    {
        (*t) = -e / 3.0f;
        (*u) = -e / 3.0f;
        (*v) = -e / 3.0f;

        return true;
    }

    // h <= 0 の場合は三角関数を用いて3つの実数解を求める。
    //
    // h = q^2/4 + p^3/27 より、
    //
    //     d = sqrt(q^2/4 - h)
    //
    // を計算する。
    d = sqrtf(q * q / 4.0f - h);

    // d の立方根を求める。
    // 符号を維持した実数の立方根になるように計算する。
    if (d < 0)
        rc = -powf(-d, 1.0f / 3.0f);
    else
        rc =  powf(d, 1.0f / 3.0f);

    // Cardano の公式を三角関数形式で解くための角度を求める。
    //
    //     theta = acos(-q / (2*d))
    //
    // 以降では theta/3 の sin, cos を利用して
    // 3つの実数解を構成する。
    theta  = acosf(-q / (2.0f * d));
    costh3 = cosf(theta / 3.0f);
    sinth3 = sqrtf(3.0f) * sinf(theta / 3.0f);

    // 減次三次方程式の3つの解を求め、
    // x = y - e/3 によって元の三次方程式の解へ戻す。
    (*t) = 2.0f * rc * costh3 - e / 3.0f;
    (*u) = -rc * (costh3 + sinth3) - e / 3.0f;
    (*v) = -rc * (costh3 - sinth3) - e / 3.0f;

    return true;
}

//-----------------------------------------------------------------------------
//      固有ベクトルを求めます.
//-----------------------------------------------------------------------------
inline Vector3 CalculateEigenVector
(
    float m11, float m12, float m13,
    float m22, float m23,
    float m33,
    float e
)
{
    float fTmp[3];
    fTmp[0] = m12 * m23 - m13 * (m22 - e);
    fTmp[1] = m13 * m12 - m23 * (m11 - e);
    fTmp[2] = (m11 - e) * (m22 - e) - m12 * m12;

    auto vTmp = Vector3(fTmp[0], fTmp[1], fTmp[2]);

    if (vTmp == Vector3(0.0f, 0.0f, 0.0f))
    {
        float f1, f2, f3;
        if ((m11 - e != 0) || (m12 != 0) || (m13 != 0))
        {
            f1 = m11 - e;
            f2 = m12;
            f3 = m13;
        }
        else if ((m12 != 0) || (m22 - e != 0) || (m23 != 0))
        {
            f1 = m12;
            f2 = m22 - e;
            f3 = m23;
        }
        else if ((m13 != 0) || (m23 != 0) || (m33 - e != 0))
        {
            f1 = m13;
            f2 = m23;
            f3 = m33 - e;
        }
        else
        {
            f1 = 1.0f;
            f2 = 0.0f;
            f3 = 0.0f;
        }

        if (f1 == 0)
            vTmp.x = 0.0f;
        else
            vTmp.x = 1.0f;

        if (f2 == 0)
            vTmp.y = 0.0f;
        else
            vTmp.y = 1.0f;

        if (f3 == 0)
        {
            vTmp.z = 0.0f;
            if (m12 != 0)
                vTmp.y = -f1 / f2;
        }
        else
        {
            vTmp.z = (f2 - f1) / f3;
        }
    }

    if (vTmp.LengthSq() > 1e-5f)
    {
        return Vector3::Normalize(vTmp);
    }
    else
    {
        vTmp *= 1e5f;
        return Vector3::Normalize(vTmp);
    }
}

//-----------------------------------------------------------------------------
//      3つの固有ベクトルを求めます.
//-----------------------------------------------------------------------------
inline bool CalculateEigenVectors
(
    float m11, float m12, float m13,
    float m22, float m23,
    float m33,
    float e1, float e2, float e3,
    Vector3* pV1,
    Vector3* pV2,
    Vector3* pV3
)
{
    (*pV1) = CalculateEigenVector(m11, m12, m13, m22, m23, m33, e1);
    (*pV2) = CalculateEigenVector(m11, m12, m13, m22, m23, m33, e2);
    (*pV3) = CalculateEigenVector(m11, m12, m13, m22, m23, m33, e3);

    bool v1z = false;
    bool v2z = false;
    bool v3z = false;

    const auto zero = Vector3(0.0f, 0.0f, 0.0f);

    if ((*pV1) == zero)
        v1z = true;
    if ((*pV2) == zero)
        v2z = true;
    if ((*pV3) == zero)
        v3z = true;

    bool e12 = fabs(Vector3::Dot(*pV1, *pV2)) > 0.1f;
    bool e13 = fabs(Vector3::Dot(*pV1, *pV3)) > 0.1f;
    bool e23 = fabs(Vector3::Dot(*pV2, *pV3)) > 0.1f;

    if ((v1z && v2z && v3z)
     || (e12 && e13 && e23)
     || (e12 && v3z)
     || (e13 && v2z)
     || (e23 && v1z)) 
    {
        (*pV1) = Vector3(1.0f, 0.0f, 0.0f);
        (*pV2) = Vector3(0.0f, 1.0f, 0.0f);
        (*pV3) = Vector3(0.0f, 0.0f, 1.0f);
        return true;
    }

    if (v1z && v2z)
    {
        auto vTmp = Vector3::Cross(Vector3(0.0f, 1.0f, 0.0f), *pV3);
        if (vTmp.LengthSq() < 1e-5f)
        {
            vTmp = Vector3::Cross(Vector3(1.0f, 0.0f, 0.0f), *pV3);
        }
        (*pV1) = Vector3::Normalize(vTmp);
        (*pV2) = Vector3::Cross(*pV3, *pV1);
        return true;
    }

    if (v3z && v1z)
    {
        auto vTmp = Vector3::Cross(Vector3(0.0f, 1.0f, 0.0f), *pV2);
        if (vTmp.LengthSq() < 1e-5f)
        {
            vTmp = Vector3::Cross(Vector3(1.0f, 0.0f, 0.0f), *pV2);
        }
        (*pV3) = Vector3::Normalize(vTmp);
        (*pV1) = Vector3::Cross(*pV2, *pV3);
        return true;
    }

    if (v2z && v3z)
    {
        auto vTmp = Vector3::Cross(Vector3(0.0f, 1.0f, 0.0f), *pV1);
        if (vTmp.LengthSq() < 1e-5f)
        {
            vTmp = Vector3::Cross(Vector3(1.0f, 0.0f, 0.0f), *pV1);
        }
        (*pV2) = Vector3::Normalize(vTmp);
        (*pV3) = Vector3::Cross(*pV1, *pV2);
        return true;
    }

    if ((v1z) || e12)
    {
        (*pV1) = Vector3::Cross(*pV2, *pV3);
        return true;
    }

    if ((v2z) || e23)
    {
        (*pV2) = Vector3::Cross(*pV3, *pV1);
        return true;
    }

    if ((v3z) || e13)
    {
        (*pV3) = Vector3::Cross(*pV1, *pV2);
        return true;
    }

    return true;
}

//-----------------------------------------------------------------------------
//      共分散行列から固有ベクトルを求めます.
//-----------------------------------------------------------------------------
inline bool CalculateEigenVectorsFromCovarianceMatrix
(
    float       xx,
    float       yy,
    float       zz,
    float       xy,
    float       xz,
    float       yz,
    Vector3*    pV1,
    Vector3*    pV2,
    Vector3*    pV3
)
{
    auto e = -(xx + yy + zz);
    auto f = xx * yy + yy * zz + zz * xx - xy * xy - xz * xz - yz * yz;
    auto g = xy * xy * zz + xz * xz * yy + yz * yz * xx - xy * yz * xz * 2.0f - xx * yy * zz;

    float ev1, ev2, ev3;
    if (!SolveCubic(e, f, g, &ev1, &ev2, &ev3))
    {
        (*pV1) = Vector3(1.0f, 0.0f, 0.0f);
        (*pV2) = Vector3(0.0f, 1.0f, 0.0f);
        (*pV3) = Vector3(0.0f, 0.0f, 1.0f);
        return false;
    }

    return CalculateEigenVectors(xx, xy, xz, yy, yz, zz, ev1, ev2, ev3, pV1, pV2, pV3);
}

//-----------------------------------------------------------------------------
//      OBBと平面の交差判定を行います.
//-----------------------------------------------------------------------------
inline void FastIntersectOrientedBoxPlane
(
    const Vector3&  center,
    const Vector3&  extents,
    const Vector3&  axis0,
    const Vector3&  axis1,
    const Vector3&  axis2,
    const Vector4&  plane,
    bool&           outside,
    bool&           inside
)
{
    auto dist = Vector4::PlaneDistance(plane, center);

    auto n = plane.ToVector3();
    auto radius0 = Vector3::Dot(n, axis0);
    auto radius1 = Vector3::Dot(n, axis1);
    auto radius2 = Vector3::Dot(n, axis2);

    auto radius = extents.x * fabs(radius0) 
                + extents.y * fabs(radius1)
                + extents.z * fabs(radius2);

    outside = dist > radius;
    inside  = dist < -radius;
}

} // namespace math

///////////////////////////////////////////////////////////////////////////////
// Functions
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      ラジアンに変換します.
//-----------------------------------------------------------------------------
inline constexpr float ToRadian(float degree) noexcept
{ return degree * (F_PI / 180.0f); }

//-----------------------------------------------------------------------------
//      ラジアンに変換します.
//-----------------------------------------------------------------------------
inline constexpr double ToRadian(double degree ) noexcept
{ return degree * (D_PI / 180.0); }

//-----------------------------------------------------------------------------
//      度に変換します.
//-----------------------------------------------------------------------------
inline constexpr float ToDegree(float radian ) noexcept
{ return radian * (180.0f / F_PI); }

//-----------------------------------------------------------------------------
//      度に変換します.
//-----------------------------------------------------------------------------
inline constexpr double ToDegree(double radian ) noexcept
{ return radian * (180.0 / D_PI); }

//-----------------------------------------------------------------------------
//      ゼロかどうかチェックします.
//-----------------------------------------------------------------------------
inline bool IsZero(float value) noexcept
{ return fabs(value) <= F_EPSILON; }

//-----------------------------------------------------------------------------
//      ゼロかどうかチェックします.
//-----------------------------------------------------------------------------
inline bool IsZero(double value) noexcept
{ return abs(value) <= D_EPSILON; }

//-----------------------------------------------------------------------------
//      値が等しいかどうかチェックします.
//-----------------------------------------------------------------------------
inline bool IsEqual(float value1, float value2) noexcept
{ return fabs(value1 - value2) <= F_EPSILON; }

//-----------------------------------------------------------------------------
//      値が等しいかどうかチェックします.
//-----------------------------------------------------------------------------
inline bool IsEqual(double value1, double value2) noexcept
{ return abs(value1 - value2) <= D_EPSILON; }

//-----------------------------------------------------------------------------
//      非数かどうかチェックします.
//-----------------------------------------------------------------------------
inline constexpr bool IsNaN(float value) noexcept
{ return (value != value); }

//-----------------------------------------------------------------------------
//      非数かどうかチェックします.
//-----------------------------------------------------------------------------
inline constexpr bool IsNaN(double value) noexcept
{ return (value != value); }

//-----------------------------------------------------------------------------
//      無限大かどうかチェックします.
//-----------------------------------------------------------------------------
inline bool IsInf(float value)
{
    // ビット列に変換して，指数部がすべて 1 かどうかチェック.
#if _HAS_CXX20
    auto u = std::bit_cast<uint32_t>(value);
#else
    uint32_t u = 0;
    memcpy(&u, &value, sizeof(u));
#endif
    return ((u & 0x7f800000) == 0x7f800000) && (value == value);
}

//-----------------------------------------------------------------------------
//      無限大かどうかチェックします.
//-----------------------------------------------------------------------------
inline bool IsInf(double value)
{
#if _HAS_CXX20
    auto l = std::bit_cast<uint64_t>(value);
#else
    uint32_t l = 0;
    memcpy(&l, &value, sizeof(l));
#endif
    return ((l & 0x7ff0000000000000) == 0x7ff0000000000000) && (value == value);
}

//-----------------------------------------------------------------------------
//      平方和の平方根を求めます.
//-----------------------------------------------------------------------------
inline float Hypot(float x, float y)
{ return sqrtf(x * x + y * y ); }

//-----------------------------------------------------------------------------
//      平方和の平方根を求めます.
//-----------------------------------------------------------------------------
inline float Hypot(float x, float y, float z)
{ return sqrtf(x * x + y * y + z * z ); }

//-----------------------------------------------------------------------------
//      平方和の平方根を求めます.
//-----------------------------------------------------------------------------
inline float Hypot(float x, float y, float z, float w)
{ return sqrtf(x * x + y * y + z * z + w * w ); }

//-----------------------------------------------------------------------------
//      平方和の平方根を求めます.
//-----------------------------------------------------------------------------
inline double Hypot(double x, double y)
{ return sqrt(x * x + y * y ); }

//-----------------------------------------------------------------------------
//      平方和の平方根を求めます.
//-----------------------------------------------------------------------------
inline double Hypot(double x, double y, double z)
{ return sqrt(x * x + y * y + z * z ); }

//-----------------------------------------------------------------------------
//      平方和の平方根を求めます.
//-----------------------------------------------------------------------------
inline double Hypot(double x, double y, double z, double w )
{ return sqrt(x * x + y * y + z * z + w * w ); }

//-----------------------------------------------------------------------------
//      階乗計算します.
//-----------------------------------------------------------------------------
inline uint32_t Fact(uint32_t number)
{
    uint32_t result = 1;
    for(uint32_t i=1; i<=number; ++i )
    { result *= i; }
    return result;
}

//-----------------------------------------------------------------------------
//      2重階乗を計算します.
//-----------------------------------------------------------------------------
inline uint32_t DblFact(uint32_t number)
{
    uint32_t result = 1;
    uint32_t start = ((number % 2 ) == 0 ) ? 2 : 1;
    for(uint32_t i=start; i<=number; i+=2 )
    { result *= i; }
    return result;
}

//-----------------------------------------------------------------------------
//      順列を計算します.
//-----------------------------------------------------------------------------
inline uint32_t Perm(uint32_t n, uint32_t r)
{
    assert(n >= r);
    return Fact(n) / Fact(n - r);
}

//-----------------------------------------------------------------------------
//      組み合わせを計算します.
//-----------------------------------------------------------------------------
inline uint32_t Comb(uint32_t n, uint32_t r)
{
    assert(n >= r);
    return Fact(n) / (Fact(n - r) * Fact(r));
}

//-----------------------------------------------------------------------------
//      32bit 浮動小数から 16bit 浮動小数に変換します.
//-----------------------------------------------------------------------------
inline half ToHalf(float value)
{
    half result;

    // ビット列を崩さないままuint32_t型に変換.
#if _HAS_CXX20
    uint32_t bit = std::bit_cast<uint32_t>(value);
#else
    uint32_t bit;
    memcpy(&bit, &value, sizeof(bit));
#endif

    // float表現の符号bitを取り出し.
    uint16_t sign = (bit & 0x80000000U) >> 16U;

    // 符号部を削ぎ落す.
    bit = bit & 0x7FFFFFFFU;

    // halfとして表現する際に値がデカ過ぎる場合は，無限大にクランプ.
    if (bit > 0x47FFEFFFU)
    { result = 0x7FFFU; }
    else
    {
        // 正規化されたhalfとして表現するために小さすぎる値は正規化されていない値に変換.
        if (bit < 0x38800000U)
        {
            uint32_t shift = 113U - (bit >> 23U);
            bit = (0x800000U | (bit & 0x7FFFFFU)) >> shift;
        }
        else
        {
            // 正規化されたhalfとして表現するために指数部に再度バイアスをかける
            bit += 0xC8000000U;
        }

        // half型表現にする.
        result = ((bit + 0x0FFFU + ((bit >> 13U) & 1U)) >> 13U) & 0x7FFFU; 
    }

    // 符号部を付け足して返却.
    return static_cast<half>(result | sign);
}

//-----------------------------------------------------------------------------
//      16bit 浮動小数から　32bit 浮動小数に変換します.
//-----------------------------------------------------------------------------
inline float ToFloat(half value)
{
    uint32_t exponent;
    uint32_t result;

    // 仮数
    uint32_t mantissa = static_cast<uint32_t>(value & 0x03FF);

    // 正規化済みの場合.
    if ((value & 0x7C00 ) != 0 )
    {
        // 指数部を計算.
        exponent = static_cast<uint32_t>((value >> 10 ) & 0x1F);
    }
    // 正規化されていない場合.
    else if (mantissa != 0)
    {
        // 結果となるfloatで値を正規化する.
        exponent = 1;

        do {
            exponent--;
            mantissa <<= 1;
        } while ((mantissa & 0x0400 ) == 0);

        mantissa &= 0x03FF;
    }
    // 値がゼロの場合.
    else
    {
        // 指数部を計算.
        exponent = (uint32_t)-112;
    }

    result = ((value & 0x8000) << 16) | // 符号部.
             ((exponent + 112) << 23) | // 指数部.
             (mantissa << 13);           // 仮数部.

#if _HAS_CXX20
    return std::bit_cast<float>(result);
#else
    float out;
    memcpy(&out, &result, sizeof(out));
    return out;
#endif
}

//-----------------------------------------------------------------------------
//      線形補間を行います.
//-----------------------------------------------------------------------------
inline constexpr float Lerp(float a, float b, float amount) noexcept
{ return a + amount * (b - a); }

//-----------------------------------------------------------------------------
//      線形補間を行います.
//-----------------------------------------------------------------------------
inline constexpr double Lerp(double a, double b, double amount) noexcept
{ return a + amount * (b - a); }


///////////////////////////////////////////////////////////////////////////////
// Vector2 structure
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Vector2::Vector2(const float* pf)
{
    assert(pf != nullptr);
    x = pf[0];
    y = pf[1];
}

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Vector2::Vector2(float value)
: x(value)
, y(value)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Vector2::Vector2(float nx, float ny)
: x(nx)
, y(ny)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      float*へのキャストです.
//-----------------------------------------------------------------------------
inline Vector2::operator float *()
{ return &x; }

//-----------------------------------------------------------------------------
//      const float*へのキャストです.
//-----------------------------------------------------------------------------
inline Vector2::operator const float *() const
{ return &x; }

//-----------------------------------------------------------------------------
//      加算代入演算子です.
//-----------------------------------------------------------------------------
inline Vector2& Vector2::operator += (const Vector2& v)
{
    x += v.x;
    y += v.y;
    return (*this);
}

//-----------------------------------------------------------------------------
//      減算代入演算子です.
//-----------------------------------------------------------------------------
inline Vector2& Vector2::operator -= (const Vector2& v)
{
    x -= v.x;
    y -= v.y;
    return (*this);
}

//-----------------------------------------------------------------------------
//      乗算代入演算子です.
//-----------------------------------------------------------------------------
inline Vector2& Vector2::operator *= (const Vector2& v)
{
    x *= v.x;
    y *= v.y;
    return (*this);
}

//-----------------------------------------------------------------------------
//      乗算代入演算子です.
//-----------------------------------------------------------------------------
inline Vector2& Vector2::operator *= (float f)
{
    x *= f;
    y *= f;
    return (*this);
}

//-----------------------------------------------------------------------------
//      除算代入演算子です.
//-----------------------------------------------------------------------------
inline Vector2& Vector2::operator /= (float f)
{
    assert(!IsZero(f));
    x /= f;
    y /= f;
    return (*this);
}

//-----------------------------------------------------------------------------
//      代入演算子です.
//-----------------------------------------------------------------------------
inline Vector2& Vector2::operator = (const Vector2& v)
{
    x = v.x;
    y = v.y;
    return (*this);
}

//-----------------------------------------------------------------------------
//      正符号演算子です.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::operator + () const
{ return (*this); }

//-----------------------------------------------------------------------------
//      負符号演算子です.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::operator - () const
{ return Vector2(-x, -y); }

//-----------------------------------------------------------------------------
//      加算演算子です.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::operator + (const Vector2& v) const
{ return Vector2(x + v.x, y + v.y); }

//-----------------------------------------------------------------------------
//      減算演算子です.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::operator - (const Vector2& v) const
{ return Vector2(x - v.x, y - v.y); }

//-----------------------------------------------------------------------------
//      乗算演算子です.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::operator * (const Vector2& v) const
{ return Vector2(x * v.x, y * v.y); }

//-----------------------------------------------------------------------------
//      乗算演算子です.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::operator * (float f) const
{ return Vector2(x * f, y * f); }

//-----------------------------------------------------------------------------
//      除算演算子です.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::operator / (float f) const
{
    assert(!IsZero(f));
    return Vector2(x / f, y / f);
}

//-----------------------------------------------------------------------------
//      乗算演算子です.
//-----------------------------------------------------------------------------
inline Vector2 operator * (float f, const Vector2& v)
{ return Vector2(f * v.x, f * v.y); }

//-----------------------------------------------------------------------------
//      等価比較演算子です.
//-----------------------------------------------------------------------------
inline bool Vector2::operator == (const Vector2& v) const
{
    return IsEqual(x, v.x)
        && IsEqual(y, v.y);
}

//-----------------------------------------------------------------------------
//      非等価比較演算子です.
//-----------------------------------------------------------------------------
inline bool Vector2::operator != (const Vector2& v) const
{
    return !IsEqual(x, v.x)
        || !IsEqual(y, v.y);
}

//-----------------------------------------------------------------------------
//      長さを求めます.
//-----------------------------------------------------------------------------
inline float Vector2::Length() const
{ return Hypot(x, y); }

//-----------------------------------------------------------------------------
//      長さの2乗を求めます.
//-----------------------------------------------------------------------------
inline float Vector2::LengthSq() const
{ return (x * x) + (y * y); }

//-----------------------------------------------------------------------------
//      正規化を行います.
//-----------------------------------------------------------------------------
inline Vector2& Vector2::Normalize()
{
    auto mag = Length();
    assert(mag > 0.0f);
    x /= mag;
    y /= mag;
    return (*this);
}

//-----------------------------------------------------------------------------
//      ゼロ除算を考慮して正規化を行います.
//-----------------------------------------------------------------------------
inline Vector2& Vector2::SafeNormalize(const Vector2& set)
{
    auto mag = Length();
    if (mag > 0.0f)
    {
        x /= mag;
        y /= mag;
        return (*this);
    }

    x = set.x;
    y = set.y;
    return (*this);
}


///////////////////////////////////////////////////////////////////////////////
// Vector2 Methods
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      各成分の絶対値を求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Abs(const Vector2& value)
{
    return Vector2(
        fabs(value.x),
        fabs(value.y) );
}

//-----------------------------------------------------------------------------
//      全ての成分がゼロかどうかチェックします.
//-----------------------------------------------------------------------------
inline bool Vector2::All(const Vector2& value)
{ 
    return asdx::IsZero(value.x) 
        && asdx::IsZero(value.y);
}

//-----------------------------------------------------------------------------
//      いずれかの成分がゼロかどうかチェックします.
//-----------------------------------------------------------------------------
inline bool Vector2::Any(const Vector2& value)
{
    return asdx::IsZero(value.x)
        || asdx::IsZero(value.y);
}

//-----------------------------------------------------------------------------
//      正弦を求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Sin(const Vector2& value)
{
    return Vector2(
        std::sin(value.x),
        std::sin(value.y));
}

//-----------------------------------------------------------------------------
//      余弦を求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Cos(const Vector2& value)
{
    return Vector2(
        std::cos(value.x),
        std::cos(value.y));
}

//-----------------------------------------------------------------------------
//      正弦と余弦を求めます.
//-----------------------------------------------------------------------------
inline void Vector2::SinCos(const Vector2& value, Vector2& s, Vector2& c)
{
    s = Sin(value);
    c = Cos(value);
}

//-----------------------------------------------------------------------------
//      正接を求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Tan(const Vector2& value)
{
    return Vector2(
        std::tan(value.x),
        std::tan(value.y));
}

//-----------------------------------------------------------------------------
//      逆正弦を求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Asin(const Vector2& value)
{
    return Vector2(
        std::asin(value.x),
        std::asin(value.y));
}

//-----------------------------------------------------------------------------
//      逆余弦を求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Acos(const Vector2& value)
{
    return Vector2(
        std::acos(value.x),
        std::acos(value.y));
}

//-----------------------------------------------------------------------------
//      逆正接を求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Atan(const Vector2& value)
{
    return Vector2(
        std::atan(value.x),
        std::atan(value.y));
}

//-----------------------------------------------------------------------------
//      ２つの引数から逆正接を求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Atan2(const Vector2& b, const Vector2& a)
{
    return Vector2(
        std::atan2(b.x, a.x),
        std::atan2(b.y, a.y));
}

//-----------------------------------------------------------------------------
//      切り上げます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Ceil(const Vector2& value)
{
    return Vector2(
        std::ceil(value.x),
        std::ceil(value.y));
}

//-----------------------------------------------------------------------------
//      切り下げます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Floor(const Vector2& value)
{
    return Vector2(
        std::floor(value.x),
        std::floor(value.y));
}

//-----------------------------------------------------------------------------
//      近い整数に丸めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Round(const Vector2& value)
{
    return Vector2(
        std::round(value.x),
        std::round(value.y));
}

//-----------------------------------------------------------------------------
//      HLSL互換の round() 処理を行います.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::RoundToEven(const Vector2& value)
{
    return Vector2(
        math::RoundToEven(value.x),
        math::RoundToEven(value.y));
}

//-----------------------------------------------------------------------------
//      小数部を取得します.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Frac(const Vector2& value)
{
    return Vector2(
        value.x - std::floor(value.x),
        value.y - std::floor(value.y));
}

//-----------------------------------------------------------------------------
//      剰余計算を行います.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Fmod(const Vector2& a, const Vector2& b)
{
    return Vector2(
        std::fmod(a.x, b.x),
        std::fmod(a.y, b.y));
}

//-----------------------------------------------------------------------------
//      自然対数の指数を求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Exp(const Vector2& value)
{
    return Vector2(
        std::exp(value.x),
        std::exp(value.y));
}

//-----------------------------------------------------------------------------
//      2を底とする指数を求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Exp2(const Vector2& value)
{
    return Vector2(
        std::exp2(value.x),
        std::exp2(value.y));
}

//-----------------------------------------------------------------------------
//      自然対数を求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Log(const Vector2& value)
{
    return Vector2(
        std::log(value.x),
        std::log(value.y));
}

//-----------------------------------------------------------------------------
//      常用対数を求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Log10(const Vector2& value)
{
    return Vector2(
        std::log10(value.x),
        std::log10(value.y));
}

//-----------------------------------------------------------------------------
//      2を底とする対数を求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Log2(const Vector2& value)
{
    return Vector2(
        std::log2(value.x),
        std::log2(value.y));
}

//-----------------------------------------------------------------------------
//      べき乗を求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Pow(const Vector2& a, const Vector2& b)
{
    return Vector2(
        std::pow(a.x, b.x),
        std::pow(a.y, b.y));
}

//-----------------------------------------------------------------------------
//      平方根の逆数を求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Rsqrt(const Vector2& value)
{
    assert(value.x > 0.0f);
    assert(value.y > 0.0f);
    return Vector2(
        1.0f / std::sqrt(value.x),
        1.0f / std::sqrt(value.y));
}

//-----------------------------------------------------------------------------
//      平方根を求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Sqrt(const Vector2& value)
{
    assert(value.x > 0.0f);
    assert(value.y > 0.0f);
    return Vector2(
        std::sqrt(value.x),
        std::sqrt(value.y));
}

//-----------------------------------------------------------------------------
//      逆数を求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Rcp(const Vector2& value)
{
    assert(!IsZero(value.x));
    assert(!IsZero(value.y));
    return Vector2(
        1.0f / value.x,
        1.0f / value.y);
}

//-----------------------------------------------------------------------------
//      整数部を求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Trunc(const Vector2& value)
{
    return Vector2(
        std::trunc(value.x),
        std::trunc(value.y));
}

//-----------------------------------------------------------------------------
//      積和演算を行います.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Mad(const Vector2& a, const Vector2& b, const Vector2& c)
{ return a * b + c; }

//-----------------------------------------------------------------------------
//      符号を求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Sign(const Vector2& value)
{ 
    return Vector2(
        asdx::Sign(value.x),
        asdx::Sign(value.y));
}

//-----------------------------------------------------------------------------
//      各成分の値を制限します.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Clamp(const Vector2& v, const Vector2& mini, const Vector2& maxi)
{
    return Vector2(
        asdx::Clamp(v.x, mini.x, maxi.x),
        asdx::Clamp(v.y, mini.y, maxi.y) );
}

//-----------------------------------------------------------------------------
//      指定範囲内で繰り返します.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Wrap(const Vector2& v, const Vector2& mini, const Vector2& maxi)
{
    return Vector2(
        asdx::Wrap(v.x, mini.x, maxi.x),
        asdx::Wrap(v.y, mini.y, maxi.y));
}

//-----------------------------------------------------------------------------
//      各成分の値を0～1に収めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Saturate(const Vector2& v)
{
    return Vector2(
        asdx::Saturate(v.x),
        asdx::Saturate(v.y) );
}

//-----------------------------------------------------------------------------
//      2点間距離を求めます.
//-----------------------------------------------------------------------------
inline float Vector2::Distance(const Vector2& lhs, const Vector2& rhs)
{
    return Hypot(
        rhs.x - lhs.x,
        rhs.y - lhs.y);
}

//-----------------------------------------------------------------------------
//      2点間距離の2乗値を求めます.
//-----------------------------------------------------------------------------
inline float Vector2::DistanceSq(const Vector2& lhs, const Vector2& rhs)
{
    auto X = rhs.x - lhs.x;
    auto Y = rhs.y - lhs.y;
    return X * X + Y * Y;
}

//-----------------------------------------------------------------------------
//      内積を求めます.
//-----------------------------------------------------------------------------
inline float Vector2::Dot(const Vector2& lhs, const Vector2& rhs)
{ return (lhs.x * rhs.x) + (lhs.y * rhs.y); }

//-----------------------------------------------------------------------------
//      正規化します.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Normalize(const Vector2& value)
{
    auto mag = value.Length();
    assert(mag > 0.0f);
    return Vector2(
        value.x / mag,
        value.y / mag );
}

//-----------------------------------------------------------------------------
//      零除算を考慮して正規化します.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::SafeNormalize(const Vector2& value, const Vector2& set)
{
    auto mag = value.Length();
    if (mag > 0.0f)
    {
        return Vector2(
            value.x / mag,
            value.y / mag );
    }

    return set;
}

//-----------------------------------------------------------------------------
//      交差角を求めます.
//-----------------------------------------------------------------------------
inline float Vector2::ComputeCrossingAngle(const Vector2& lhs, const Vector2& rhs)
{
    auto d = lhs.Length() * rhs.Length();
    if (d <= 0.0f)
    { return 0.0f; }

    auto c = Vector2::Dot(lhs, rhs) / d;
    if (c >= 1.0f) 
    { return 0.0f; }

    if (c <= -1.0f)
    { return F_PI; }

    return acosf(c);
}

//-----------------------------------------------------------------------------
//      各成分の最小値を求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Min(const Vector2& lhs, const Vector2& rhs)
{ 
    return Vector2(
        asdx::Min(lhs.x, rhs.x),
        asdx::Min(lhs.y, rhs.y) );
}

//-----------------------------------------------------------------------------
//      各成分の最大値を求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Max(const Vector2& lhs, const Vector2& rhs)
{
    return Vector2(
        asdx::Max(lhs.x, rhs.x),
        asdx::Max(lhs.y, rhs.y) );
}

//-----------------------------------------------------------------------------
//      反射ベクトルを求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Reflect(const Vector2& i, const Vector2& n)
{
    auto dot = n.x * i.x + n.y * i.y;
    return Vector2(
        i.x - (2.0f * n.x) * dot,
        i.y - (2.0f * n.y) * dot );
}

//-----------------------------------------------------------------------------
//      屈折ベクトルを求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Refract(const Vector2& i, const Vector2& n, float eta)
{
    auto cosi   = (-i.x * n.x) + (-i.y * n.y);
    auto cost2  = 1.0f - eta * eta * (1.0f - cosi * cosi);
    auto sign   = asdx::Sign(cost2 );
    auto sqrtC2 = sqrtf(fabs(cost2 ) );
    auto coeff  = eta * cosi - sqrtC2;

    return Vector2(
        sign * (eta * i.x + coeff * n.x),
        sign * (eta * i.y + coeff * n.y) );
}

//-----------------------------------------------------------------------------
//      重心座標を求めます.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Barycentric
(
    const Vector2& p0,
    const Vector2& p1,
    const Vector2& p2,
    float          a,
    float          b
)
{
    return Vector2(
        p0.x + a * (p1.x - p0.x) + b * (p2.x - p0.x),
        p0.y + a * (p1.y - p0.y) + b * (p2.y - p0.y) );
}

//-----------------------------------------------------------------------------
//      エルミートスプライン補間を行います.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Hermite
(
    const Vector2&  a,
    const Vector2&  t1,
    const Vector2&  b,
    const Vector2&  t2,
    float           amount
)
{
    auto c2 = amount * amount;
    auto c3 = c2 * amount;

    Vector2 result;
    if (amount <= 0.0f)
    {
        result.x = a.x;
        result.y = a.y;
    }
    else if (amount >= 1.0f)
    {
        result.x = b.x;
        result.y = b.y;
    }
    else
    {
        result.x = (2.0f * a.x - 2.0f * b.x + t2.x + t1.x) * c3 + (3.0f * b.x - 3.0f * a.x - 2.0f * t1.x - t2.x) * c3 + t1.x * amount + a.x;
        result.y = (2.0f * a.y - 2.0f * b.y + t2.y + t1.y) * c3 + (3.0f * b.y - 3.0f * a.y - 2.0f * t1.y - t2.y) * c3 + t1.y * amount + a.y;
    }
    return result;
}

//-----------------------------------------------------------------------------
//      Catmull-Rom スプライン補間を行います.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::CatmullRom
(
    const Vector2&  a,
    const Vector2&  b,
    const Vector2&  c,
    const Vector2&  d,
    float           amount
)
{
    auto c2 = amount * amount;
    auto c3 = c2 * amount;

    return Vector2(
        (0.5f * (2.0f * b.x + (c.x - a.x) * amount + (2.0f * a.x - 5.0f * b.x + 4.0f * c.x - d.x) * c2 + (3.0f * b.x - a.x - 3.0f * c.x + d.x) * c3)),
        (0.5f * (2.0f * b.y + (c.y - a.y) * amount + (2.0f * a.y - 5.0f * b.y + 4.0f * c.y - d.y) * c2 + (3.0f * b.y - a.y - 3.0f * c.y + d.y) * c3)) );
}

//-----------------------------------------------------------------------------
//      線形補間を行います.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Lerp(const Vector2& a, const Vector2& b, float amount)
{
    return Vector2(
        a.x + amount * (b.x - a.x),
        a.y + amount * (b.y - a.y) );
}

//-----------------------------------------------------------------------------
//      3次方程式を用いて，2つの値の間を補間します
//-----------------------------------------------------------------------------
inline Vector2 Vector2::SmoothStep(const Vector2& a, const Vector2& b, float amount)
{
    auto s = asdx::Clamp(amount, 0.0f, 1.0f);
    auto u = (3.0f * s * s) - (2.0f * s * s * s);
    return Vector2(
        a.x + u * (b.x - a.x),
        a.y + u * (b.y - a.y) );
}

//-----------------------------------------------------------------------------
//      指定された行列を用いて，ベクトルを変換します.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Transform(const Vector2& position, const Matrix4x4& matrix)
{
    return Vector2(
        (position.x * matrix._11) + (position.y * matrix._21) + matrix._41,
        (position.x * matrix._12) + (position.y * matrix._22) + matrix._42 );
}

//-----------------------------------------------------------------------------
//      指定された行列を用いて，ベクトルを変換します.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::Transform(const Vector2& position, const Matrix4x3& matrix)
{
    return Vector2(
        (position.x * matrix._11) + (position.y * matrix._21) + matrix._41,
        (position.x * matrix._12) + (position.y * matrix._22) + matrix._42 );
}

//-----------------------------------------------------------------------------
//      指定された行列を用いて，法線ベクトルを変換します.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::TransformNormal(const Vector2& normal, const Matrix4x4& matrix)
{
    return Vector2(
        (normal.x * matrix._11) + (normal.y * matrix._21),
        (normal.x * matrix._12) + (normal.y * matrix._22) );
}

//-----------------------------------------------------------------------------
//      指定された行列を用いて，法線ベクトルを変換します.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::TransformNormal(const Vector2& normal, const Matrix4x3& matrix)
{
    return Vector2(
        (normal.x * matrix._11) + (normal.y * matrix._21),
        (normal.x * matrix._12) + (normal.y * matrix._22) );
}

//-----------------------------------------------------------------------------
//      指定された行列を用いてベクトルを変換し，変換結果をw=1に射影します.
//-----------------------------------------------------------------------------
inline Vector2 Vector2::TransformCoord(const Vector2& coords, const Matrix4x4& matrix)
{
    auto X = (coords.x * matrix._11) + (coords.y * matrix._21) + matrix._41;
    auto Y = (coords.x * matrix._12) + (coords.y * matrix._22) + matrix._42;
    auto W = (coords.x * matrix._14) + (coords.y * matrix._24) + matrix._44;
    return Vector2(
        X / W,
        Y / W );
}


///////////////////////////////////////////////////////////////////////////////
// Vector3 structure
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Vector3::Vector3(const float* pf)
{
    assert(pf != nullptr);
    x = pf[0];
    y = pf[1];
    z = pf[2];
}

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Vector3::Vector3(float scalar)
: x(scalar)
, y(scalar)
, z(scalar)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Vector3::Vector3(const Vector2& value, float nz)
: x(value.x)
, y(value.y)
, z(nz)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Vector3::Vector3(float nx, float ny, float nz)
: x(nx)
, y(ny)
, z(nz)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      float* 型へのキャストです.
//-----------------------------------------------------------------------------
inline Vector3::operator float *()
{ return &x; }

//-----------------------------------------------------------------------------
//      const float* 型へのキャストです.
//-----------------------------------------------------------------------------
inline Vector3::operator const float *() const
{ return &x; }

//-----------------------------------------------------------------------------
//      加算代入演算子です.
//-----------------------------------------------------------------------------
inline Vector3& Vector3::operator += (const Vector3& v)
{
    x += v.x;
    y += v.y;
    z += v.z;
    return (*this);
}

//-----------------------------------------------------------------------------
//      減算代入演算子です.
//-----------------------------------------------------------------------------
inline Vector3& Vector3::operator -= (const Vector3& v)
{
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return (*this);
}

//-----------------------------------------------------------------------------
//      乗算代入演算子です.
//-----------------------------------------------------------------------------
inline Vector3& Vector3::operator *= (const Vector3& v)
{
    x *= v.x;
    y *= v.y;
    z *= v.z;
    return (*this);
}

//-----------------------------------------------------------------------------
//      乗算代入演算子です.
//-----------------------------------------------------------------------------
inline Vector3& Vector3::operator *= (float f)
{
    x *= f;
    y *= f;
    z *= f;
    return (*this);
}

//-----------------------------------------------------------------------------
//      除算代入演算子です.
//-----------------------------------------------------------------------------
inline Vector3& Vector3::operator /= (float f)
{
    assert(!IsZero(f));
    x /= f;
    y /= f;
    z /= f;
    return (*this);
}

//-----------------------------------------------------------------------------
//      代入演算子です.
//-----------------------------------------------------------------------------
inline Vector3& Vector3::operator = (const Vector3& v)
{
    x = v.x;
    y = v.y;
    z = v.z;
    return (*this);
}

//-----------------------------------------------------------------------------
//      正符号演算子です.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::operator + () const
{ return (*this); }

//-----------------------------------------------------------------------------
//      負符号演算子です.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::operator - () const
{ return Vector3(-x, -y, -z); }

//-----------------------------------------------------------------------------
//      加算演算子です.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::operator + (const Vector3& v) const
{ return Vector3(x + v.x, y + v.y, z + v.z); }

//-----------------------------------------------------------------------------
//      減算演算子です.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::operator - (const Vector3& v) const
{ return Vector3(x - v.x, y - v.y, z - v.z); }

//-----------------------------------------------------------------------------
//      乗算演算子です.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::operator * (const Vector3& v) const
{ return Vector3(x * v.x, y * v.y, z * v.z); }

//-----------------------------------------------------------------------------
//      乗算演算子です.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::operator * (float f) const
{ return Vector3(x * f, y * f, z * f); }

//-----------------------------------------------------------------------------
//      除算演算子です.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::operator / (float f) const
{
    assert(!IsZero(f));
    return Vector3(x / f, y / f, z / f);
}

//-----------------------------------------------------------------------------
//      乗算演算子です.
//-----------------------------------------------------------------------------
inline Vector3 operator * (float f, const Vector3& v)
{ return Vector3(f * v.x, f * v.y, f * v.z); }

//-----------------------------------------------------------------------------
//      等価比較演算子です.
//-----------------------------------------------------------------------------
inline bool Vector3::operator == (const Vector3& v) const
{
    return IsEqual(x, v.x)
        && IsEqual(y, v.y)
        && IsEqual(z, v.z);
}

//-----------------------------------------------------------------------------
//      非等価比較演算子です.
//-----------------------------------------------------------------------------
inline bool Vector3::operator != (const Vector3& v) const
{ 
    return !IsEqual(x, v.x)
        || !IsEqual(y, v.y)
        || !IsEqual(z, v.z);
}

//-----------------------------------------------------------------------------
//      ベクトルの大きさを求めます.
//-----------------------------------------------------------------------------
inline float Vector3::Length() const
{ return Hypot(x, y, z); }

//-----------------------------------------------------------------------------
//      ベクトルの大きさの2乗値を求めます.
//-----------------------------------------------------------------------------
inline float Vector3::LengthSq() const
{ return (x * x) + (y * y) + (z * z); }

//-----------------------------------------------------------------------------
//      正規化を行います.
//-----------------------------------------------------------------------------
inline Vector3& Vector3::Normalize()
{
    auto mag = Length();
    assert(mag > 0.0f);
    x /= mag;
    y /= mag;
    z /= mag;
    return (*this);
}

//-----------------------------------------------------------------------------
//      零除算を考慮して正規化します.
//-----------------------------------------------------------------------------
inline Vector3& Vector3::SafeNormalize(const Vector3& set)
{
    auto mag = Length();
    if (mag > 0.0f)
    {
        x /= mag;
        y /= mag;
        z /= mag;
        return (*this);
    }

    x = set.x;
    y = set.y;
    z = set.z;
    return (*this);
}

//-----------------------------------------------------------------------------
//      xy成分をVector2型として取り出します.
//-----------------------------------------------------------------------------
inline Vector2 Vector3::ToVector2() const
{ return Vector2(x, y); }


///////////////////////////////////////////////////////////////////////////////
// Vector3 methods
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      各成分の絶対値を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Abs(const Vector3& value)
{ 
    return Vector3(
        fabs(value.x),
        fabs(value.y),
        fabs(value.z) );
}

//-----------------------------------------------------------------------------
//      全ての成分がゼロかどうかチェックします.
//-----------------------------------------------------------------------------
inline bool Vector3::All(const Vector3& value)
{
    return asdx::IsZero(value.x) 
        && asdx::IsZero(value.y)
        && asdx::IsZero(value.z);
}

//-----------------------------------------------------------------------------
//      いずれかの成分がゼロかどうかチェックします.
//-----------------------------------------------------------------------------
inline bool Vector3::Any(const Vector3& value)
{ 
    return asdx::IsZero(value.x)
        || asdx::IsZero(value.y)
        || asdx::IsZero(value.z);
}

//-----------------------------------------------------------------------------
//      正弦を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Sin(const Vector3& value)
{
    return Vector3(
        std::sin(value.x),
        std::sin(value.y),
        std::sin(value.z));
}

//-----------------------------------------------------------------------------
//      余弦を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Cos(const Vector3& value)
{
    return Vector3(
        std::cos(value.x),
        std::cos(value.y),
        std::cos(value.z));
}

//-----------------------------------------------------------------------------
//      正弦と余弦を求めます.
//-----------------------------------------------------------------------------
inline void Vector3::SinCos(const Vector3& value, Vector3& s, Vector3& c)
{
    s = Sin(value);
    c = Cos(value);
}

//-----------------------------------------------------------------------------
//      正接を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Tan(const Vector3& value)
{
    return Vector3(
        std::tan(value.x),
        std::tan(value.y),
        std::tan(value.z));
}

//-----------------------------------------------------------------------------
//      逆正弦を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Asin(const Vector3& value)
{
    return Vector3(
        std::asin(value.x),
        std::asin(value.y),
        std::asin(value.z));
}

//-----------------------------------------------------------------------------
//      逆余弦を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Acos(const Vector3& value)
{
    return Vector3(
        std::acos(value.x),
        std::acos(value.y),
        std::acos(value.z));
}

//-----------------------------------------------------------------------------
//      逆正接を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Atan(const Vector3& value)
{
    return Vector3(
        std::atan(value.x),
        std::atan(value.y),
        std::atan(value.z));
}

//-----------------------------------------------------------------------------
//      ２つの引数から逆正接を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Atan2(const Vector3& b, const Vector3& a)
{
    return Vector3(
        std::atan2(b.x, a.x),
        std::atan2(b.y, a.y),
        std::atan2(b.z, a.z));
}

//-----------------------------------------------------------------------------
//      切り上げます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Ceil(const Vector3& value)
{
    return Vector3(
        std::ceil(value.x),
        std::ceil(value.y),
        std::ceil(value.z));
}

//-----------------------------------------------------------------------------
//      切り下げます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Floor(const Vector3& value)
{
    return Vector3(
        std::floor(value.x),
        std::floor(value.y),
        std::floor(value.z));
}

//-----------------------------------------------------------------------------
//      近い整数に丸めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Round(const Vector3& value)
{
    return Vector3(
        std::round(value.x),
        std::round(value.y),
        std::round(value.z));
}

//-----------------------------------------------------------------------------
//      HLSL互換の round() 処理を行います.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::RoundToEven(const Vector3& value)
{
    return Vector3(
        math::RoundToEven(value.x),
        math::RoundToEven(value.y),
        math::RoundToEven(value.z));
}

//-----------------------------------------------------------------------------
//      小数部を取得します.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Frac(const Vector3& value)
{
    return Vector3(
        value.x - std::floor(value.x),
        value.y - std::floor(value.y),
        value.z - std::floor(value.z));
}

//-----------------------------------------------------------------------------
//      剰余計算を行います.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Fmod(const Vector3& a, const Vector3& b)
{
    return Vector3(
        std::fmod(a.x, b.x),
        std::fmod(a.y, b.y),
        std::fmod(a.z, b.z));
}

//-----------------------------------------------------------------------------
//      自然対数の指数を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Exp(const Vector3& value)
{
    return Vector3(
        std::exp(value.x),
        std::exp(value.y),
        std::exp(value.z));
}

//-----------------------------------------------------------------------------
//      2を底とする指数を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Exp2(const Vector3& value)
{
    return Vector3(
        std::exp2(value.x),
        std::exp2(value.y),
        std::exp2(value.z));
}

//-----------------------------------------------------------------------------
//      自然対数を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Log(const Vector3& value)
{
    return Vector3(
        std::log(value.x),
        std::log(value.y),
        std::log(value.z));
}

//-----------------------------------------------------------------------------
//      常用対数を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Log10(const Vector3& value)
{
    return Vector3(
        std::log10(value.x),
        std::log10(value.y),
        std::log10(value.z));
}

//-----------------------------------------------------------------------------
//      2を底とする対数を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Log2(const Vector3& value)
{
    return Vector3(
        std::log2(value.x),
        std::log2(value.y),
        std::log2(value.z));
}

//-----------------------------------------------------------------------------
//      べき乗を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Pow(const Vector3& a, const Vector3& b)
{
    return Vector3(
        std::pow(a.x, b.x),
        std::pow(a.y, b.y),
        std::pow(a.z, b.z));
}

//-----------------------------------------------------------------------------
//      平方根の逆数を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Rsqrt(const Vector3& value)
{
    assert(value.x > 0.0f);
    assert(value.y > 0.0f);
    assert(value.z > 0.0f);
    return Vector3(
        1.0f / std::sqrt(value.x),
        1.0f / std::sqrt(value.y),
        1.0f / std::sqrt(value.z));
}

//-----------------------------------------------------------------------------
//      平方根を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Sqrt(const Vector3& value)
{
    assert(value.x > 0.0f);
    assert(value.y > 0.0f);
    assert(value.z > 0.0f);
    return Vector3(
        std::sqrt(value.x),
        std::sqrt(value.y),
        std::sqrt(value.z));
}

//-----------------------------------------------------------------------------
//      逆数を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Rcp(const Vector3& value)
{
    assert(!IsZero(value.x));
    assert(!IsZero(value.y));
    assert(!IsZero(value.z));
    return Vector3(
        1.0f / value.x,
        1.0f / value.y,
        1.0f / value.z);
}

//-----------------------------------------------------------------------------
//      整数部を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Trunc(const Vector3& value)
{
    return Vector3(
        std::trunc(value.x),
        std::trunc(value.y),
        std::trunc(value.z));
}

//-----------------------------------------------------------------------------
//      積和演算を行います.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Mad(const Vector3& a, const Vector3& b, const Vector3& c)
{ return a * b + c; }

//-----------------------------------------------------------------------------
//      符号を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Sign(const Vector3& value)
{ 
    return Vector3(
        asdx::Sign(value.x),
        asdx::Sign(value.y),
        asdx::Sign(value.z));
}

//-----------------------------------------------------------------------------
//      各成分の値を制限します.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Clamp(const Vector3& value, const Vector3& mini, const Vector3& maxi)
{
    return Vector3(
        asdx::Clamp(value.x, mini.x, maxi.x),
        asdx::Clamp(value.y, mini.y, maxi.y),
        asdx::Clamp(value.z, mini.z, maxi.z) );
}

//-----------------------------------------------------------------------------
//      指定範囲内で繰り返します.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Wrap(const Vector3& value, const Vector3& mini, const Vector3& maxi)
{
    return Vector3(
        asdx::Wrap(value.x, mini.x, maxi.x),
        asdx::Wrap(value.y, mini.y, maxi.y),
        asdx::Wrap(value.z, mini.z, maxi.z));
}

//-----------------------------------------------------------------------------
//      各成分の値を0～1に収めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Saturate(const Vector3& value)
{
    return Vector3(
        asdx::Saturate(value.x),
        asdx::Saturate(value.y),
        asdx::Saturate(value.z) );
}

//-----------------------------------------------------------------------------
//      2点間距離を求めます.
//-----------------------------------------------------------------------------
inline float Vector3::Distance(const Vector3& lhs, const Vector3& rhs)
{
    return Hypot(
        rhs.x - lhs.x,
        rhs.y - lhs.y,
        rhs.z - lhs.z );
}

//-----------------------------------------------------------------------------
//      2点間距離の2乗値を求めます.
//-----------------------------------------------------------------------------
inline float Vector3::DistanceSq(const Vector3& lhs, const Vector3& rhs)
{
    auto X = rhs.x - lhs.x;
    auto Y = rhs.y - lhs.y;
    auto Z = rhs.z - lhs.z;
    return X * X + Y * Y + Z * Z;
}

//-----------------------------------------------------------------------------
//      内積を求めます.
//-----------------------------------------------------------------------------
inline float Vector3::Dot(const Vector3& lhs, const Vector3& rhs)
{ return (lhs.x * rhs.x) + (lhs.y * rhs.y) + (lhs.z * rhs.z); }

//-----------------------------------------------------------------------------
//      外積を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Cross(const Vector3& lhs, const Vector3& rhs)
{
    return Vector3(
        (lhs.y * rhs.z) - (lhs.z * rhs.y),
        (lhs.z * rhs.x) - (lhs.x * rhs.z),
        (lhs.x * rhs.y) - (lhs.y * rhs.x) );
}

//-----------------------------------------------------------------------------
//      正規化を行います.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Normalize(const Vector3& value)
{
    auto mag = value.Length();
    assert(mag > 0.0f);
    return Vector3(
        value.x / mag,
        value.y / mag,
        value.z / mag);
}

//-----------------------------------------------------------------------------
//      零除算を考慮して正規化を行います.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::SafeNormalize(const Vector3& value, const Vector3& set)
{
    auto mag = value.Length();
    if (mag > 0.0f)
    {
        return Vector3(
            value.x / mag,
            value.y / mag,
            value.z / mag);
    }

    return set;
}

//-----------------------------------------------------------------------------
//      三角形の面法線を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::ComputeNormal(const Vector3& p1, const Vector3& p2, const Vector3& p3)
{
    auto v1 = p2 - p1;
    auto v2 = p3 - p1;
    auto result = Vector3::Cross(v1, v2);
    return result.Normalize();
}

//-----------------------------------------------------------------------------
//      四角形の面法線を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::ComputeQuadNormal
(
    const Vector3& p1,
    const Vector3& p2,
    const Vector3& p3,
    const Vector3& p4
)
{
    Vector3 result;
    auto n1a = Vector3::ComputeNormal(p1, p2, p3);
    auto n1b = Vector3::ComputeNormal(p1, p3, p4);
    auto n2a = Vector3::ComputeNormal(p2, p3, p4);
    auto n2b = Vector3::ComputeNormal(p2, p4, p1);
    if (Vector3::Dot(n1a, n1b) > Vector3::Dot(n2a, n2b))
    {
        result = n1a + n1b;
        result.Normalize();
    }
    else
    {
        result = n2a + n2b;
        result.Normalize();
    }
    return result;
}

//-----------------------------------------------------------------------------
//      交差角を求めます.
//-----------------------------------------------------------------------------
inline float Vector3::ComputeCrossingAngle(const Vector3& lhs, const Vector3& rhs)
{
    auto d = lhs.Length() * rhs.Length();
    if (d <= 0.0f)
    { return 0.0f; }

    auto c = Vector3::Dot(lhs, rhs) / d;
    if (c >= 1.0f)
    { return 0.0f; }

    if (c <= -1.0f)
    { return F_PI; }

    return acosf(c);
}

//-----------------------------------------------------------------------------
//      各成分の最小値を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Min(const Vector3& lhs, const Vector3& rhs)
{ 
    return Vector3(
        asdx::Min(lhs.x, rhs.x),
        asdx::Min(lhs.y, rhs.y),
        asdx::Min(lhs.z, rhs.z) );
}

//-----------------------------------------------------------------------------
//      各成分の最大値を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Max(const Vector3& lhs, const Vector3& rhs)
{
    return Vector3(
        asdx::Max(lhs.x, rhs.x),
        asdx::Max(lhs.y, rhs.y),
        asdx::Max(lhs.z, rhs.z) );
}

//-----------------------------------------------------------------------------
//      反射ベクトルを求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Reflect(const Vector3& i, const Vector3& n)
{
    auto dot = n.x * i.x + n.y * i.y + n.z * i.z;
    return Vector3(
        i.x - (2.0f * n.x) * dot,
        i.y - (2.0f * n.y) * dot,
        i.z - (2.0f * n.z) * dot );
}

//-----------------------------------------------------------------------------
//      屈折ベクトルを求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Refract(const Vector3& i, const Vector3& n, float eta)
{
    auto cosi   = (-i.x * n.x ) + (-i.y * n.y ) + (-i.z * n.z );
    auto cost2  = 1.0f - eta * eta * (1.0f - cosi * cosi );
    auto sign   = asdx::Sign(cost2);
    auto sqrtC2 = sqrtf(fabs(cost2));
    auto coeff  = eta * cosi - sqrtC2;

    return Vector3(
        sign * (eta * i.x + coeff * n.x),
        sign * (eta * i.y + coeff * n.y),
        sign * (eta * i.z + coeff * n.z) );
}

//-----------------------------------------------------------------------------
//      重心座標を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Barycentric
(
    const Vector3&  p0,
    const Vector3&  p1,
    const Vector3&  p2,
    float           a,
    float           b
)
{
    return Vector3(
        p0.x + a * (p1.x - p0.x) + b * (p2.x - p0.x),
        p0.y + a * (p1.y - p0.y) + b * (p2.y - p0.y),
        p0.z + a * (p1.z - p0.z) + b * (p2.z - p0.z) );
}

//-----------------------------------------------------------------------------
//      エルミートスプライン補間を行います.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Hermite
(
    const Vector3&  a,
    const Vector3&  t1,
    const Vector3&  b,
    const Vector3&  t2,
    float           amount
)
{
    auto c2 = amount * amount;
    auto c3 = c2 * amount;

    Vector3 result;
    if (amount <= 0.0f )
    {
        result.x = a.x;
        result.y = a.y;
        result.z = a.z;
    }
    else if (amount >= 1.0f )
    {
        result.x = b.x;
        result.y = b.y;
        result.z = b.z;
    }
    else
    {
        result.x = (2.0f * a.x - 2.0f * b.x + t2.x + t1.x) * c3 + (3.0f * b.x - 3.0f * a.x - 2.0f * t1.x - t2.x) * c3 + t1.x * amount + a.x;
        result.y = (2.0f * a.y - 2.0f * b.y + t2.y + t1.y) * c3 + (3.0f * b.y - 3.0f * a.y - 2.0f * t1.y - t2.y) * c3 + t1.y * amount + a.y;
        result.z = (2.0f * a.z - 2.0f * b.z + t2.z + t1.z) * c3 + (3.0f * b.z - 3.0f * a.z - 2.0f * t1.z - t2.z) * c3 + t1.y * amount + a.z;
    }
    return result;
}

//-----------------------------------------------------------------------------
//      Catmull-Rom スプライン補間を行います.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::CatmullRom
(
    const Vector3&  a,
    const Vector3&  b,
    const Vector3&  c,
    const Vector3&  d,
    float           amount
)
{
    auto c2 = amount * amount;
    auto c3 = c2 * amount;

    return Vector3(
        (0.5f * (2.0f * b.x + (c.x - a.x) * amount + (2.0f * a.x - 5.0f * b.x + 4.0f * c.x - d.x) * c2 + (3.0f * b.x - a.x - 3.0f * c.x + d.x) * c3)),
        (0.5f * (2.0f * b.y + (c.y - a.y) * amount + (2.0f * a.y - 5.0f * b.y + 4.0f * c.y - d.y) * c2 + (3.0f * b.y - a.y - 3.0f * c.y + d.y) * c3)),
        (0.5f * (2.0f * b.z + (c.z - a.z) * amount + (2.0f * a.z - 5.0f * b.z + 4.0f * c.z - d.z) * c2 + (3.0f * b.z - a.z - 3.0f * c.z + d.z) * c3)) );
}

//-----------------------------------------------------------------------------
//      線形補間を行います.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Lerp(const Vector3& a, const Vector3& b, float amount)
{
    return Vector3(
        a.x + amount * (b.x - a.x),
        a.y + amount * (b.y - a.y),
        a.z + amount * (b.z - a.z));
}

//-----------------------------------------------------------------------------
//      3次方程式を用いて，２つの値を補間します.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::SmoothStep(const Vector3& a, const Vector3& b, float amount)
{
    auto s = asdx::Clamp(amount, 0.0f, 1.0f);
    auto u = (3.0f * s * s) - (2.0f * s * s * s);
    return Vector3(
        a.x + u * (b.x - a.x),
        a.y + u * (b.y - a.y),
        a.z + u * (b.z - a.z) );
}

//-----------------------------------------------------------------------------
//      指定された行列を用いて，ベクトルを変換します.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Transform(const Vector3& position, const Matrix4x4& matrix)
{
    return Vector3(
        (position.x * matrix._11) + (position.y * matrix._21) + (position.z * matrix._31) + matrix._41,
        (position.x * matrix._12) + (position.y * matrix._22) + (position.z * matrix._32) + matrix._42,
        (position.x * matrix._13) + (position.y * matrix._23) + (position.z * matrix._33) + matrix._43 );
}

//-----------------------------------------------------------------------------
//      指定された行列を用いて，ベクトルを変換します.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Transform(const Vector3& position, const Matrix4x3& matrix)
{
    return Vector3(
        (position.x * matrix._11) + (position.y * matrix._21) + (position.z * matrix._31) + matrix._41,
        (position.x * matrix._12) + (position.y * matrix._22) + (position.z * matrix._32) + matrix._42,
        (position.x * matrix._13) + (position.y * matrix._23) + (position.z * matrix._33) + matrix._43 );
}

//-----------------------------------------------------------------------------
//      指定された行列を用いて，法線ベクトルを変換します.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::TransformNormal(const Vector3& normal, const Matrix4x4& matrix)
{
    return Vector3(
        (normal.x * matrix._11) + (normal.y * matrix._21) + (normal.z * matrix._31),
        (normal.x * matrix._12) + (normal.y * matrix._22) + (normal.z * matrix._32),
        (normal.x * matrix._13) + (normal.y * matrix._23) + (normal.z * matrix._33) );
}

//-----------------------------------------------------------------------------
//      指定された行列を用いて，法線ベクトルを変換します.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::TransformNormal(const Vector3& normal, const Matrix4x3& matrix)
{
    return Vector3(
        (normal.x * matrix._11) + (normal.y * matrix._21) + (normal.z * matrix._31),
        (normal.x * matrix._12) + (normal.y * matrix._22) + (normal.z * matrix._32),
        (normal.x * matrix._13) + (normal.y * matrix._23) + (normal.z * matrix._33) );
}

//-----------------------------------------------------------------------------
//      指定された行列を用いてベクトルを変換し，変換結果をw=1に射影します.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::TransformCoord(const Vector3& coords, const Matrix4x4& matrix)
{
    auto X = (coords.x * matrix._11) + (coords.y * matrix._21) + (coords.z * matrix._31) + matrix._41;
    auto Y = (coords.x * matrix._12) + (coords.y * matrix._22) + (coords.z * matrix._32) + matrix._42;
    auto Z = (coords.x * matrix._13) + (coords.y * matrix._23) + (coords.z * matrix._33) + matrix._43;
    auto W = (coords.x * matrix._14) + (coords.y * matrix._24) + (coords.z * matrix._34) + matrix._44;
    return Vector3(
        X / W,
        Y / W,
        Z / W );
}

//-----------------------------------------------------------------------------
//      スカラー3重積を求めます.
//-----------------------------------------------------------------------------
inline float Vector3::ScalarTriple(const Vector3& a, const Vector3& b, const Vector3& c)
{
    auto crossX = (b.y * c.z) - (b.z * c.y);
    auto crossY = (b.z * c.x) - (b.x * c.z);
    auto crossZ = (b.x * c.y) - (b.y * c.x);

    return (a.x * crossX) + (a.y * crossY) + (a.z * crossZ);
}

//-----------------------------------------------------------------------------
//      ベクトル3重積を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::VectorTriple(const Vector3& a, const Vector3& b, const Vector3& c)
{
    auto crossX = (b.y * c.z) - (b.z * c.y);
    auto crossY = (b.z * c.x) - (b.x * c.z);
    auto crossZ = (b.x * c.y) - (b.y * c.x);

    return Vector3(
        (a.y * crossZ) - (a.z * crossY),
        (a.z * crossX) - (a.x * crossZ),
        (a.x * crossY) - (a.y * crossX) );
}

//-----------------------------------------------------------------------------
//      四元数でベクトルを回転させます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::Rotate(const Vector3& value, const Quaternion& rotation)
{
    auto a = Quaternion(value.x, value.y, value.z, 0.0f);
    auto q = Quaternion::Conjugate(rotation);
    auto r = Quaternion::Multiply(q, a);
    r = Quaternion::Multiply(r, rotation);
    return Vector3(r.x, r.y, r.z);
}

//-----------------------------------------------------------------------------
//      四元数でベクトルを逆回転させます.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::InverseRotate(const Vector3& value, const Quaternion& rotation)
{
    auto a = Quaternion(value.x, value.y, value.z, 0.0f);
    auto r = Quaternion::Multiply(rotation, a);
    auto q = Quaternion::Conjugate(rotation);
    r = Quaternion::Multiply(r, q);
    return Vector3(r.x, r.y, r.z);
}

//-----------------------------------------------------------------------------
//      RGBの値から生成します.
//-----------------------------------------------------------------------------
inline Vector3 Vector3::FromRGB(uint8_t r, uint8_t g, uint8_t b)
{
    return Vector3(
        asdx::Saturate(float(r) / 255.0f),
        asdx::Saturate(float(g) / 255.0f),
        asdx::Saturate(float(b) / 255.0f));
}

//-----------------------------------------------------------------------------
//      指定した点が領域内に存在するかチェックします.
//-----------------------------------------------------------------------------
inline bool Vector3::InBounds(const Vector3& value, const Vector3& halfExtents)
{
    return (value.x <= halfExtents.x && value.x >= -halfExtents.x)
        && (value.y <= halfExtents.y && value.y >= -halfExtents.y)
        && (value.z <= halfExtents.z && value.z >= -halfExtents.z);
}


///////////////////////////////////////////////////////////////////////////////
// Vector4 structure
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Vector4::Vector4(const float* pf)
{
    assert(pf != nullptr);
    x = pf[0];
    y = pf[1];
    z = pf[2];
    w = pf[3];
}

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Vector4::Vector4(float scalar)
: x(scalar)
, y(scalar)
, z(scalar)
, w(scalar)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Vector4::Vector4(const Vector2& value, float nz, float nw)
: x(value.x)
, y(value.y)
, z(nz)
, w(nw)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Vector4::Vector4(const Vector3& value, float nw)
: x(value.x)
, y(value.y)
, z(value.z)
, w(nw)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Vector4::Vector4(float nx, float ny, float nz, float nw)
: x(nx)
, y(ny)
, z(nz)
, w(nw)
{ /* DO_NTOHING */ }

//-----------------------------------------------------------------------------
//      float* 型へのキャストです.
//-----------------------------------------------------------------------------
inline Vector4::operator float *()
{ return &x; }

//-----------------------------------------------------------------------------
//      const float* 型へのキャストです.
//-----------------------------------------------------------------------------
inline Vector4::operator const float *() const
{ return &x; }

//-----------------------------------------------------------------------------
//      加算代入演算子です.
//-----------------------------------------------------------------------------
inline Vector4& Vector4::operator += (const Vector4& v)
{
    x += v.x;
    y += v.y;
    z += v.z;
    w += v.w;
    return (*this);
}

//-----------------------------------------------------------------------------
//      減算代入演算子です.
//-----------------------------------------------------------------------------
inline Vector4& Vector4::operator -= (const Vector4& v)
{
    x -= v.x;
    y -= v.y;
    z -= v.z;
    w -= v.w;
    return (*this);
}

//-----------------------------------------------------------------------------
//      乗算代入演算子です.
//-----------------------------------------------------------------------------
inline Vector4& Vector4::operator *= (const Vector4& v)
{
    x *= v.x;
    y *= v.y;
    z *= v.z;
    w *= v.w;
    return (*this);
}

//-----------------------------------------------------------------------------
//      乗算代入演算子です.
//-----------------------------------------------------------------------------
inline Vector4& Vector4::operator *= (float f)
{
    x *= f;
    y *= f;
    z *= f;
    w *= f;
    return (*this);
}

//-----------------------------------------------------------------------------
//      除算代入演算子です.
//-----------------------------------------------------------------------------
inline Vector4& Vector4::operator /= (float f)
{
    assert(!IsZero(f));
    x /= f;
    y /= f;
    z /= f;
    w /= f;
    return (*this);
}

//-----------------------------------------------------------------------------
//      代入演算子です.
//-----------------------------------------------------------------------------
inline Vector4& Vector4::operator = (const Vector4& v)
{
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
    return (*this);
}

//-----------------------------------------------------------------------------
//      正符号演算子です.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::operator + () const
{ return (*this); }

//-----------------------------------------------------------------------------
//      負符号演算子です.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::operator - () const
{ return Vector4(-x, -y, -z, -w); }

//-----------------------------------------------------------------------------
//      加算演算子です.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::operator + (const Vector4& v) const
{ return Vector4(x + v.x, y + v.y, z + v.z, w + v.w); }

//-----------------------------------------------------------------------------
//      減算演算子です.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::operator - (const Vector4& v) const
{ return Vector4(x - v.x, y - v.y, z - v.z, w - v.w); }

//-----------------------------------------------------------------------------
//      乗算演算子です.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::operator * (const Vector4& v) const
{ return Vector4(x * v.x, y * v.y, z * v.z, w * v.w); }

//-----------------------------------------------------------------------------
//      乗算演算子です.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::operator * (float f) const
{ return Vector4(x * f, y * f, z * f, w * f); }

//-----------------------------------------------------------------------------
//      除算演算子です.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::operator / (float f) const
{
    assert(!IsZero(f));
    return Vector4(x / f, y / f, z / f, w / f);
}

//-----------------------------------------------------------------------------
//      乗算演算子です.
//-----------------------------------------------------------------------------
inline Vector4 operator * (float f, const Vector4& v)
{ return Vector4(f * v.x, f * v.y, f * v.z, f * v.w ); }

//-----------------------------------------------------------------------------
//      等価比較演算子です.
//-----------------------------------------------------------------------------
inline bool Vector4::operator == (const Vector4& v) const
{
    return IsEqual(x, v.x)
        && IsEqual(y, v.y)
        && IsEqual(z, v.z)
        && IsEqual(w, v.z);
}

//-----------------------------------------------------------------------------
//      非等価比較演算子です.
//-----------------------------------------------------------------------------
inline bool Vector4::operator != (const Vector4& v) const
{ 
    return !IsEqual(x, v.x)
        || !IsEqual(y, v.y)
        || !IsEqual(z, v.z)
        || !IsEqual(w, v.w);
}

//-----------------------------------------------------------------------------
//      ベクトルの大きさを求めます.
//-----------------------------------------------------------------------------
inline float Vector4::Length() const
{ return Hypot(x, y, z, w); }

//-----------------------------------------------------------------------------
//      ベクトルの大きさの2乗値を求めます.
//-----------------------------------------------------------------------------
inline float Vector4::LengthSq() const
{ return (x * x) + (y * y) + (z * z) + (w * w); }

//-----------------------------------------------------------------------------
//      正規化を行います.
//-----------------------------------------------------------------------------
inline Vector4& Vector4::Normalize()
{
    auto mag = Length();
    assert(mag > 0.0f);
    x /= mag;
    y /= mag;
    z /= mag;
    w /= mag;
    return (*this);
}

//-----------------------------------------------------------------------------
//      零除算を考慮して正規化を行います.
//-----------------------------------------------------------------------------
inline Vector4& Vector4::SafeNormalize(const Vector4& set)
{
    auto mag = Length();
    if (mag > 0.0f)
    {
        x /= mag;
        y /= mag;
        z /= mag;
        w /= mag;
    }
    else
    {
        x = set.x;
        y = set.y;
        z = set.z;
        w = set.w;
    }

    return (*this);
}

//-----------------------------------------------------------------------------
//      xyz成分をVector3型として取り出します.
//-----------------------------------------------------------------------------
inline Vector3 Vector4::ToVector3() const
{ return Vector3(x, y, z); }


///////////////////////////////////////////////////////////////////////////////
// Vector4  Methods
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      各成分の絶対値を求めます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Abs(const Vector4& value)
{ 
    return Vector4(
        fabs(value.x),
        fabs(value.y),
        fabs(value.z),
        fabs(value.w) );
}

//-----------------------------------------------------------------------------
//      全ての成分がゼロかどうかチェックします.
//-----------------------------------------------------------------------------
inline bool Vector4::All(const Vector4& value)
{
    return asdx::IsZero(value.x) 
        && asdx::IsZero(value.y)
        && asdx::IsZero(value.z)
        && asdx::IsZero(value.w);
}

//-----------------------------------------------------------------------------
//      いずれかの成分がゼロかどうかチェックします.
//-----------------------------------------------------------------------------
inline bool Vector4::Any(const Vector4& value)
{ 
    return asdx::IsZero(value.x)
        || asdx::IsZero(value.y)
        || asdx::IsZero(value.z)
        || asdx::IsZero(value.w);
}

//-----------------------------------------------------------------------------
//      正弦を求めます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Sin(const Vector4& value)
{
    return Vector4(
        std::sin(value.x),
        std::sin(value.y),
        std::sin(value.z),
        std::sin(value.w));
}

//-----------------------------------------------------------------------------
//      余弦を求めます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Cos(const Vector4& value)
{
    return Vector4(
        std::cos(value.x),
        std::cos(value.y),
        std::cos(value.z),
        std::cos(value.w));
}

//-----------------------------------------------------------------------------
//      正弦と余弦を求めます.
//-----------------------------------------------------------------------------
inline void Vector4::SinCos(const Vector4& value, Vector4& s, Vector4& c)
{
    s = Sin(value);
    c = Cos(value);
}

//-----------------------------------------------------------------------------
//      正接を求めます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Tan(const Vector4& value)
{
    return Vector4(
        std::tan(value.x),
        std::tan(value.y),
        std::tan(value.z),
        std::tan(value.w));
}

//-----------------------------------------------------------------------------
//      逆正弦を求めます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Asin(const Vector4& value)
{
    return Vector4(
        std::asin(value.x),
        std::asin(value.y),
        std::asin(value.z),
        std::asin(value.w));
}

//-----------------------------------------------------------------------------
//      逆余弦を求めます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Acos(const Vector4& value)
{
    return Vector4(
        std::acos(value.x),
        std::acos(value.y),
        std::acos(value.z),
        std::acos(value.w));
}

//-----------------------------------------------------------------------------
//      逆正接を求めます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Atan(const Vector4& value)
{
    return Vector4(
        std::atan(value.x),
        std::atan(value.y),
        std::atan(value.z),
        std::atan(value.w));
}

//-----------------------------------------------------------------------------
//      ２つの引数から逆正接を求めます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Atan2(const Vector4& b, const Vector4& a)
{
    return Vector4(
        std::atan2(b.x, a.x),
        std::atan2(b.y, a.y),
        std::atan2(b.z, a.z),
        std::atan2(b.w, a.w));
}

//-----------------------------------------------------------------------------
//      切り上げます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Ceil(const Vector4& value)
{
    return Vector4(
        std::ceil(value.x),
        std::ceil(value.y),
        std::ceil(value.z),
        std::ceil(value.w));
}

//-----------------------------------------------------------------------------
//      切り下げます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Floor(const Vector4& value)
{
    return Vector4(
        std::floor(value.x),
        std::floor(value.y),
        std::floor(value.z),
        std::floor(value.w));
}

//-----------------------------------------------------------------------------
//      近い整数に丸めます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Round(const Vector4& value)
{
    return Vector4(
        std::round(value.x),
        std::round(value.y),
        std::round(value.z),
        std::round(value.w));
}

//-----------------------------------------------------------------------------
//      HLSL互換の round() 処理を行います.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::RoundToEven(const Vector4& value)
{
    return Vector4(
        math::RoundToEven(value.x),
        math::RoundToEven(value.y),
        math::RoundToEven(value.z),
        math::RoundToEven(value.w));
}

//-----------------------------------------------------------------------------
//      小数部を取得します.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Frac(const Vector4& value)
{
    return Vector4(
        value.x - std::floor(value.x),
        value.y - std::floor(value.y),
        value.z - std::floor(value.z),
        value.w - std::floor(value.w));
}

//-----------------------------------------------------------------------------
//      剰余計算を行います.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Fmod(const Vector4& a, const Vector4& b)
{
    return Vector4(
        std::fmod(a.x, b.x),
        std::fmod(a.y, b.y),
        std::fmod(a.z, b.z),
        std::fmod(a.w, b.w));
}

//-----------------------------------------------------------------------------
//      自然対数の指数を求めます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Exp(const Vector4& value)
{
    return Vector4(
        std::exp(value.x),
        std::exp(value.y),
        std::exp(value.z),
        std::exp(value.w));
}

//-----------------------------------------------------------------------------
//      2を底とする指数を求めます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Exp2(const Vector4& value)
{
    return Vector4(
        std::exp2(value.x),
        std::exp2(value.y),
        std::exp2(value.z),
        std::exp2(value.w));
}

//-----------------------------------------------------------------------------
//      自然対数を求めます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Log(const Vector4& value)
{
    return Vector4(
        std::log(value.x),
        std::log(value.y),
        std::log(value.z),
        std::log(value.w));
}

//-----------------------------------------------------------------------------
//      常用対数を求めます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Log10(const Vector4& value)
{
    return Vector4(
        std::log10(value.x),
        std::log10(value.y),
        std::log10(value.z),
        std::log10(value.w));
}

//-----------------------------------------------------------------------------
//      2を底とする対数を求めます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Log2(const Vector4& value)
{
    return Vector4(
        std::log2(value.x),
        std::log2(value.y),
        std::log2(value.z),
        std::log2(value.w));
}

//-----------------------------------------------------------------------------
//      べき乗を求めます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Pow(const Vector4& a, const Vector4& b)
{
    return Vector4(
        std::pow(a.x, b.x),
        std::pow(a.y, b.y),
        std::pow(a.z, b.z),
        std::pow(a.w, b.w));
}

//-----------------------------------------------------------------------------
//      平方根の逆数を求めます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Rsqrt(const Vector4& value)
{
    assert(value.x > 0.0f);
    assert(value.y > 0.0f);
    assert(value.z > 0.0f);
    assert(value.w > 0.0f);
    return Vector4(
        1.0f / std::sqrt(value.x),
        1.0f / std::sqrt(value.y),
        1.0f / std::sqrt(value.z),
        1.0f / std::sqrt(value.w));
}

//-----------------------------------------------------------------------------
//      平方根を求めます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Sqrt(const Vector4& value)
{
    assert(value.x > 0.0f);
    assert(value.y > 0.0f);
    assert(value.z > 0.0f);
    assert(value.w > 0.0f);
    return Vector4(
        std::sqrt(value.x),
        std::sqrt(value.y),
        std::sqrt(value.z),
        std::sqrt(value.w));
}

//-----------------------------------------------------------------------------
//      逆数を求めます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Rcp(const Vector4& value)
{
    assert(!IsZero(value.x));
    assert(!IsZero(value.y));
    assert(!IsZero(value.z));
    assert(!IsZero(value.w));
    return Vector4(
        1.0f / value.x,
        1.0f / value.y,
        1.0f / value.z,
        1.0f / value.w);
}

//-----------------------------------------------------------------------------
//      整数部を求めます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Trunc(const Vector4& value)
{
    return Vector4(
        std::trunc(value.x),
        std::trunc(value.y),
        std::trunc(value.z),
        std::trunc(value.w));
}

//-----------------------------------------------------------------------------
//      積和演算を行います.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Mad(const Vector4& a, const Vector4& b, const Vector4& c)
{ return a * b + c; }

//-----------------------------------------------------------------------------
//      符号を求めます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Sign(const Vector4& value)
{ 
    return Vector4(
        asdx::Sign(value.x),
        asdx::Sign(value.y),
        asdx::Sign(value.z),
        asdx::Sign(value.w));
}

//-----------------------------------------------------------------------------
//      値を指定された範囲内に制限します.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Clamp(const Vector4& value, const Vector4& mini, const Vector4& maxi)
{
    return Vector4(
        asdx::Clamp(value.x, mini.x, maxi.x),
        asdx::Clamp(value.y, mini.y, maxi.y),
        asdx::Clamp(value.z, mini.z, maxi.z),
        asdx::Clamp(value.w, mini.w, maxi.w) );
}

//-----------------------------------------------------------------------------
//      指定範囲内で繰り返します.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Wrap(const Vector4& value, const Vector4& mini, const Vector4& maxi)
{
    return Vector4(
        asdx::Wrap(value.x, mini.x, maxi.x),
        asdx::Wrap(value.y, mini.y, maxi.y),
        asdx::Wrap(value.z, mini.z, maxi.z),
        asdx::Wrap(value.w, mini.w, maxi.w) );
}

//-----------------------------------------------------------------------------
//      指定された値を0～1の範囲に制限します.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Saturate(const Vector4& value)
{
    return Vector4(
        asdx::Saturate(value.x),
        asdx::Saturate(value.y),
        asdx::Saturate(value.z),
        asdx::Saturate(value.w) );
}

//-----------------------------------------------------------------------------
//      2点間距離を求めます.
//-----------------------------------------------------------------------------
inline float Vector4::Distance(const Vector4& lhs, const Vector4& rhs)
{
    return Hypot(
        rhs.x - lhs.x,
        rhs.y - lhs.y,
        rhs.z - lhs.z,
        rhs.w - lhs.w );
}

//-----------------------------------------------------------------------------
//      2点間距離の2乗値を求めます.
//-----------------------------------------------------------------------------
inline float Vector4::DistanceSq(const Vector4& lhs, const Vector4& rhs)
{
    auto X = rhs.x - lhs.x;
    auto Y = rhs.y - lhs.y;
    auto Z = rhs.z - lhs.z;
    auto W = rhs.w - lhs.w;
    return (X * X) + (Y * Y) + (Z * Z) + (W * W);
}

//-----------------------------------------------------------------------------
//      内積を求めます.
//-----------------------------------------------------------------------------
inline float Vector4::Dot(const Vector4& lhs, const Vector4& rhs)
{ return (lhs.x * rhs.x) + (lhs.y * rhs.y) + (lhs.z * rhs.z) + (lhs.w * rhs.w); }

//-----------------------------------------------------------------------------
//      正規化を行います.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Normalize(const Vector4& value)
{
    auto mag = value.Length();
    assert(mag > 0.0f);
    return Vector4(
        value.x / mag,
        value.y / mag,
        value.z / mag,
        value.w / mag );
}

//-----------------------------------------------------------------------------
//      零除算を考慮して正規化を行います.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::SafeNormalize(const Vector4& value, const Vector4& set)
{
    auto mag = value.Length();
    if (mag > 0.0f)
    {
        return Vector4(
            value.x / mag,
            value.y / mag,
            value.z / mag,
            value.w / mag );
    }

    return set;
}

//-----------------------------------------------------------------------------
//      交差角を求めます.
//-----------------------------------------------------------------------------
inline float Vector4::ComputeCrossingAngle(const Vector4& lhs, const Vector4& rhs)
{
    auto d = lhs.Length() * rhs.Length();
    if (d <= 0.0f)
    { return 0.0f; }

    auto c = Vector4::Dot(lhs, rhs) / d;
    if (c >= 1.0f)
    { return 0.0f; }

    if (c <= -1.0f)
    { return F_PI; }

    return acosf(c);
}

//-----------------------------------------------------------------------------
//      各成分の最小値を求めます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Min(const Vector4& lhs, const Vector4& rhs)
{ 
    return Vector4(
        asdx::Min(lhs.x, rhs.x),
        asdx::Min(lhs.y, rhs.y),
        asdx::Min(lhs.z, rhs.z),
        asdx::Min(lhs.w, rhs.w) );
}

//-----------------------------------------------------------------------------
//      各成分の最大値を求めます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Max(const Vector4& lhs, const Vector4& rhs)
{
    return Vector4(
        asdx::Max(lhs.x, rhs.x),
        asdx::Max(lhs.y, rhs.y),
        asdx::Max(lhs.z, rhs.z),
        asdx::Max(lhs.w, rhs.w) );
}

//-----------------------------------------------------------------------------
//      重心座標を求めます.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Barycentric
(
    const Vector4&  p0,
    const Vector4&  p1,
    const Vector4&  p2,
    float           a,
    float           b
)
{
    return Vector4(
        p0.x + a * (p1.x - p0.x) + b * (p2.x - p0.x),
        p0.y + a * (p1.y - p0.y) + b * (p2.y - p0.y),
        p0.z + a * (p1.z - p0.z) + b * (p2.z - p0.z),
        p0.w + a * (p1.w - p0.w) + b * (p2.w - p0.w) );
}

//-----------------------------------------------------------------------------
//      エルミートスプライン補間を行います.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Hermite
(
    const Vector4&  a,
    const Vector4&  t1,
    const Vector4&  b,
    const Vector4&  t2,
    float           amount
)
{
    auto c2 = amount * amount;
    auto c3 = c2 * amount;

    Vector4 result;
    if (amount <= 0.0f )
    {
        result.x = a.x;
        result.y = a.y;
        result.z = a.z;
        result.w = a.w;
    }
    else if (amount >= 1.0f )
    {
        result.x = b.x;
        result.y = b.y;
        result.z = b.z;
        result.w = b.w;
    }
    else
    {
        result.x = (2.0f * a.x - 2.0f * b.x + t2.x + t1.x) * c3 + (3.0f * b.x - 3.0f * a.x - 2.0f * t1.x - t2.x) * c3 + t1.x * amount + a.x;
        result.y = (2.0f * a.y - 2.0f * b.y + t2.y + t1.y) * c3 + (3.0f * b.y - 3.0f * a.y - 2.0f * t1.y - t2.y) * c3 + t1.y * amount + a.y;
        result.z = (2.0f * a.z - 2.0f * b.z + t2.z + t1.z) * c3 + (3.0f * b.z - 3.0f * a.z - 2.0f * t1.z - t2.z) * c3 + t1.y * amount + a.z;
        result.w = (2.0f * a.w - 2.0f * b.w + t2.w + t1.w) * c3 + (3.0f * b.w - 3.0f * a.w - 2.0f * t1.w - t2.w) * c3 + t1.w * amount + a.w;
    }
    return result;
}

//-----------------------------------------------------------------------------
//      Catmull-Rom スプライン補間を行います.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::CatmullRom
(
    const Vector4&  a,
    const Vector4&  b,
    const Vector4&  c,
    const Vector4&  d,
    float           amount
)
{
    auto c2 = amount * amount;
    auto c3 = c2 * amount;

    return Vector4(
        (0.5f * (2.0f * b.x + (c.x - a.x) * amount + (2.0f * a.x - 5.0f * b.x + 4.0f * c.x - d.x) * c2 + (3.0f * b.x - a.x - 3.0f * c.x + d.x) * c3)),
        (0.5f * (2.0f * b.y + (c.y - a.y) * amount + (2.0f * a.y - 5.0f * b.y + 4.0f * c.y - d.y) * c2 + (3.0f * b.y - a.y - 3.0f * c.y + d.y) * c3)),
        (0.5f * (2.0f * b.z + (c.z - a.z) * amount + (2.0f * a.z - 5.0f * b.z + 4.0f * c.z - d.z) * c2 + (3.0f * b.z - a.z - 3.0f * c.z + d.z) * c3)),
        (0.5f * (2.0f * b.w + (c.w - a.w) * amount + (2.0f * a.w - 5.0f * b.w + 4.0f * c.w - d.w) * c2 + (3.0f * b.w - a.w - 3.0f * c.w + d.w) * c3)) );
}

//-----------------------------------------------------------------------------
//      線形補間を行います.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Lerp(const Vector4& a, const Vector4& b, float amount)
{
    return Vector4(
        a.x + amount * (b.x - a.x),
        a.y + amount * (b.y - a.y),
        a.z + amount * (b.z - a.z),
        a.w + amount * (b.w - a.w) );
}

//-----------------------------------------------------------------------------
//      3次方程式を用いて，2つの値の間を補間します.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::SmoothStep(const Vector4& a, const Vector4& b, float amount)
{
    auto s = asdx::Clamp(amount, 0.0f, 1.0f );
    auto u = (3.0f * s * s) - (2.0f * s * s * s);
    return Vector4(
        a.x + u * (b.x - a.x),
        a.y + u * (b.y - a.y),
        a.z + u * (b.z - a.z),
        a.w + u * (b.w - a.w) );
}

//-----------------------------------------------------------------------------
//      指定された行列を用いて，ベクトルを変換します.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::Transform(const Vector4& position, const Matrix4x4& matrix)
{
    return Vector4(
        (position.x * matrix._11) + (position.y * matrix._21) + (position.z * matrix._31) + (position.w * matrix._41),
        (position.x * matrix._12) + (position.y * matrix._22) + (position.z * matrix._32) + (position.w * matrix._42),
        (position.x * matrix._13) + (position.y * matrix._23) + (position.z * matrix._33) + (position.w * matrix._43),
        (position.x * matrix._14) + (position.y * matrix._24) + (position.z * matrix._34) + (position.w * matrix._44) );
}

//-----------------------------------------------------------------------------
//      平面式を正規化します.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::NormalizePlane(const Vector4& value)
{
    auto mag = sqrt(value.x * value.x + value.y * value.y + value.z * value.z);
    return Vector4(value.x / mag, value.y / mag, value.z / mag, value.w / mag);
}

//-----------------------------------------------------------------------------
//      平面と点の距離を求めます.
//-----------------------------------------------------------------------------
inline float Vector4::PlaneDistance(const Vector4& plane, const Vector3& point)
{ return plane.x * point.x + plane.y * point.y + plane.z * point.z + plane.w; }

//-----------------------------------------------------------------------------
//      平面式を変換します.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::TransformPlane(const Vector4& plane, const Quaternion& rotation, const Vector3& translation)
{
    auto normal = Vector3::Rotate(plane.ToVector3(), rotation);
    auto d = plane.w - Vector3::Dot(normal, translation);
    return Vector4(normal, d);
}

//-----------------------------------------------------------------------------
//      RGBAの値から生成します.
//-----------------------------------------------------------------------------
inline Vector4 Vector4::FromRGBA(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
    return Vector4(
        asdx::Saturate(float(r) / 255.0f),
        asdx::Saturate(float(g) / 255.0f),
        asdx::Saturate(float(b) / 255.0f),
        asdx::Saturate(float(a) / 255.0f));
}


///////////////////////////////////////////////////////////////////////////////
// Matrix4x4 structure (row-major)
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      コンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Matrix4x4::Matrix4x4()
: _11(1.0f), _12(0.0f), _13(0.0f), _14(0.0f)
, _21(0.0f), _22(1.0f), _23(0.0f), _24(0.0f)
, _31(0.0f), _32(0.0f), _33(1.0f), _34(0.0f)
, _41(0.0f), _42(0.0f), _43(0.0f), _44(1.0f)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Matrix4x4::Matrix4x4(const float* pf)
{
    assert(pf != nullptr);
    _11 = pf[0];    _12 = pf[1];    _13 = pf[2];    _14 = pf[3];
    _21 = pf[4];    _22 = pf[5];    _23 = pf[6];    _24 = pf[7];
    _31 = pf[8];    _32 = pf[9];    _33 = pf[10];   _34 = pf[11];
    _41 = pf[12];   _42 = pf[13];   _43 = pf[14];   _44 = pf[15];
}

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Matrix4x4::Matrix4x4
(
    float _f11, float _f12, float _f13, float _f14,
    float _f21, float _f22, float _f23, float _f24,
    float _f31, float _f32, float _f33, float _f34,
    float _f41, float _f42, float _f43, float _f44 
)
{
    _11 = _f11; _12 = _f12; _13 = _f13; _14 = _f14;
    _21 = _f21; _22 = _f22; _23 = _f23; _24 = _f24;
    _31 = _f31; _32 = _f32; _33 = _f33; _34 = _f34;
    _41 = _f41; _42 = _f42; _43 = _f43; _44 = _f44;
}

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Matrix4x4::Matrix4x4(const Vector4& v1, const Vector4& v2, const Vector4& v3, const Vector4& v4)
{
    _11 = v1.x; _12 = v1.y; _13 = v1.z; _14 = v1.z;
    _21 = v2.x; _22 = v2.y; _23 = v2.z; _24 = v2.z;
    _31 = v3.x; _32 = v3.y; _33 = v3.z; _34 = v3.z;
    _41 = v4.x; _42 = v4.y; _43 = v4.z; _44 = v4.z;
}

//-----------------------------------------------------------------------------
//      インデクサです.
//-----------------------------------------------------------------------------
inline float& Matrix4x4::operator () (uint32_t row, uint32_t col)
{ return m[row][col]; }

//-----------------------------------------------------------------------------
//      インデクサです(const版).
//-----------------------------------------------------------------------------
inline const float& Matrix4x4::operator () (uint32_t row, uint32_t col) const
{ return m[row][col]; }

//-----------------------------------------------------------------------------
//      float* 型へのキャストです.
//-----------------------------------------------------------------------------
inline Matrix4x4::operator float* ()
{ return &_11; }

//-----------------------------------------------------------------------------
//      const float* 型へのキャストです.
//-----------------------------------------------------------------------------
inline Matrix4x4::operator const float* () const 
{ return &_11; }

//-----------------------------------------------------------------------------
//      乗算代入演算子です.
//-----------------------------------------------------------------------------
inline Matrix4x4& Matrix4x4::operator *= (const Matrix4x4 &value)
{
    auto m11 = (_11 * value._11) + (_12 * value._21) + (_13 * value._31) + (_14 * value._41);
    auto m12 = (_11 * value._12) + (_12 * value._22) + (_13 * value._32) + (_14 * value._42);
    auto m13 = (_11 * value._13) + (_12 * value._23) + (_13 * value._33) + (_14 * value._43);
    auto m14 = (_11 * value._14) + (_12 * value._24) + (_13 * value._34) + (_14 * value._44);

    auto m21 = (_21 * value._11) + (_22 * value._21) + (_23 * value._31) + (_24 * value._41);
    auto m22 = (_21 * value._12) + (_22 * value._22) + (_23 * value._32) + (_24 * value._42);
    auto m23 = (_21 * value._13) + (_22 * value._23) + (_23 * value._33) + (_24 * value._43);
    auto m24 = (_21 * value._14) + (_22 * value._24) + (_23 * value._34) + (_24 * value._44);

    auto m31 = (_31 * value._11) + (_32 * value._21) + (_33 * value._31) + (_34 * value._41);
    auto m32 = (_31 * value._12) + (_32 * value._22) + (_33 * value._32) + (_34 * value._42);
    auto m33 = (_31 * value._13) + (_32 * value._23) + (_33 * value._33) + (_34 * value._43);
    auto m34 = (_31 * value._14) + (_32 * value._24) + (_33 * value._34) + (_34 * value._44);

    auto m41 = (_41 * value._11) + (_42 * value._21) + (_43 * value._31) + (_44 * value._41);
    auto m42 = (_41 * value._12) + (_42 * value._22) + (_43 * value._32) + (_44 * value._42);
    auto m43 = (_41 * value._13) + (_42 * value._23) + (_43 * value._33) + (_44 * value._43);
    auto m44 = (_41 * value._14) + (_42 * value._24) + (_43 * value._34) + (_44 * value._44);

    _11 = m11;  _12 = m12;  _13 = m13;  _14 = m14;
    _21 = m21;  _22 = m22;  _23 = m23;  _24 = m24;
    _31 = m31;  _32 = m32;  _33 = m33;  _34 = m34;
    _41 = m41;  _42 = m42;  _43 = m43;  _44 = m44;

    return (*this);
}

//-----------------------------------------------------------------------------
//      加算代入演算子です.
//-----------------------------------------------------------------------------
inline Matrix4x4& Matrix4x4::operator += (const Matrix4x4& mat)
{
    _11 += mat._11; _12 += mat._12; _13 += mat._13; _14 += mat._14;
    _21 += mat._21; _22 += mat._22; _23 += mat._23; _24 += mat._24;
    _31 += mat._31; _32 += mat._32; _33 += mat._33; _34 += mat._34;
    _41 += mat._41; _42 += mat._42; _43 += mat._43; _44 += mat._44;
    return (*this);
}

//-----------------------------------------------------------------------------
//      減算代入演算子です.
//-----------------------------------------------------------------------------
inline Matrix4x4& Matrix4x4::operator -= (const Matrix4x4& mat)
{
    _11 -= mat._11; _12 -= mat._12; _13 -= mat._13; _14 -= mat._14;
    _21 -= mat._21; _22 -= mat._22; _23 -= mat._23; _24 -= mat._24;
    _31 -= mat._31; _32 -= mat._32; _33 -= mat._33; _34 -= mat._34;
    _41 -= mat._41; _42 -= mat._42; _43 -= mat._43; _44 -= mat._44;
    return (*this);
}

//-----------------------------------------------------------------------------
//      乗算代入演算子です.
//-----------------------------------------------------------------------------
inline Matrix4x4& Matrix4x4::operator *= (float f)
{
    _11 *= f; _12 *= f; _13 *= f; _14 *= f;
    _21 *= f; _22 *= f; _23 *= f; _24 *= f;
    _31 *= f; _32 *= f; _33 *= f; _34 *= f;
    _41 *= f; _42 *= f; _43 *= f; _44 *= f;
    return (*this);
}

//-----------------------------------------------------------------------------
//      除算代入演算子です.
//-----------------------------------------------------------------------------
inline Matrix4x4& Matrix4x4::operator /= (float f)
{
    assert(!IsZero(f));
    _11 /= f; _12 /= f; _13 /= f; _14 /= f;
    _21 /= f; _22 /= f; _23 /= f; _24 /= f;
    _31 /= f; _32 /= f; _33 /= f; _34 /= f;
    _41 /= f; _42 /= f; _43 /= f; _44 /= f;
    return (*this);
}

//-----------------------------------------------------------------------------
//      代入演算子です.
//-----------------------------------------------------------------------------
inline Matrix4x4& Matrix4x4::operator = (const Matrix4x4& value)
{
    memcpy(&_11, &value._11, sizeof(Matrix4x4));
    return (*this);
}

//-----------------------------------------------------------------------------
//      正符号演算子です.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::operator + () const
{ return (*this); }

//-----------------------------------------------------------------------------
//      負符号演算子です.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::operator - () const
{
    return Matrix4x4(
        -_11, -_12, -_13, -_14,
        -_21, -_22, -_23, -_24,
        -_31, -_32, -_33, -_34,
        -_41, -_42, -_43, -_44 );
}

//-----------------------------------------------------------------------------
//      乗算演算子です.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::operator * (const Matrix4x4& value) const
{
    return Matrix4x4(
        (_11 * value._11) + (_12 * value._21) + (_13 * value._31) + (_14 * value._41),
        (_11 * value._12) + (_12 * value._22) + (_13 * value._32) + (_14 * value._42),
        (_11 * value._13) + (_12 * value._23) + (_13 * value._33) + (_14 * value._43),
        (_11 * value._14) + (_12 * value._24) + (_13 * value._34) + (_14 * value._44),

        (_21 * value._11) + (_22 * value._21) + (_23 * value._31) + (_24 * value._41),
        (_21 * value._12) + (_22 * value._22) + (_23 * value._32) + (_24 * value._42),
        (_21 * value._13) + (_22 * value._23) + (_23 * value._33) + (_24 * value._43),
        (_21 * value._14) + (_22 * value._24) + (_23 * value._34) + (_24 * value._44),

        (_31 * value._11) + (_32 * value._21) + (_33 * value._31) + (_34 * value._41),
        (_31 * value._12) + (_32 * value._22) + (_33 * value._32) + (_34 * value._42),
        (_31 * value._13) + (_32 * value._23) + (_33 * value._33) + (_34 * value._43),
        (_31 * value._14) + (_32 * value._24) + (_33 * value._34) + (_34 * value._44),

        (_41 * value._11) + (_42 * value._21) + (_43 * value._31) + (_44 * value._41),
        (_41 * value._12) + (_42 * value._22) + (_43 * value._32) + (_44 * value._42),
        (_41 * value._13) + (_42 * value._23) + (_43 * value._33) + (_44 * value._43),
        (_41 * value._14) + (_42 * value._24) + (_43 * value._34) + (_44 * value._44) );
}

//-----------------------------------------------------------------------------
//      加算演算子です.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::operator + (const Matrix4x4& mat) const
{
    return Matrix4x4(
        _11 + mat._11, _12 + mat._12, _13 + mat._13, _14 + mat._14,
        _21 + mat._21, _22 + mat._22, _23 + mat._23, _24 + mat._24,
        _31 + mat._31, _32 + mat._32, _33 + mat._33, _34 + mat._34,
        _41 + mat._41, _42 + mat._42, _43 + mat._43, _44 + mat._44 );
}

//-----------------------------------------------------------------------------
//      減算演算子です.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::operator - (const Matrix4x4& mat) const
{
    return Matrix4x4(
        _11 - mat._11, _12 - mat._12, _13 - mat._13, _14 - mat._14,
        _21 - mat._21, _22 - mat._22, _23 - mat._23, _24 - mat._24,
        _31 - mat._31, _32 - mat._32, _33 - mat._33, _34 - mat._34,
        _41 - mat._41, _42 - mat._42, _43 - mat._43, _44 - mat._44 );
}

//-----------------------------------------------------------------------------
//      乗算演算子です.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::operator * (float f) const
{
    return Matrix4x4(
        _11 * f, _12 * f, _13 * f, _14 * f,
        _21 * f, _22 * f, _23 * f, _24 * f,
        _31 * f, _32 * f, _33 * f, _34 * f,
        _41 * f, _42 * f, _43 * f, _44 * f );
}

//-----------------------------------------------------------------------------
//      除算演算子です.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::operator / (float f) const
{
    assert(!IsZero(f));
    return Matrix4x4(
        _11 / f, _12 / f, _13 / f, _14 / f,
        _21 / f, _22 / f, _23 / f, _24 / f,
        _31 / f, _32 / f, _33 / f, _34 / f,
        _41 / f, _42 / f, _43 / f, _44 / f);
}

//-----------------------------------------------------------------------------
//      乗算演算子です.
//-----------------------------------------------------------------------------
inline Matrix4x4 operator * (float f, const Matrix4x4& mat)
{
    return Matrix4x4(
        f * mat._11, f * mat._12, f * mat._13, f * mat._14,
        f * mat._21, f * mat._22, f * mat._23, f * mat._24,
        f * mat._31, f * mat._32, f * mat._33, f * mat._34,
        f * mat._41, f * mat._42, f * mat._43, f * mat._44 );
}

//-----------------------------------------------------------------------------
//      等価比較演算子です.
//-----------------------------------------------------------------------------
inline bool Matrix4x4::operator == (const Matrix4x4& mat) const
{ return (0 == memcmp(this, &mat, sizeof(Matrix4x4))); }

//-----------------------------------------------------------------------------
//      非等価比較演算子です.
//-----------------------------------------------------------------------------
inline bool Matrix4x4::operator != (const Matrix4x4& mat) const
{ return (0 != memcmp(this, &mat, sizeof(Matrix4x4))); }

//-----------------------------------------------------------------------------
//      行列式を求めます.
//-----------------------------------------------------------------------------
inline float Matrix4x4::Determinant() const
{
    return
        _11 * _22 * _33 * _44 + _11 * _23 * _34 * _42 +
        _11 * _24 * _32 * _43 + _12 * _21 * _34 * _43 +
        _12 * _23 * _31 * _44 + _12 * _24 * _33 * _41 +
        _13 * _21 * _32 * _44 + _13 * _22 * _34 * _41 +
        _13 * _24 * _31 * _42 + _14 * _21 * _33 * _42 +
        _14 * _22 * _31 * _43 + _14 * _23 * _32 * _41 -
        _11 * _22 * _34 * _43 - _11 * _23 * _32 * _44 -
        _11 * _24 * _33 * _42 - _12 * _21 * _33 * _44 -
        _12 * _23 * _34 * _41 - _12 * _24 * _31 * _43 -
        _13 * _21 * _34 * _42 - _13 * _22 * _31 * _44 -
        _13 * _24 * _32 * _41 - _14 * _21 * _32 * _43 -
        _14 * _22 * _33 * _41 - _14 * _23 * _31 * _42;
}

//-----------------------------------------------------------------------------
//      単位行列化します.
//-----------------------------------------------------------------------------
inline Matrix4x4& Matrix4x4::Identity()
{
    _11 = _22 = _33 = _44 = 1.0f;
    _12 = _13 = _14 =
    _21 = _23 = _24 =
    _31 = _32 = _34 =
    _41 = _42 = _43 = 0.0f;
    return (*this);
}

//----------------------------------------------------------------------------
//      基底Xベクトルを取得します.
//----------------------------------------------------------------------------
inline Vector3 Matrix4x4::GetBasisX() const
{ return Vector3(_11, _21, _31); }

//----------------------------------------------------------------------------
//      基底Yベクトルを取得します.
//----------------------------------------------------------------------------
inline Vector3 Matrix4x4::GetBasisY() const
{ return Vector3(_12, _22, _32); }

//----------------------------------------------------------------------------
//      基底Zベクトルを取得します.
//----------------------------------------------------------------------------
inline Vector3 Matrix4x4::GetBasisZ() const
{ return Vector3(_13, _23, _33); }

//-----------------------------------------------------------------------------
//      スケール成分を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Matrix4x4::CalcScale() const
{
    auto x = GetBasisX().Length();
    auto y = GetBasisY().Length();
    auto z = GetBasisZ().Length();
    return Vector3(x, y, z);
}

//-----------------------------------------------------------------------------
//      平行移動成分を取得します.
//-----------------------------------------------------------------------------
inline Vector3 Matrix4x4::GetPosition() const
{ return Vector3(_41, _42, _43); }


///////////////////////////////////////////////////////////////////////////////
// Matrix4x4 Methods (row-major)
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      単位行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateIdentity()
{
    return Matrix4x4(
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f );
}

//-----------------------------------------------------------------------------
//      単位行列かどうかチェックします.
//-----------------------------------------------------------------------------
inline bool Matrix4x4::IsIdentity(const Matrix4x4 &value)
{
    return (
           IsEqual(value.m[0][0], 1.0f)
        && IsEqual(value.m[0][1], 0.0f) 
        && IsEqual(value.m[0][2], 0.0f)
        && IsEqual(value.m[0][3], 0.0f)

        && IsEqual(value.m[1][0], 0.0f)
        && IsEqual(value.m[1][1], 1.0f)
        && IsEqual(value.m[1][2], 0.0f)
        && IsEqual(value.m[1][3], 0.0f)

        && IsEqual(value.m[2][0], 0.0f)
        && IsEqual(value.m[2][1], 0.0f)
        && IsEqual(value.m[2][2], 1.0f)
        && IsEqual(value.m[2][3], 0.0f)

        && IsEqual(value.m[3][0], 0.0f)
        && IsEqual(value.m[3][1], 0.0f)
        && IsEqual(value.m[3][2], 0.0f)
        && IsEqual(value.m[3][3], 1.0f) );
}

//-----------------------------------------------------------------------------
//      行列を転置します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::Transpose(const Matrix4x4& value)
{
    return Matrix4x4(
        value._11, value._21, value._31, value._41,
        value._12, value._22, value._32, value._42,
        value._13, value._23, value._33, value._43,
        value._14, value._24, value._34, value._44 );
}

//-----------------------------------------------------------------------------
//      行列同士を乗算します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::Multiply(const Matrix4x4& lhs, const Matrix4x4& rhs)
{
    return Matrix4x4(
        (lhs._11 * rhs._11) + (lhs._12 * rhs._21) + (lhs._13 * rhs._31) + (lhs._14 * rhs._41),
        (lhs._11 * rhs._12) + (lhs._12 * rhs._22) + (lhs._13 * rhs._32) + (lhs._14 * rhs._42),
        (lhs._11 * rhs._13) + (lhs._12 * rhs._23) + (lhs._13 * rhs._33) + (lhs._14 * rhs._43),
        (lhs._11 * rhs._14) + (lhs._12 * rhs._24) + (lhs._13 * rhs._34) + (lhs._14 * rhs._44),

        (lhs._21 * rhs._11) + (lhs._22 * rhs._21) + (lhs._23 * rhs._31) + (lhs._24 * rhs._41),
        (lhs._21 * rhs._12) + (lhs._22 * rhs._22) + (lhs._23 * rhs._32) + (lhs._24 * rhs._42),
        (lhs._21 * rhs._13) + (lhs._22 * rhs._23) + (lhs._23 * rhs._33) + (lhs._24 * rhs._43),
        (lhs._21 * rhs._14) + (lhs._22 * rhs._24) + (lhs._23 * rhs._34) + (lhs._24 * rhs._44),

        (lhs._31 * rhs._11) + (lhs._32 * rhs._21) + (lhs._33 * rhs._31) + (lhs._34 * rhs._41),
        (lhs._31 * rhs._12) + (lhs._32 * rhs._22) + (lhs._33 * rhs._32) + (lhs._34 * rhs._42),
        (lhs._31 * rhs._13) + (lhs._32 * rhs._23) + (lhs._33 * rhs._33) + (lhs._34 * rhs._43),
        (lhs._31 * rhs._14) + (lhs._32 * rhs._24) + (lhs._33 * rhs._34) + (lhs._34 * rhs._44),

        (lhs._41 * rhs._11) + (lhs._42 * rhs._21) + (lhs._43 * rhs._31) + (lhs._44 * rhs._41),
        (lhs._41 * rhs._12) + (lhs._42 * rhs._22) + (lhs._43 * rhs._32) + (lhs._44 * rhs._42),
        (lhs._41 * rhs._13) + (lhs._42 * rhs._23) + (lhs._43 * rhs._33) + (lhs._44 * rhs._43),
        (lhs._41 * rhs._14) + (lhs._42 * rhs._24) + (lhs._43 * rhs._34) + (lhs._44 * rhs._44) );
}


//-----------------------------------------------------------------------------
//      スカラー乗算します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::Multiply(const Matrix4x4& value, float scaleFactor)
{
    return Matrix4x4(
        value._11 * scaleFactor, value._12 * scaleFactor, value._13 * scaleFactor, value._14 * scaleFactor,
        value._21 * scaleFactor, value._22 * scaleFactor, value._23 * scaleFactor, value._24 * scaleFactor,
        value._31 * scaleFactor, value._32 * scaleFactor, value._33 * scaleFactor, value._34 * scaleFactor,
        value._41 * scaleFactor, value._42 * scaleFactor, value._43 * scaleFactor, value._44 * scaleFactor );
}

//-----------------------------------------------------------------------------
//      行列同士を乗算し，乗算結果を転置します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::MultiplyTranspose(const Matrix4x4& lhs, const Matrix4x4& rhs)
{
    return Matrix4x4(
        (lhs._11 * rhs._11) + (lhs._12 * rhs._21) + (lhs._13 * rhs._31) + (lhs._14 * rhs._41),
        (lhs._21 * rhs._11) + (lhs._22 * rhs._21) + (lhs._23 * rhs._31) + (lhs._24 * rhs._41),
        (lhs._31 * rhs._11) + (lhs._32 * rhs._21) + (lhs._33 * rhs._31) + (lhs._34 * rhs._41),
        (lhs._41 * rhs._11) + (lhs._42 * rhs._21) + (lhs._43 * rhs._31) + (lhs._44 * rhs._41),

        (lhs._11 * rhs._12) + (lhs._12 * rhs._22) + (lhs._13 * rhs._32) + (lhs._14 * rhs._42),
        (lhs._21 * rhs._12) + (lhs._22 * rhs._22) + (lhs._23 * rhs._32) + (lhs._24 * rhs._42),
        (lhs._31 * rhs._12) + (lhs._32 * rhs._22) + (lhs._33 * rhs._32) + (lhs._34 * rhs._42),
        (lhs._41 * rhs._12) + (lhs._42 * rhs._22) + (lhs._43 * rhs._32) + (lhs._44 * rhs._42),

        (lhs._11 * rhs._13) + (lhs._12 * rhs._23) + (lhs._13 * rhs._33) + (lhs._14 * rhs._43),
        (lhs._21 * rhs._13) + (lhs._22 * rhs._23) + (lhs._23 * rhs._33) + (lhs._24 * rhs._43),
        (lhs._31 * rhs._13) + (lhs._32 * rhs._23) + (lhs._33 * rhs._33) + (lhs._34 * rhs._43),
        (lhs._41 * rhs._13) + (lhs._42 * rhs._23) + (lhs._43 * rhs._33) + (lhs._44 * rhs._43),

        (lhs._11 * rhs._14) + (lhs._12 * rhs._24) + (lhs._13 * rhs._34) + (lhs._14 * rhs._44),
        (lhs._21 * rhs._14) + (lhs._22 * rhs._24) + (lhs._23 * rhs._34) + (lhs._24 * rhs._44),
        (lhs._31 * rhs._14) + (lhs._32 * rhs._24) + (lhs._33 * rhs._34) + (lhs._34 * rhs._44),
        (lhs._41 * rhs._14) + (lhs._42 * rhs._24) + (lhs._43 * rhs._34) + (lhs._44 * rhs._44) );
}

//-----------------------------------------------------------------------------
//      逆行列を求めます.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::Invert(const Matrix4x4& value)
{
    auto det = value.Determinant();
    assert(!IsZero(det));

    auto m11 = value._22*value._33*value._44 + value._23*value._34*value._42 + value._24*value._32*value._43 - value._22*value._34*value._43 - value._23*value._32*value._44 - value._24*value._33*value._42;
    auto m12 = value._12*value._34*value._43 + value._13*value._32*value._44 + value._14*value._33*value._42 - value._12*value._33*value._44 - value._13*value._34*value._42 - value._14*value._32*value._43;
    auto m13 = value._12*value._23*value._44 + value._13*value._24*value._42 + value._14*value._22*value._43 - value._12*value._24*value._43 - value._13*value._22*value._44 - value._14*value._23*value._42;
    auto m14 = value._12*value._24*value._33 + value._13*value._22*value._34 + value._14*value._23*value._32 - value._12*value._23*value._34 - value._13*value._24*value._32 - value._14*value._22*value._33;

    auto m21 = value._21*value._34*value._43 + value._23*value._31*value._44 + value._24*value._33*value._41 - value._21*value._33*value._44 - value._23*value._34*value._41 - value._24*value._31*value._43;
    auto m22 = value._11*value._33*value._44 + value._13*value._34*value._41 + value._14*value._31*value._43 - value._11*value._34*value._43 - value._13*value._31*value._44 - value._14*value._33*value._41;
    auto m23 = value._11*value._24*value._43 + value._13*value._21*value._44 + value._14*value._23*value._41 - value._11*value._23*value._44 - value._13*value._24*value._41 - value._14*value._21*value._43;
    auto m24 = value._11*value._23*value._34 + value._13*value._24*value._31 + value._14*value._21*value._33 - value._11*value._24*value._33 - value._13*value._21*value._34 - value._14*value._23*value._31;

    auto m31 = value._21*value._32*value._44 + value._22*value._34*value._41 + value._24*value._31*value._42 - value._21*value._34*value._42 - value._22*value._31*value._44 - value._24*value._32*value._41;
    auto m32 = value._11*value._34*value._42 + value._12*value._31*value._44 + value._14*value._32*value._41 - value._11*value._32*value._44 - value._12*value._34*value._41 - value._14*value._31*value._42;
    auto m33 = value._11*value._22*value._44 + value._12*value._24*value._41 + value._14*value._21*value._42 - value._11*value._24*value._42 - value._12*value._21*value._44 - value._14*value._22*value._41;
    auto m34 = value._11*value._24*value._32 + value._12*value._21*value._34 + value._14*value._22*value._31 - value._11*value._22*value._34 - value._12*value._24*value._31 - value._14*value._21*value._32;

    auto m41 = value._21*value._33*value._42 + value._22*value._31*value._43 + value._23*value._32*value._41 - value._21*value._32*value._43 - value._22*value._33*value._41 - value._23*value._31*value._42;
    auto m42 = value._11*value._32*value._43 + value._12*value._33*value._41 + value._13*value._31*value._42 - value._11*value._33*value._42 - value._12*value._31*value._43 - value._13*value._32*value._41;
    auto m43 = value._11*value._23*value._42 + value._12*value._21*value._43 + value._13*value._22*value._41 - value._11*value._22*value._43 - value._12*value._23*value._41 - value._13*value._21*value._42;
    auto m44 = value._11*value._22*value._33 + value._12*value._23*value._31 + value._13*value._21*value._32 - value._11*value._23*value._32 - value._12*value._21*value._33 - value._13*value._22*value._31;

    return Matrix4x4(
        m11 / det, m12 / det, m13 / det, m14 / det,
        m21 / det, m22 / det, m23 / det, m24 / det,
        m31 / det, m32 / det, m33 / det, m34 / det,
        m41 / det, m42 / det, m43 / det, m44 / det );
}

//-----------------------------------------------------------------------------
//      拡大・縮小行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateScale(float scale)
{
    return Matrix4x4(
       scale,   0.0f,   0.0f,   0.0f,
        0.0f,  scale,   0.0f,   0.0f,
        0.0f,   0.0f,  scale,   0.0f,
        0.0f,   0.0f,   0.0f,   1.0f );
}

//-----------------------------------------------------------------------------
//      拡大・縮小行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateScale(float xScale, float yScale, float zScale)
{
    return Matrix4x4(
        xScale, 0.0f,   0.0f,   0.0f,
        0.0f,   yScale, 0.0f,   0.0f,
        0.0f,   0.0f,   zScale, 0.0f,
        0.0f,   0.0f,   0.0f,   1.0f );
}

//-----------------------------------------------------------------------------
//      拡大・縮小行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateScale(const Vector3& scales)
{
    return Matrix4x4(
        scales.x,   0.0f,       0.0f,       0.0f,
        0.0f,       scales.y,   0.0f,       0.0f,
        0.0f,       0.0f,       scales.z,   0.0f,
        0.0f,       0.0f,       0.0f,       1.0f );
}

//-----------------------------------------------------------------------------
//      平行移動行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateTranslation(float xPos, float yPos, float zPos)
{
    return Matrix4x4(
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        xPos, yPos, zPos, 1.0f );
}

//-----------------------------------------------------------------------------
//      平行移動行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateTranslation(const Vector3& pos)
{
    return Matrix4x4(
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        pos.x, pos.y, pos.z, 1.0f );
}

//-----------------------------------------------------------------------------
//      X軸周りの回転行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateRotationX(float radian)
{
    auto cosRad = cosf(radian);
    auto sinRad = sinf(radian);
    return Matrix4x4(
        1.0f,   0.0f,   0.0f,   0.0f,
        0.0f,   cosRad, sinRad, 0.0f,
        0.0f,  -sinRad, cosRad, 0.0f,
        0.0f,   0.0f,   0.0f,   1.0f );
}

//-----------------------------------------------------------------------------
//      Y軸周りの回転行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateRotationY(float radian)
{
    auto cosRad = cosf(radian);
    auto sinRad = sinf(radian);

    return Matrix4x4(
        cosRad, 0.0f,  -sinRad, 0.0f,
        0.0f,   1.0f,   0.0f,   0.0f,
        sinRad, 0.0f,   cosRad, 0.0f,
        0.0f,   0.0f,   0.0f,   1.0f );
}

//-----------------------------------------------------------------------------
//      Z軸周りの回転行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateRotationZ(float radian)
{
    auto cosRad = cosf(radian);
    auto sinRad = sinf(radian);

    return Matrix4x4(
        cosRad, sinRad, 0.0f, 0.0f,
       -sinRad, cosRad, 0.0f, 0.0f,
        0.0f,   0.0f,   1.0f, 0.0f,
        0.0f,   0.0f,   0.0f, 1.0f );
}

//-----------------------------------------------------------------------------
//      四元数から回転行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateFromQuaternion(const Quaternion& qua)
{
    auto xx = qua.x * qua.x;
    auto yy = qua.y * qua.y;
    auto zz = qua.z * qua.z;

    auto xy = qua.x * qua.y;
    auto zw = qua.z * qua.w;
    auto xz = qua.x * qua.z;

    auto yw = qua.y * qua.w;
    auto yz = qua.y * qua.z;
    auto xw = qua.x * qua.w;

    return Matrix4x4(
        1.0f - 2.0f * (yy + zz),
        2.0f * (xy + zw),
        2.0f * (xz - yw),
        0.0f,

        2.0f * (xy - zw),
        1.0f - 2.0f * (xx + zz),
        2.0f * (yz + xw),
        0.0f,

        2.0f * (xz + yw),
        2.0f * (yz - xw),
        1.0f - 2.0f * (xx + yy),
        0.0f,

        0.0f,
        0.0f,
        0.0f,
        1.0f);
}

//-----------------------------------------------------------------------------
//      指定された軸と角度から回転行列を求めます.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateFromAxisAngle(const Vector3& axis, float radian)
{
    auto sinRad = sinf(radian);
    auto cosRad = cosf(radian);
    auto a = 1.0f -cosRad;
    
    auto ab = axis.x * axis.y * a;
    auto bc = axis.y * axis.z * a;
    auto ca = axis.z * axis.x * a;
    auto tx = axis.x * axis.x;
    auto ty = axis.y * axis.y;
    auto tz = axis.z * axis.z;

    return Matrix4x4(
        tx + cosRad * (1.0f - tx),
        ab + axis.z * sinRad,
        ca - axis.y * sinRad,
        0.0f,

        ab - axis.z * sinRad,
        ty + cosRad * (1.0f - ty),
        bc + axis.x * sinRad,
        0.0f,

        ca + axis.y * sinRad,
        bc - axis.x * sinRad,
        tz + cosRad * (1.0f - tz),
        0.0f,

        0.0f,
        0.0f,
        0.0f,
        1.0f);
}

//-----------------------------------------------------------------------------
//      ヨー・ピッチ・ロール角から回転行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateRotationFromYawPitchRoll(float yaw, float pitch, float roll)
{
    auto cp = cosf(pitch);
    auto sp = sinf(pitch);

    auto cy = cosf(yaw);
    auto sy = sinf(yaw);

    auto cr = cosf(roll);
    auto sr = sinf(roll);

    return Matrix4x4(
        cr * cy + sr * sp * sy,
        sr * cp,
        sr * sp * cy - cr * sy,
        0.0f,

        cr * sp * sy - sr * cy,
        cr * cp,
        sr * sy + cr * sp * cy,
        0.0f,

        cp * sy,
        -sp,
        cp * cy,
        0.0f,

        0.0f,
        0.0f,
        0.0f,
        1.0f
    );
}

//-----------------------------------------------------------------------------
//      注視点を基にビュー行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateLookAt
(
    const Vector3& cameraPosition,
    const Vector3& cameraTarget,
    const Vector3& cameraUpVector
)
{
    auto zaxis = cameraPosition - cameraTarget;
    zaxis.Normalize();

    auto xaxis = Vector3::Cross(cameraUpVector, zaxis);
    xaxis.Normalize();

    auto yaxis = Vector3::Cross(zaxis, xaxis);
    yaxis.Normalize();

    return Matrix4x4(
        xaxis.x, yaxis.x, zaxis.x, 0.0f,
        xaxis.y, yaxis.y, zaxis.y, 0.0f,
        xaxis.z, yaxis.z, zaxis.z, 0.0f,
        -Vector3::Dot(xaxis, cameraPosition),
        -Vector3::Dot(yaxis, cameraPosition),
        -Vector3::Dot(zaxis, cameraPosition),
        1.0f );
}

//-----------------------------------------------------------------------------
//      視線ベクトルを基にビュー行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateLookTo
(
    const Vector3& cameraPosition,
    const Vector3& cameraDir,
    const Vector3& cameraUpVector
)
{
    auto zaxis = -cameraDir;
    zaxis.Normalize();

    auto xaxis = Vector3::Cross(cameraUpVector, zaxis);
    xaxis.Normalize();

    auto yaxis = Vector3::Cross(zaxis, xaxis);
    yaxis.Normalize();

    return Matrix4x4(
        xaxis.x, yaxis.x, zaxis.x, 0.0f,
        xaxis.y, yaxis.y, zaxis.y, 0.0f,
        xaxis.z, yaxis.z, zaxis.z, 0.0f,
        -Vector3::Dot(xaxis, cameraPosition),
        -Vector3::Dot(yaxis, cameraPosition),
        -Vector3::Dot(zaxis, cameraPosition),
        1.0f );
}

//-----------------------------------------------------------------------------
//      透視投影行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreatePerspective
(
    float width,
    float height,
    float nearClip,
    float farClip
)
{
    assert(!IsZero(width));
    assert(!IsZero(height));
    assert(!IsZero(nearClip - farClip));
    auto range = farClip / (nearClip - farClip);

    return Matrix4x4(
        2.0f * nearClip / width, 
        0.0f, 
        0.0f,
        0.0f,

        0.0f,
        2.0f * nearClip / height,
        0.0f,
        0.0f,

        0.0f,
        0.0f,
        range,
        -1.0f,

        0.0f,
        0.0f,
        range * nearClip,
        0.0f);
}

//-----------------------------------------------------------------------------
//      視野角に基づいて透視投影行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreatePerspectiveFieldOfView
(
    float fieldOfView,
    float aspectRatio,
    float nearClip,
    float farClip
)
{
    assert(!IsZero(aspectRatio));
    assert(!IsZero(nearClip - farClip));
    auto sinFov = sinf(0.5f * fieldOfView);
    auto cosFov = cosf(0.5f * fieldOfView);
    auto height = cosFov / sinFov;
    auto width  = height / aspectRatio;
    auto range  = farClip / (nearClip - farClip);

    return Matrix4x4(
        width,
        0.0f,
        0.0f,
        0.0f,

        0.0f,
        height,
        0.0f,
        0.0f,

        0.0f,
        0.0f,
        range,
        -1.0f,

        0.0f,
        0.0f,
        range * nearClip,
        0.0f );
}

//-----------------------------------------------------------------------------
//      視野角に基づいてReverse-Z透視投影行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreatePerspectiveFieldOfViewReverseZ
(
    float fieldOfView,
    float aspectRatio,
    float nearClip
)
{
    assert(!IsZero(aspectRatio));
    auto sinFov = sinf(0.5f * fieldOfView);
    auto cosFov = cosf(0.5f * fieldOfView);
    auto height = cosFov / sinFov;
    auto width  = height / aspectRatio;

    return Matrix4x4(
        width,
        0.0f,
        0.0f,
        0.0f,

        0.0f,
        height,
        0.0f,
        0.0f,

        0.0f,
        0.0f,
        0.0f,
        -1.0f,

        0.0f,
        0.0f,
        nearClip,
        0.0f );
}

//-----------------------------------------------------------------------------
//      カスタマイズした透視投影行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreatePerspectiveOffCenter
(
    float left,
    float right,
    float bottom,
    float top,
    float nearClip,
    float farClip
)
{
    auto width  = right - left;
    auto height = top - bottom;
    auto depth  = nearClip - farClip;
    assert(!IsZero(width));
    assert(!IsZero(height));
    assert(!IsZero(depth));

    return Matrix4x4(
        2.0f * nearClip / width,
        0.0f,
        0.0f,
        0.0f,

        0.0f,
        2.0f * nearClip / height,
        0.0f,
        0.0f,

        (left + right) / width,
        (top + bottom) / height,
        farClip / depth,
        -1.0f,

        0.0f,
        0.0f,
        nearClip * farClip/ depth,
        0.0f );
}

//-----------------------------------------------------------------------------
//      正射影行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateOrthographic
(
    float width,
    float height,
    float nearClip,
    float farClip
)
{
    assert(!IsZero(width));
    assert(!IsZero(height));
    assert(!IsZero(nearClip - farClip));
    auto range = 1.0f / (nearClip - farClip);

    return Matrix4x4(
        2.0f / width,
        0.0f,
        0.0f,
        0.0f,
    
        0.0f,
        2.0f / height,
        0.0f,
        0.0f,

        0.0f,
        0.0f,
        range,
        0.0f,

        0.0f,
        0.0f,
        range * nearClip,
        1.0f );
}

//-----------------------------------------------------------------------------
//      カスタマイズした正射影行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateOrthographicOffCenter
(
    float left,
    float right,
    float bottom,
    float top,
    float nearClip,
    float farClip
)
{
    auto width  = right - left;
    auto height = bottom - top;
    auto depth  = nearClip - farClip;
    assert(!IsZero(width));
    assert(!IsZero(height));
    assert(!IsZero(depth));

    return Matrix4x4(
        2.0f / width,
        0.0f,
        0.0f,
        0.0f,

        0.0f,
        2.0f / height,
        0.0f,
        0.0f,

        0.0f,
        0.0f,
        1.0f / depth,
        0.0f,

        (left + right) / width,
        (top + bottom) / height,
        nearClip / depth,
        1.0f
    );
}

//-----------------------------------------------------------------------------
//      カスタマイズした正射影行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateOrthographicOffCenterReverseZ
(
    float left,
    float right,
    float bottom,
    float top,
    float nearClip,
    float farClip
)
{
    auto width  = right - left;
    auto height = bottom - top;
    auto depth  = nearClip - farClip;
    assert(!IsZero(width));
    assert(!IsZero(height));
    assert(!IsZero(depth));

    return Matrix4x4(
        2.0f / width,
        0.0f,
        0.0f,
        0.0f,

        0.0f,
        2.0f / height,
        0.0f,
        0.0f,

        0.0f,
        0.0f,
        -1.0f / depth,
        0.0f,

        (left + right) / width,
        (top + bottom) / height,
        -nearClip / depth + 1.0f,
        1.0f );
}

//-----------------------------------------------------------------------------
//      2つの行列を線形補間します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::Lerp(const Matrix4x4& a, const Matrix4x4& b, float amount)
{
    return Matrix4x4(
        a._11 + amount * (b._11 - a._11),
        a._12 + amount * (b._12 - a._12),
        a._13 + amount * (b._13 - a._13),
        a._14 + amount * (b._14 - a._14),

        a._21 + amount * (b._21 - a._21),
        a._22 + amount * (b._22 - a._22),
        a._23 + amount * (b._23 - a._23),
        a._24 + amount * (b._24 - a._24),

        a._31 + amount * (b._31 - a._31),
        a._32 + amount * (b._32 - a._32),
        a._33 + amount * (b._33 - a._33),
        a._34 + amount * (b._34 - a._34),

        a._41 + amount * (b._41 - a._41),
        a._42 + amount * (b._42 - a._42),
        a._43 + amount * (b._43 - a._43),
        a._44 + amount * (b._44 - a._44) );
}

//-----------------------------------------------------------------------------
//      ビルボード行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateBillboard(const Matrix4x4& value)
{
    return Matrix4x4(
        value._11, value._21, value._31, 0.0f,
        value._12, value._22, value._32, 0.0f,
        value._13, value._23, value._33, 0.0f,
        value._14, value._24, value._34, 1.0f );
}

//-----------------------------------------------------------------------------
//      Y軸ビルボード行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateBillboardAxisY(const Matrix4x4& value)
{
    return Matrix4x4(
        value._11,  0.0f,   value._31,  0.0f,
             0.0f,  1.0f,        0.0f,  0.0f,
        value._13,  0.0f,   value._33,  0.0f,
        value._14,  0.0f,   value._34,  1.0f );
}

//-----------------------------------------------------------------------------
//      平行移動行列を左から掛けます.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::AppendTranslation(const Vector3& vec, Matrix4x4& mat)
{
    auto m41 = (vec.x * mat._11) + (vec.y * mat._21) + (vec.z * mat._31) + mat._41;
    auto m42 = (vec.x * mat._12) + (vec.y * mat._22) + (vec.z * mat._32) + mat._42;
    auto m43 = (vec.x * mat._13) + (vec.y * mat._23) + (vec.z * mat._33) + mat._43;
    auto m44 = (vec.x * mat._14) + (vec.y * mat._24) + (vec.z * mat._34) + mat._44;
    mat._41 = m41;
    mat._42 = m42;
    mat._43 = m43;
    mat._44 = m44;
    return mat;
}

//-----------------------------------------------------------------------------
//      平行移動行列を右から掛けます.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::AppendTranslation(Matrix4x4& mat, const Vector3& vec)
{
    mat._41 += vec.x;
    mat._42 += vec.y;
    mat._43 += vec.z;
    return mat;
}

//-----------------------------------------------------------------------------
//      スケール行列を左から掛けます.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::AppendScale(const Vector3& vec, Matrix4x4& mat)
{
    mat._11 *= vec.x;
    mat._12 *= vec.x;
    mat._13 *= vec.x;
    mat._14 *= vec.x;

    mat._21 *= vec.y;
    mat._22 *= vec.y;
    mat._23 *= vec.y;
    mat._24 *= vec.y;

    mat._31 *= vec.z;
    mat._32 *= vec.z;
    mat._33 *= vec.z;
    mat._34 *= vec.z;

    return mat;
}

//-----------------------------------------------------------------------------
//      スケール行列を右から掛けます.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::AppendScale(Matrix4x4& mat, const Vector3& vec)
{
    mat._11 *= vec.x;
    mat._12 *= vec.y;
    mat._13 *= vec.z;

    mat._21 *= vec.x;
    mat._22 *= vec.y;
    mat._23 *= vec.z;

    mat._31 *= vec.x;
    mat._32 *= vec.y;
    mat._33 *= vec.z;

    mat._41 *= vec.x;
    mat._42 *= vec.y;
    mat._43 *= vec.z;

    return mat;
}

//-----------------------------------------------------------------------------
//      明度を調整するカラー行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateBrightnessMatrix(float brightness)
{ return Matrix4x4::CreateScale(brightness); }

//-----------------------------------------------------------------------------
//      彩度を調整するカラー行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateSaturationMatrix(float r, float g, float b)
{
    // https://docs.microsoft.com/ja-jp/windows/win32/direct2d/saturation
    return Matrix4x4(
        0.213f + 0.787f * r,
        0.213f - 0.213f * r,
        0.213f - 0.213f * r,
        0.0f,

        0.715f - 0.715f * g,
        0.715f + 0.285f * g,
        0.715f - 0.715f * g,
        0.0f,

        0.072f - 0.072f * b,
        0.072f - 0.072f * b,
        0.072f + 0.928f * b,
        0.0f,

        0.0f, 0.0f, 0.0f, 1.0f);
}

//-----------------------------------------------------------------------------
//      彩度を調整するカラー行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateSaturationMatrix(float saturation)
{ return CreateSaturationMatrix(saturation, saturation, saturation); }

//-----------------------------------------------------------------------------
//      コントラストを調整するカラー行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateContrastMatrix(float contrast)
{
    return Matrix4x4(
        1.0f + contrast, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f + contrast, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f + contrast, 0.0f,
        -0.5f * contrast, -0.5f * contrast, -0.5f * contrast, 1.0f);
}

//-----------------------------------------------------------------------------
//      色相を調整するカラー行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateHueMatrix(float hue)
{
    // https://docs.microsoft.com/ja-jp/windows/win32/direct2d/hue-rotate
    auto rad = ToRadian(hue);
    auto u   = cosf(rad);
    auto w   = sinf(rad);

    return Matrix4x4(
        0.213f + 0.787f * u - 0.213f * w,
        0.213f - 0.213f * u + 0.143f * w,
        0.213f - 0.213f * u - 0.787f * w,
        0.0f,

        0.715f - 0.715f * u - 0.715f * w,
        0.715f + 0.285f * u + 0.140f * w,
        0.715f - 0.715f * u - 0.283f * w,
        0.0f,

        0.072f - 0.072f * u + 0.928f * w,
        0.072f - 0.072f * u - 0.283f * w,
        0.072f + 0.928f * u + 0.072f * w,
        0.0f,

        0.0f,
        0.0f,
        0.0f,
        1.0f);
}

//-----------------------------------------------------------------------------
//      セピアカラーを調整するカラー行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateSepiaMatrix(float tone)
{
    const Vector3 kGrayScale(0.299f, 0.587f, 0.114f);   // BT.601ベース.
    const Vector3 kAttenuation(1.0f, 0.92f, 0.72f);     // 減衰率.

    return Matrix4x4(
        tone * kGrayScale.x * kAttenuation.x + (1.0f - tone),
        tone * kGrayScale.x * kAttenuation.y,
        tone * kGrayScale.x * kAttenuation.z,
        0.0f,

        tone * kGrayScale.y * kAttenuation.x,
        tone * kGrayScale.y * kAttenuation.y + (1.0f - tone),
        tone * kGrayScale.y * kAttenuation.z,
        0.0f,

        tone * kGrayScale.z * kAttenuation.x,
        tone * kGrayScale.z * kAttenuation.y,
        tone * kGrayScale.z * kAttenuation.z + (1.0f - tone),
        0.0f,

        0.0f, 0.0f, 0.0f, 1.0f);
}

//-----------------------------------------------------------------------------
//      グレースケールカラーを調整するカラー行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateGrayScaleMatrix(float tone)
{
    const Vector3 kGrayScale(0.2126f, 0.7152f, 0.0722f); // BT.709ベース.
    return Matrix4x4(
        tone * kGrayScale.x + (1.0f - tone),
        tone * kGrayScale.x,
        tone * kGrayScale.x,
        0.0f,

        tone * kGrayScale.y,
        tone * kGrayScale.y + (1.0f - tone),
        tone * kGrayScale.y,
        0.0f,

        tone * kGrayScale.z,
        tone * kGrayScale.z,
        tone * kGrayScale.z + (1.0f - tone),
        0.0f,

        0.0f, 0.0f, 0.0f, 1.0f);
}

//-----------------------------------------------------------------------------
//      白黒化するカラー行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateBlackAndWhiteMatrix()
{
    return Matrix4x4(
         1.5f,  1.5f,  1.5f, 0.0f,
         1.5f,  1.5f,  1.5f, 0.0f,
         1.5f,  1.5f,  1.5f, 0.0f,
        -1.0f, -1.0f, -1.0f, 1.0f);
}

//-----------------------------------------------------------------------------
//      ネガポジ反転のカラー行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateReverseColorMatrix()
{
    return Matrix4x4(
        -1.0f,  0.0f,  0.0f, 0.0f,
         0.0f, -1.0f,  0.0f, 0.0f,
         0.0f,  0.0f, -1.0f, 0.0f,
         1.0f,  1.0f,  1.0f, 1.0f);
}

//-----------------------------------------------------------------------------
//      BT.709を元にホワイトバランス調整行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateWhiteBalanceMatrix(float value, float base)
{
    auto cctBase = CCT_To_BT709(base);
    auto cctWB   = CCT_To_BT709(value);
    cctBase.x /= cctWB.x;
    cctBase.y /= cctWB.y;
    cctBase.z /= cctWB.z;
    return Matrix4x4::CreateScale(cctBase);
}

//-----------------------------------------------------------------------------
//      ITU-R BT.601 への変換行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateXYZToBT601()
{
    return Matrix4x4(
         3.506002f, -1.739790f, -0.544058f, 0.0f,
        -1.069048f,  1.977779f,  0.035171f, 0.0f,
         0.056307f, -0.196976f,  1.049953f, 0.0f,
         0.0f,       0.0f,       0.0f,      1.0f);
}

//-----------------------------------------------------------------------------
//      ITU-R BT.709 への変換行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateXYZToBT709()
{
    return Matrix4x4(
        3.240970f, -1.537383f, -0.498611f, 0.0f,
       -0.969244f,  1.875968f,  0.041555f, 0.0f,
        0.055630f, -0.203977f,  1.056972f, 0.0f,
        0.0f,       0.0f,       0.0f,      1.0f);
}

//-----------------------------------------------------------------------------
//      ITU-R BT.2020 への変換行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateXYZToBT2020()
{
    return Matrix4x4(
        1.716651f, -0.355671f, -0.253366f, 0.0f,
       -0.666684f,  1.616481f,  0.015769f, 0.0f,
        0.017640f, -0.042771f,  0.942103f, 0.0f,
        0.0f,       0.0f,       0.0f,      1.0f);
}

//-----------------------------------------------------------------------------
//      BT.601 から CIE XYZ 表色系の変換行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateBT601ToXYZ()
{
    return Matrix4x4(
        0.393521f, 0.365258f, 0.191677f, 0.0f,
        0.212376f, 0.701060f, 0.086564f, 0.0f,
        0.018739f, 0.111934f, 0.958385f, 0.0f,
        0.0f,      0.0f,      0.0f,      1.0f);
}

//-----------------------------------------------------------------------------
//      BT.709 から CIE XYZ 表色系の変換行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateBT709ToXYZ()
{
    return Matrix4x4(
        0.412391f, 0.357584f, 0.180481f, 0.0f,
        0.212639f, 0.715169f, 0.072192f, 0.0f,
        0.019331f, 0.119195f, 0.950532f, 0.0f,
        0.0f,      0.0f,      0.0f,      1.0f);
}

//-----------------------------------------------------------------------------
//      BT.2020 から CIE XYZ 表色系の変換行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::CreateBT2020ToXYZ()
{
    return Matrix4x4(
        0.636958f, 0.144617f, 0.168881f, 0.0f,
        0.262700f, 0.677998f, 0.059302f, 0.0f,
        0.000000f, 0.028073f, 1.060985f, 0.0f,
        0.0f,      0.0f,      0.0f,      1.0f);
}

//-----------------------------------------------------------------------------
//      4x3 行列から 4x4 行列に変換します.
//-----------------------------------------------------------------------------
inline Matrix4x4 Matrix4x4::FromMatrix4x3(const Matrix4x3& value)
{
    return Matrix4x4(
        value._11, value._12, value._13, 0.0f,
        value._21, value._22, value._23, 0.0f,
        value._31, value._32, value._33, 0.0f,
        value._41, value._42, value._43, 1.0f );
}


///////////////////////////////////////////////////////////////////////////////
// Quaternion
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      コンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Quaternion::Quaternion()
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Quaternion::Quaternion(const float* pf)
{
    assert(pf != nullptr);
    x = pf[0];
    y = pf[1];
    z = pf[2];
    w = pf[3];
}

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Quaternion::Quaternion(float nx, float ny, float nz, float nw)
: x(nx)
, y(ny)
, z(nz)
, w(nw)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      float* 型へのキャストです.
//-----------------------------------------------------------------------------
inline Quaternion::operator float* ()
{ return &x; }

//-----------------------------------------------------------------------------
//      const float* 型へのキャストです.
//-----------------------------------------------------------------------------
inline Quaternion::operator const float* () const
{ return &x; }

//-----------------------------------------------------------------------------
//      加算代入演算子です.
//-----------------------------------------------------------------------------
inline Quaternion& Quaternion::operator += (const Quaternion& q)
{
    x += q.x;
    y += q.y;
    z += q.z;
    w += q.w;
    return (*this);
}

//-----------------------------------------------------------------------------
//      減算代入演算子です.
//-----------------------------------------------------------------------------
inline Quaternion& Quaternion::operator -= (const Quaternion& q)
{
    x -= q.x;
    y -= q.y;
    z -= q.z;
    w -= q.w;
    return (*this);
}

//-----------------------------------------------------------------------------
//      乗算代入演算子です.
//-----------------------------------------------------------------------------
inline Quaternion& Quaternion::operator *= (const Quaternion& q)
{
    auto X = (q.x * w) + (x * q.w) + (q.y * z) - (q.z * y);
    auto Y = (q.y * w) + (y * q.w) + (q.z * x) - (q.x * z);
    auto Z = (q.z * w) + (z * q.w) + (q.x * y) - (q.y * x);
    auto W = (q.w * w) - (q.x * x) - (q.y * y) - (q.z * z);
    x = X;
    y = Y;
    z = Z;
    w = W;
    return (*this);
}

//-----------------------------------------------------------------------------
//      乗算代入演算子です.
//-----------------------------------------------------------------------------
inline Quaternion& Quaternion::operator *= (float f)
{
    x *= f;
    y *= f;
    z *= f;
    w *= f;
    return (*this);
}

//-----------------------------------------------------------------------------
//      除算代入演算子です.
//-----------------------------------------------------------------------------
inline Quaternion& Quaternion::operator /= (float f)
{
    assert(!IsZero(f));
    x /= f;
    y /= f;
    z /= f;
    w /= f;
    return (*this);
}

//-----------------------------------------------------------------------------
//      正符号演算子です.
//-----------------------------------------------------------------------------
inline Quaternion Quaternion::operator + () const
{ return (*this); }

//-----------------------------------------------------------------------------
//      負符号演算子です.
//-----------------------------------------------------------------------------
inline Quaternion Quaternion::operator - () const
{ return Quaternion(-x, -y, -z, -w); }

//-----------------------------------------------------------------------------
//      加算演算子です.
//-----------------------------------------------------------------------------
inline Quaternion Quaternion::operator + (const Quaternion& q) const
{ return Quaternion(x + q.x, y + q.y, z + q.z, w + q.z); }

//-----------------------------------------------------------------------------
//      減算演算子です.
//-----------------------------------------------------------------------------
inline Quaternion Quaternion::operator - (const Quaternion& q) const
{ return Quaternion(x - q.x, y - q.y, z - q.z, w - q.z); }

//-----------------------------------------------------------------------------
//      乗算演算子です.
//-----------------------------------------------------------------------------
inline Quaternion Quaternion::operator * (const Quaternion& q) const
{ 
    return Quaternion(
        (q.x * w) + (x * q.w) + (q.y * z) - (q.z * y),
        (q.y * w) + (y * q.w) + (q.z * x) - (q.x * z),
        (q.z * w) + (z * q.w) + (q.x * y) - (q.y * x),
        (q.w * w) - (q.x * x) - (q.y * y) - (q.z * z)
   );
}

//-----------------------------------------------------------------------------
//      乗算演算子です.
//-----------------------------------------------------------------------------
inline Quaternion Quaternion::operator * (float f) const
{ return Quaternion(x * f, y * f, z * f, w * f); }

//-----------------------------------------------------------------------------
//      除算演算子です.
//-----------------------------------------------------------------------------
inline Quaternion Quaternion::operator / (float f) const
{
    assert(!IsZero(f));
    return Quaternion(x / f, y / f, z / f, w / f ); 
}

//-----------------------------------------------------------------------------
//      乗算演算子です.
//-----------------------------------------------------------------------------
inline Quaternion operator * (float f, const Quaternion& q)
{ return Quaternion(f * q.x, f * q.y, f * q.z, f * q.w); }

//-----------------------------------------------------------------------------
//      等価比較演算子です.
//-----------------------------------------------------------------------------
inline bool Quaternion::operator == (const Quaternion& q) const
{
    return IsEqual(x, q.x)
        && IsEqual(y, q.y)
        && IsEqual(z, q.z)
        && IsEqual(w, q.w);
}

//-----------------------------------------------------------------------------
//      非等価比較演算子です.
//-----------------------------------------------------------------------------
inline bool Quaternion::operator != (const Quaternion& q) const
{
    return !IsEqual(x, q.x)
        || !IsEqual(y, q.y)
        || !IsEqual(z, q.z)
        || !IsEqual(w, q.w);
}

//-----------------------------------------------------------------------------
//      四元数の大きさを求めます.
//-----------------------------------------------------------------------------
inline float Quaternion::Length() const
{ return Hypot(x, y, z, w); }

//-----------------------------------------------------------------------------
//      四元数の大きさの2乗値を求めます.
//-----------------------------------------------------------------------------
inline float Quaternion::LengthSq() const
{ return (x * x) + (y * y) + (z * z) + (w * w); }

//-----------------------------------------------------------------------------
//      正規化します.
//-----------------------------------------------------------------------------
inline Quaternion& Quaternion::Normalize()
{
    auto mag = Length();
    assert(mag > 0.0f);
    x /= mag;
    y /= mag;
    z /= mag;
    w /= mag;
    return (*this);
}

//-----------------------------------------------------------------------------
//      零除算を考慮して正規化します.
//-----------------------------------------------------------------------------
inline Quaternion& Quaternion::SafeNormalize(const Quaternion& set)
{
    auto mag = Length();
    if (mag > 0.0f)
    {
        x /= mag;
        y /= mag;
        z /= mag;
        w /= mag;
    }
    else
    {
        x = set.x;
        y = set.y;
        z = set.z;
        w = set.w;
    }
    return (*this);
}

//-----------------------------------------------------------------------------
//      単位四元数化します.
//-----------------------------------------------------------------------------
inline Quaternion& Quaternion::Identity()
{
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
    w = 1.0f;
    return (*this);
}

///////////////////////////////////////////////////////////////////////////////
// Quaternion Methods
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      単位四元数を生成します.
//-----------------------------------------------------------------------------
inline Quaternion Quaternion::CreateIdentity()
{ return Quaternion(0.0f, 0.0f, 0.0f, 1.0f); }

//-----------------------------------------------------------------------------
//      単位四元数かどうかチェックします.
//-----------------------------------------------------------------------------
inline bool Quaternion::IsIdentity(const Quaternion& value)
{
    return IsEqual(value.x, 0.0f)
        && IsEqual(value.y, 0.0f)
        && IsEqual(value.z, 0.0f)
        && IsEqual(value.w, 1.0f);
}

//-----------------------------------------------------------------------------
//      正規化されているかどうかチェックします.
//-----------------------------------------------------------------------------
inline bool Quaternion::IsNormalized(const Quaternion& value)
{ return IsZero(1.0f - value.Length()); }

//-----------------------------------------------------------------------------
//      回転値が同じかどうかチェックします.
//-----------------------------------------------------------------------------
inline bool Quaternion::IsSameRotation(const Quaternion& lhs, const Quaternion& rhs)
{
    auto l = Quaternion::Normalize(lhs);
    auto r = Quaternion::Normalize(rhs);
    auto d = Quaternion::Dot(l, r);
    return fabs(d) > 1.0f - FLT_EPSILON;
}

//-----------------------------------------------------------------------------
//      乗算を行います.
//-----------------------------------------------------------------------------
inline Quaternion Quaternion::Multiply(const Quaternion& lhs, const Quaternion& rhs)
{
    return Quaternion(
        (rhs.x * lhs.w) + (lhs.x * rhs.w) + (rhs.y * lhs.z) - (rhs.z * lhs.y),
        (rhs.y * lhs.w) + (lhs.y * rhs.w) + (rhs.z * lhs.x) - (rhs.x * lhs.z),
        (rhs.z * lhs.w) + (lhs.z * rhs.w) + (rhs.x * lhs.y) - (rhs.y * lhs.x),
        (rhs.w * lhs.w) - (rhs.x * lhs.x) - (rhs.y * lhs.y) - (rhs.z * lhs.z) );
}

//-----------------------------------------------------------------------------
//      内積を求めます.
//-----------------------------------------------------------------------------
inline float Quaternion::Dot(const Quaternion& lhs, const Quaternion& rhs)
{ return (lhs.x * rhs.x) + (lhs.y * rhs.y) + (lhs.z * rhs.z) + (lhs.w * rhs.w); }

//-----------------------------------------------------------------------------
//      共役な四元数を求めます.
//-----------------------------------------------------------------------------
inline Quaternion Quaternion::Conjugate(const Quaternion& value)
{ return Quaternion(-value.x, -value.y, -value.z, value.w); }

//-----------------------------------------------------------------------------
//      正規化を行います.
//-----------------------------------------------------------------------------
inline Quaternion Quaternion::Normalize(const Quaternion& value)
{
    auto mag = value.Length();
    assert(mag > 0.0f);
    return Quaternion(
        value.x / mag,
        value.y / mag,
        value.z / mag,
        value.w / mag
    );
}

//-----------------------------------------------------------------------------
//      零除算を考慮して正規化します.
//-----------------------------------------------------------------------------
inline Quaternion Quaternion::SafeNormalize(const Quaternion& value, const Quaternion& set)
{
    auto mag = value.Length();
    if (mag > 0.0f)
    {
        return Quaternion(
            value.x / mag,
            value.y / mag,
            value.z / mag,
            value.w / mag );
    }

    return set;
}

//-----------------------------------------------------------------------------
//      ヨー・ピッチ・ロール角から四元数を生成します.
//-----------------------------------------------------------------------------
inline Quaternion Quaternion::CreateFromYawPitchRoll(float yaw, float pitch, float roll)
{
    auto r = roll  * 0.5f;
    auto p = pitch * 0.5f;
    auto y = yaw   * 0.5f;
    auto sr = sinf(r);
    auto cr = cosf(r);
    auto sp = sinf(p);
    auto cp = cosf(p);
    auto sy = sinf(y);
    auto cy = cosf(y);

    return Quaternion(
        cy * sp * cr + sy * cp * sr,
        sy * cp * cr - cy * sp * sr,
        cy * cp * sr - sy * sp * cr,
        cy * cp * cr + sy * sp * sr);
}

//-----------------------------------------------------------------------------
//      指定された軸と角度から四元数を生成します.
//-----------------------------------------------------------------------------
inline Quaternion Quaternion::CreateFromAxisAngle(const Vector3& axis, float radian)
{
    auto halfRad = radian * 0.5f;
    auto sinX = sinf(halfRad);
    return Quaternion(
        axis.x * sinX,
        axis.y * sinX,
        axis.z * sinX,
        cosf(halfRad) );
}

//-----------------------------------------------------------------------------
//      回転行列から四元数を生成します.
//-----------------------------------------------------------------------------
inline Quaternion Quaternion::CreateFromRotationMatrix(const Matrix4x4& value)
{
    auto tr = value._11 + value._22 + value._33;
    if (tr > 0.0f)
    {
        auto s = sqrtf(tr + 1.0f);
        auto w = s * 0.5f;
        s = 0.5f / s;
        return Quaternion(
            (value._23 - value._32) * s,
            (value._31 - value._13) * s,
            (value._12 - value._21) * s,
            w );
    }
    if ((value._11 >= value._22) && (value._11 >= value._33))
    {
        auto s = sqrtf(1.0f + value._11 - value._22 - value._33);
        auto x = s * 0.5f;
        s = 0.5f / s;
        return Quaternion(
            x,
            (value._12 + value._21) * s,
            (value._13 + value._31) * s,
            (value._23 - value._32) * s );
    }
    if (value._22 > value._33)
    {
        auto s = sqrtf(1.0f + value._22 - value._11 - value._33);
        auto y = s * 0.5f;
        s = 0.5f / s;
        return Quaternion(
            (value._21 + value._12) * s,
            y,
            (value._32 + value._23) * s,
            (value._31 - value._13) * s );
    }
    {
        auto s = sqrtf(1.0f + value._33 - value._11 - value._22);
        auto z = s * 0.5f;
        s = 0.5f / s;
        return Quaternion(
            (value._31 + value._13) * s,
            (value._32 + value._23) * s,
            z,
            (value._12 - value._21) * s );
    }
}

//-----------------------------------------------------------------------------
//      回転角を取得します.
//-----------------------------------------------------------------------------
inline Vector3 Quaternion::ToAxisAngle(const Quaternion& value)
{
    auto x2 = value.x * value.x;
    auto y2 = value.y * value.y;
    auto z2 = value.z * value.z;
    auto w2 = value.w * value.w;
    auto mag = x2 + y2 + z2 + w2;
    auto test = value.x * value.y + value.z * value.w;
    auto rad = F_PIDIV2;

    if (test > rad * mag)
    {
        return Vector3(
            0.0f,
            2.0f * std::atan2(value.x, value.w),
            F_PIDIV2);
    }
    if (test < -rad * mag)
    {
        return Vector3(
            0.0f,
            -2.0f * std::atan2(value.x, value.w),
            -F_PIDIV2);
    }

    return Vector3(
        std::atan2(2.0f * value.x * value.w - 2.0f * value.y * value.z, -x2 + y2 - z2 + w2),
        std::atan2(2.0f * value.y * value.w - 2.0f * value.x * value.z,  x2 - y2 - z2 + w2),
        std::asin (2.0f * test / mag) );
}

//-----------------------------------------------------------------------------
//      球面線形補間を行います.
//-----------------------------------------------------------------------------
inline Quaternion Quaternion::Slerp
(
    const Quaternion&   a,
    const Quaternion&   b,
    const float         amount
)
{
    if (amount <= 0.0f )
    { return a; }

    if (amount >= 1.0f )
    { return b; }

    if (a == b )
    { return b; }

    Quaternion temp;
    auto cosom = Quaternion::Dot(a, b);
    if (cosom < 0.0f)
    { 
        temp = -b;
        cosom = -cosom;
    }
    else
    { temp = b; }

    auto scale0 = 0.0f;
    auto scale1 = 0.0f;
    if (1.0f - cosom > 1e-6f)
    {
        scale0 = 1.0f - cosom * cosom;
        auto sinom = 1.0f / sqrtf(scale0 );
        auto omega = atan2f(scale0 * sinom, cosom );
        scale0 = sinf((1.0f - amount ) * omega ) * sinom;
        scale1 = sinf(amount * omega ) * sinom;
    }
    else
    {
        scale0 = 1.0f - amount;
        scale1 = amount;
    }

    return Quaternion(
        scale0 * a.x + scale1 * temp.x,
        scale0 * a.y + scale1 * temp.y,
        scale0 * a.z + scale1 * temp.z,
        scale0 * a.w + scale1 * temp.w );
}

//-----------------------------------------------------------------------------
//      球面四角形補間を行います.
//-----------------------------------------------------------------------------
inline Quaternion Quaternion::Squad
(
    const Quaternion&   q,
    const Quaternion&   a,
    const Quaternion&   b,
    const Quaternion&   c,
    float               amount
)
{
    auto d = Quaternion::Slerp(q, c, amount);
    auto e = Quaternion::Slerp(a, b, amount);
    return Quaternion::Slerp(d, e, 2.0f * amount * (1.0f - amount));
}


///////////////////////////////////////////////////////////////////////////////
// Matrix4x3 structure
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      コンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Matrix4x3::Matrix4x3()
: _11(1.0f), _21(0.0f), _31(0.0f), _41(0.0f)
, _12(0.0f), _22(1.0f), _32(0.0f), _42(0.0f)
, _13(0.0f), _23(0.0f), _33(1.0f), _43(0.0f)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Matrix4x3::Matrix4x3
(
    float m11, float m12, float m13,
    float m21, float m22, float m23,
    float m31, float m32, float m33,
    float m41, float m42, float m43
)
: _11(m11), _21(m21), _31(m31), _41(m41)
, _12(m12), _22(m22), _32(m32), _42(m42)
, _13(m13), _23(m23), _33(m33), _43(m43)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      float* 型へのキャストです.
//-----------------------------------------------------------------------------
inline Matrix4x3::operator float* ()
{ return &_11; }

//-----------------------------------------------------------------------------
//      const float* 型へのキャストです.
//-----------------------------------------------------------------------------
inline Matrix4x3::operator const float* () const
{ return &_11; }

//-----------------------------------------------------------------------------
//      代入演算子です.
//-----------------------------------------------------------------------------
inline Matrix4x3& Matrix4x3::operator = (const Matrix4x3& value)
{
    _11 = value._11;
    _12 = value._12;
    _13 = value._13;

    _21 = value._21;
    _22 = value._22;
    _23 = value._23;

    _31 = value._31;
    _32 = value._32;
    _33 = value._33;

    _41 = value._41;
    _42 = value._42;
    _43 = value._43;

    return *this;
}

//-----------------------------------------------------------------------------
//      乗算代入演算子です.
//-----------------------------------------------------------------------------
inline Matrix4x3& Matrix4x3::operator *= (const Matrix4x3& value)
{
    *this = Multiply(*this, value);
    return *this;
}

//-----------------------------------------------------------------------------
//      乗算演算子です.
//-----------------------------------------------------------------------------
inline Matrix4x3 Matrix4x3::operator * (const Matrix4x3& value) const
{ return Multiply(*this, value); }

//-----------------------------------------------------------------------------
//      正符号演算子です.
//-----------------------------------------------------------------------------
inline Matrix4x3 Matrix4x3::operator + () const
{ return *this; }

//-----------------------------------------------------------------------------
//      負符号演算子です.
//-----------------------------------------------------------------------------
inline Matrix4x3 Matrix4x3::operator - () const
{
    return Matrix4x3(
        -_11, -_12, -_13,
        -_21, -_22, -_23,
        -_31, -_32, -_33,
        -_41, -_42, -_43);
}

//-----------------------------------------------------------------------------
//      等価比較演算子です.
//-----------------------------------------------------------------------------
inline bool Matrix4x3::operator == (const Matrix4x3& value) const
{
    return IsEqual(_11, value._11) && IsEqual(_21, value._21) && IsEqual(_31, value._31) && IsEqual(_41, value._41)
        && IsEqual(_12, value._12) && IsEqual(_22, value._22) && IsEqual(_32, value._32) && IsEqual(_42, value._42)
        && IsEqual(_13, value._13) && IsEqual(_23, value._23) && IsEqual(_33, value._33) && IsEqual(_43, value._43);
}

//-----------------------------------------------------------------------------
//      非等価比較演算子です.
//-----------------------------------------------------------------------------
inline bool Matrix4x3::operator != (const Matrix4x3& value) const
{
    return !IsEqual(_11, value._11) || !IsEqual(_21, value._21) || !IsEqual(_31, value._31) || !IsEqual(_41, value._41)
        || !IsEqual(_12, value._12) || !IsEqual(_22, value._22) || !IsEqual(_32, value._32) || !IsEqual(_42, value._42)
        || !IsEqual(_13, value._13) || !IsEqual(_23, value._23) || !IsEqual(_33, value._33) || !IsEqual(_43, value._43);
}

//-----------------------------------------------------------------------------
//      基底Xベクトルを取得します.
//-----------------------------------------------------------------------------
inline Vector3 Matrix4x3::GetBasisX() const
{ return Vector3(_11, _21, _31); }

//-----------------------------------------------------------------------------
//      基底Yベクトルを取得します.
//-----------------------------------------------------------------------------
inline Vector3 Matrix4x3::GetBasisY() const
{ return Vector3(_12, _22, _32); }

//-----------------------------------------------------------------------------
//      基底Zベクトルを取得します.
//-----------------------------------------------------------------------------
inline Vector3 Matrix4x3::GetBasisZ() const
{ return Vector3(_13, _23, _33); }

//-----------------------------------------------------------------------------
//      スケール成分を求めます.
//-----------------------------------------------------------------------------
inline Vector3 Matrix4x3::CalcScale() const
{
    auto x = GetBasisX().Length();
    auto y = GetBasisY().Length();
    auto z = GetBasisZ().Length();
    return Vector3(x, y, z);
}

//-----------------------------------------------------------------------------
//      平行移動成分を取得します.
//-----------------------------------------------------------------------------
inline Vector3 Matrix4x3::GetPosition() const
{ return Vector3(_41, _42, _43); }

//-----------------------------------------------------------------------------
//      Matrix から Transform3x4 へ変換します.
//-----------------------------------------------------------------------------
inline Matrix4x3 Matrix4x3::FromMatrix4x4(const Matrix4x4& value)
{
    return Matrix4x3(
        value.m[0][0], value.m[0][1], value.m[0][2],
        value.m[1][0], value.m[1][1], value.m[1][2],
        value.m[2][0], value.m[2][1], value.m[2][2],
        value.m[3][0], value.m[3][1], value.m[3][2]);
}

//-----------------------------------------------------------------------------
//      単位行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x3 Matrix4x3::CreateIdentity()
{
    return Matrix4x3(
        1.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 1.0f,
        0.0f, 0.0f, 0.0f);
}

//-----------------------------------------------------------------------------
//      行列同士を乗算します.
//-----------------------------------------------------------------------------
inline Matrix4x3 Matrix4x3::Multiply(const Matrix4x3& lhs, const Matrix4x3& rhs)
{
    return Matrix4x3(
        (lhs._11 * rhs._11) + (lhs._12 * rhs._21) + (lhs._13 * rhs._31),
        (lhs._11 * rhs._12) + (lhs._12 * rhs._22) + (lhs._13 * rhs._32),
        (lhs._11 * rhs._13) + (lhs._12 * rhs._23) + (lhs._13 * rhs._33),

        (lhs._21 * rhs._11) + (lhs._22 * rhs._21) + (lhs._23 * rhs._31),
        (lhs._21 * rhs._12) + (lhs._22 * rhs._22) + (lhs._23 * rhs._32),
        (lhs._21 * rhs._13) + (lhs._22 * rhs._23) + (lhs._23 * rhs._33),

        (lhs._31 * rhs._11) + (lhs._32 * rhs._21) + (lhs._33 * rhs._31),
        (lhs._31 * rhs._12) + (lhs._32 * rhs._22) + (lhs._33 * rhs._32),
        (lhs._31 * rhs._13) + (lhs._32 * rhs._23) + (lhs._33 * rhs._33),

        (lhs._41 * rhs._11) + (lhs._42 * rhs._21) + (lhs._43 * rhs._31) + rhs._41,
        (lhs._41 * rhs._12) + (lhs._42 * rhs._22) + (lhs._43 * rhs._32) + rhs._42,
        (lhs._41 * rhs._13) + (lhs._42 * rhs._23) + (lhs._43 * rhs._33) + rhs._43 );
}

//-----------------------------------------------------------------------------
//      逆行列を求めます.
//-----------------------------------------------------------------------------
inline Matrix4x3 Matrix4x3::Invert(const Matrix4x3& value)
{
    // 3x3 の逆行列を求めて，平行移動成分を打ち消すように計算する.
    auto det = value._11 * value._22 * value._33
             + value._12 * value._23 * value._31
             + value._13 * value._21 * value._32
             - value._13 * value._22 * value._31
             - value._11 * value._23 * value._32
             - value._12 * value._21 * value._33;

    // ゼロ除算できないので、チェック.
    assert(!IsZero(det));

    auto tx = value._41;
    auto ty = value._42;
    auto tz = value._43;

    auto invDet = 1.0f / det;

    return Matrix4x3(
        (value._22 * value._33 - value._32 * value._23) * invDet,
        (value._32 * value._13 - value._12 * value._33) * invDet,
        (value._12 * value._23 - value._22 * value._13) * invDet,

        (value._23 * value._31 - value._33 * value._21) * invDet,
        (value._33 * value._11 - value._13 * value._31) * invDet,
        (value._13 * value._21 - value._23 * value._11) * invDet,

        (value._21 * value._32 - value._31 * value._22) * invDet,
        (value._31 * value._12 - value._11 * value._32) * invDet,
        (value._11 * value._22 - value._21 * value._12) * invDet,

       -(value._11 * tx + value._12 * ty + value._13 * tz),
       -(value._21 * tx + value._22 * ty + value._23 * tz),
       -(value._31 * tx + value._32 * ty + value._33 * tz));
}

//-----------------------------------------------------------------------------
//      拡大縮小行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x3 Matrix4x3::CreateScale(float scale)
{ return CreateScale(scale, scale, scale); }

//-----------------------------------------------------------------------------
//      拡大縮小行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x3 Matrix4x3::CreateScale(float sx, float sy, float sz)
{
    return Matrix4x3(
        sx,     0.0f,   0.0f,
        0.0f,   sy,     0.0f,
        0.0f,   0.0f,   sz,
        0.0f,   0.0f,   0.0f);
}

//-----------------------------------------------------------------------------
//      拡大縮小行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x3 Matrix4x3::CreateScale(const Vector3& value)
{ return CreateScale(value.x, value.y, value.z); }

//-----------------------------------------------------------------------------
//      平行移動行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x3 Matrix4x3::CreateTranslation(float tx, float ty, float tz)
{
    return Matrix4x3(
        1.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 1.0f,
        tx,   ty,   tz);
}

//-----------------------------------------------------------------------------
//      平行移動行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x3 Matrix4x3::CreateTranslation(const Vector3& value)
{ return CreateTranslation(value.x, value.y, value.z); }

//-----------------------------------------------------------------------------
//      X軸周りの回転行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x3 Matrix4x3::CreateRotationX(float radian)
{
    auto cosRad = cosf(radian);
    auto sinRad = sinf(radian);

    return Matrix4x3(
        1.0f,   0.0f,   0.0f,
        0.0f,   cosRad, sinRad,
        0.0f,  -sinRad, cosRad,
        0.0f,   0.0f,   0.0f);
}

//-----------------------------------------------------------------------------
//      Y軸周りの回転行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x3 Matrix4x3::CreateRotationY(float radian)
{
    auto cosRad = cosf(radian);
    auto sinRad = sinf(radian);

    return Matrix4x3(
        cosRad, 0.0f,  -sinRad,
        0.0f,   1.0f,   0.0f,
        sinRad, 0.0f,   cosRad,
        0.0f,   0.0f,   0.0f);
}

//-----------------------------------------------------------------------------
//      Z軸周りの回転行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x3 Matrix4x3::CreateRotationZ(float radian)
{
    auto cosRad = cosf(radian);
    auto sinRad = sinf(radian);

    return Matrix4x3(
        cosRad, sinRad, 0.0f,
       -sinRad, cosRad, 0.0f,
        0.0f,   0.0f,   1.0f,
        0.0f,   0.0f,   0.0f);
}

//-----------------------------------------------------------------------------
//      四元数から回転行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x3 Matrix4x3::CreateFromQuaternion(const Quaternion& value)
{
    auto xx = value.x * value.x;
    auto yy = value.y * value.y;
    auto zz = value.z * value.z;

    auto xy = value.x * value.y;
    auto zw = value.z * value.w;
    auto xz = value.x * value.z;

    auto yw = value.y * value.w;
    auto yz = value.y * value.z;
    auto xw = value.x * value.w;

    return Matrix4x3(
        1.0f - 2.0f * (yy + zz),
        2.0f * (xy + zw),
        2.0f * (xz - yw),

        2.0f * (xy - zw),
        1.0f - 2.0f * (xx + zz),
        2.0f * (yz + xw),

        2.0f * (xz + yw),
        2.0f * (yz - xw),
        1.0f - 2.0f * (xx + yy),

        0.0f,
        0.0f,
        0.0f);
}

//-----------------------------------------------------------------------------
//      指定された軸と角度から回転行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x3 Matrix4x3::CreateFromAxisAngle(const Vector3& axis, float radian)
{
    auto sinRad = sinf(radian);
    auto cosRad = cosf(radian);
    auto a = 1.0f - cosRad;
    
    auto ab = axis.x * axis.y * a;
    auto bc = axis.y * axis.z * a;
    auto ca = axis.z * axis.x * a;
    auto tx = axis.x * axis.x;
    auto ty = axis.y * axis.y;
    auto tz = axis.z * axis.z;

    return Matrix4x3(
        tx + cosRad * (1.0f - tx),
        ab + axis.z * sinRad,
        ca - axis.y * sinRad,

        ab - axis.z * sinRad,
        ty + cosRad * (1.0f - ty),
        bc + axis.x * sinRad,

        ca + axis.y * sinRad,
        bc - axis.x * sinRad,
        tz + cosRad * (1.0f - tz),

        0.0f,
        0.0f,
        0.0f);
}

//-----------------------------------------------------------------------------
//      ヨー・ピッチ・ロール角から回転行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x3 Matrix4x3::CreateRotationFromYawPitchRoll(float yaw, float pitch, float roll)
{
    auto cp = cosf(pitch);
    auto sp = sinf(pitch);

    auto cy = cosf(yaw);
    auto sy = sinf(yaw);

    auto cr = cosf(roll);
    auto sr = sinf(roll);

    return Matrix4x3(
        cr * cy + sr * sp * sy,
        sr * cp,
        sr * sp * cy - cr * sy,

        cr * sp * sy - sr * cy,
        cr * cp,
        sr * sy + cr * sp * cy,

        cp * sy,
       -sp,
        cp * cy,

        0.0f,
        0.0f,
        0.0f);
}

//-----------------------------------------------------------------------------
//      ビュー行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x3 Matrix4x3::CreateLookAt(const Vector3& position, const Vector3& target, const Vector3& upward)
{
    auto zaxis = position - target;
    zaxis.Normalize();

    auto xaxis = Vector3::Cross(upward, zaxis);
    xaxis.Normalize();

    auto yaxis = Vector3::Cross(zaxis, xaxis);
    yaxis.Normalize();

    return Matrix4x3(
        xaxis.x, yaxis.x, zaxis.x,
        xaxis.y, yaxis.y, zaxis.y,
        xaxis.z, yaxis.z, zaxis.z,
        -Vector3::Dot(xaxis, position),
        -Vector3::Dot(yaxis, position),
        -Vector3::Dot(zaxis, position));
}

//-----------------------------------------------------------------------------
//      ビュー行列を生成します.
//-----------------------------------------------------------------------------
inline Matrix4x3 Matrix4x3::CreateLookTo(const Vector3& position, const Vector3& viewDir, const Vector3& upward)
{
    auto zaxis = -viewDir;
    zaxis.Normalize();

    auto xaxis = Vector3::Cross(upward, zaxis);
    xaxis.Normalize();

    auto yaxis = Vector3::Cross(zaxis, xaxis);
    yaxis.Normalize();

    return Matrix4x3(
        xaxis.x, yaxis.x, zaxis.x,
        xaxis.y, yaxis.y, zaxis.y,
        xaxis.z, yaxis.z, zaxis.z,
        -Vector3::Dot(xaxis, position),
        -Vector3::Dot(yaxis, position),
        -Vector3::Dot(zaxis, position));
}

//-----------------------------------------------------------------------------
//      平行移動成分を右から掛けます.
//-----------------------------------------------------------------------------
inline Matrix4x3 Matrix4x3::AppendTranslation(Matrix4x3& lhs, const Vector3& rhs)
{
    lhs._41 += rhs.x;
    lhs._42 += rhs.y;
    lhs._43 += rhs.z;
    return lhs;
}

//-----------------------------------------------------------------------------
//      スケール行列を右から掛けます.
//-----------------------------------------------------------------------------
inline Matrix4x3 Matrix4x3::AppendScale(Matrix4x3& mat, const Vector3& vec)
{
    mat._11 *= vec.x;
    mat._12 *= vec.y;
    mat._13 *= vec.z;

    mat._21 *= vec.x;
    mat._22 *= vec.y;
    mat._23 *= vec.z;

    mat._31 *= vec.x;
    mat._32 *= vec.y;
    mat._33 *= vec.z;

    mat._41 *= vec.x;
    mat._42 *= vec.y;
    mat._43 *= vec.z;

    return mat;
}


///////////////////////////////////////////////////////////////////////////////
// XorShift class
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      コンストラクタです.
//-----------------------------------------------------------------------------
inline XorShift::XorShift(uint32_t seed)
{ SetSeed(seed); }

//-----------------------------------------------------------------------------
//      コピーコンストラクタです.
//-----------------------------------------------------------------------------
inline XorShift::XorShift(const XorShift& value)
: m_X(value.m_X)
, m_Y(value.m_Y)
, m_Z(value.m_Z)
, m_W(value.m_W)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      ランダム種を設定します.
//-----------------------------------------------------------------------------
inline void XorShift::SetSeed(uint32_t seed)
{
    m_X = 123456789;
    m_Y = 362436069;
    m_Z = 521288629;
    m_W = ( seed <= 0 ) ? 88675123 : seed;
}

//-----------------------------------------------------------------------------
//      疑似乱数を取得します.
//-----------------------------------------------------------------------------
inline uint32_t XorShift::GetValue()
{
    auto t = m_X ^ (m_X << 11);
    m_X = m_Y;
    m_Y = m_Z;
    m_Z = m_W;
    m_W = (m_W ^ (m_W >> 19)) ^ (t ^ (t >> 8));
    return m_W;
}

//-----------------------------------------------------------------------------
//      代入演算子です.
//-----------------------------------------------------------------------------
inline XorShift& XorShift::operator=(const XorShift& value)
{
    m_X = value.m_X;
    m_Y = value.m_Y;
    m_Z = value.m_Z;
    m_W = value.m_W;
    return *this;
}

//-----------------------------------------------------------------------------
//      等価演算子です.
//-----------------------------------------------------------------------------
inline bool XorShift::operator == (const XorShift& value) const
{
    return (m_X == value.m_X)
        && (m_Y == value.m_Y)
        && (m_Z == value.m_Z)
        && (m_W == value.m_W);
}

//-----------------------------------------------------------------------------
//      非等価演算子です.
//-----------------------------------------------------------------------------
inline bool XorShift::operator != (const XorShift& value) const
{
    return (m_X != value.m_X)
        || (m_Y != value.m_Y)
        || (m_Z != value.m_Z)
        || (m_W != value.m_W);
}

//-----------------------------------------------------------------------------
//      ステートを設定します.
//-----------------------------------------------------------------------------
inline void XorShift::SetState(uint32_t x, uint32_t y, uint32_t z, uint32_t w)
{
    m_X = x;
    m_Y = y;
    m_Z = z;
    m_W = w;
}

//-----------------------------------------------------------------------------
//      ステートを取得します.
//-----------------------------------------------------------------------------
inline void XorShift::GetState(uint32_t& x, uint32_t& y, uint32_t& z, uint32_t& w) const
{
    x = m_X;
    y = m_Y;
    z = m_Z;
    w = m_W;
}


///////////////////////////////////////////////////////////////////////////////
// PCG class
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      コンストラクタです.
//-----------------------------------------------------------------------------
inline PCG::PCG(uint64_t seed)
{ SetSeed(seed); }

//-----------------------------------------------------------------------------
//      コピーコンストラクタです.
//-----------------------------------------------------------------------------
inline PCG::PCG(const PCG& value)
: m_State(value.m_State)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      ランダム種を設定します.
//-----------------------------------------------------------------------------
inline void PCG::SetSeed(uint64_t seed)
{
    m_State = seed + s_Increment;
    GetValue();
}

//-----------------------------------------------------------------------------
//      乱数をuint32_t型として取得します.
//-----------------------------------------------------------------------------
inline uint32_t PCG::GetValue()
{
    auto x = m_State;
    auto count = uint32_t(x >> 59);

    m_State = x * s_Multiplier + s_Increment;
    x ^= x >> 18;
    return Rotate(uint32_t(x >> 27), count);
}

//-----------------------------------------------------------------------------
//      代入演算子です.
//-----------------------------------------------------------------------------
inline PCG& PCG::operator = (const PCG& value)
{
    m_State = value.m_State;
    return (*this);
}

//-----------------------------------------------------------------------------
//      等価演算子です.
//-----------------------------------------------------------------------------
inline bool PCG::operator == (const PCG& value) const
{ return m_State == value.m_State; }

//-----------------------------------------------------------------------------
//      非等価演算子です.
//-----------------------------------------------------------------------------
inline bool PCG::operator != (const PCG& value) const
{ return m_State != value.m_State; }

//-----------------------------------------------------------------------------
//      ビット回転処理を行います.
//-----------------------------------------------------------------------------
inline uint32_t PCG::Rotate(uint32_t x, uint32_t r)
{ return x >> r | x << ((~r + 1u) & 31); }

//-----------------------------------------------------------------------------
//      ステートを設定します.
//-----------------------------------------------------------------------------
inline void PCG::SetState(uint64_t state)
{ m_State = state; }

//-----------------------------------------------------------------------------
//      ステートを取得します.
//-----------------------------------------------------------------------------
inline uint64_t PCG::GetState() const
{ return m_State; }


///////////////////////////////////////////////////////////////////////////////
// RandomHelper class
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      疑似乱数を指定範囲に変換します.
//-----------------------------------------------------------------------------
inline uint32_t RandomHelper::GetAsUint(uint32_t value, uint32_t mini, uint32_t maxi)
{
    uint32_t ret = value % (maxi - mini);
    ret += mini;
    return ret;
}

//-----------------------------------------------------------------------------
//      疑似乱数を int型に変換します.
//-----------------------------------------------------------------------------
inline int RandomHelper::GetAsInt(uint32_t value)
{
    int ret = value & 0x7fffffff;
    return ret;
}

//-----------------------------------------------------------------------------
//      疑似乱数を int型に変換し，指定範囲に変換します.
//-----------------------------------------------------------------------------
inline int RandomHelper::GetAsInt(uint32_t value, int mini, int maxi)
{
    int ret = GetAsInt(value);
    ret %= (maxi - mini);
    ret += mini;
    return ret;
}

//-----------------------------------------------------------------------------
//      疑似乱数を float型に変換します.
//-----------------------------------------------------------------------------
inline float RandomHelper::GetAsFloat(uint32_t value)
{
    // 2^(-32)をかけて[0, 1)のfloatに戻す.
    return float(value * 2.3283064365386962890625e-10);
}

//-----------------------------------------------------------------------------
//      疑似乱数を float型に変換し，指定範囲に変換します.
//-----------------------------------------------------------------------------
inline float RandomHelper::GetAsFloat(uint32_t value, float mini, float maxi)
{
    float ret = GetAsFloat(value);
    ret *= (maxi - mini);
    ret += mini;
    return ret;
}


///////////////////////////////////////////////////////////////////////////////
// Quad2 class
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      コントラクタです.
//-----------------------------------------------------------------------------
inline constexpr Quad2::Quad2(int px, int py, int width, int height)
: x(px)
, y(py)
, w(width)
, h(height)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      平行移動します.
//-----------------------------------------------------------------------------
inline Quad2& Quad2::Move(int tx, int ty)
{
    x += tx;
    y += ty;
    return (*this);
}

//-----------------------------------------------------------------------------
//      矩形と矩形の包含を調べます.
//-----------------------------------------------------------------------------
inline bool Quad2::Contains(const Quad2& lhs, const Quad2& rhs)
{
    return lhs.x < (rhs.x + rhs.w)
        && rhs.x < (lhs.x + lhs.w)
        && lhs.y < (rhs.y + rhs.h)
        && rhs.y < (lhs.y + lhs.h);
}

//-----------------------------------------------------------------------------
//      点と矩形の包含を調べます.
//-----------------------------------------------------------------------------
inline bool Quad2::Contains(int x, int y, const Quad2& quad)
{
    return (quad.x <= x && x <= (quad.x + quad.w))
        && (quad.y <= y && y <= (quad.y + quad.h));
}

namespace math { 

//-----------------------------------------------------------------------------
// Constant Values.
//-----------------------------------------------------------------------------
inline constexpr Vector3 kBoxOffsets[8] = {
    Vector3(-1.0f, -1.0f,  1.0f),
    Vector3( 1.0f, -1.0f,  1.0f),
    Vector3( 1.0f,  1.0f,  1.0f),
    Vector3(-1.0f,  1.0f,  1.0f),
    Vector3(-1.0f, -1.0f, -1.0f),
    Vector3( 1.0f, -1.0f, -1.0f),
    Vector3( 1.0f,  1.0f, -1.0f),
    Vector3(-1.0f,  1.0f, -1.0f),
};

} // namespace math

///////////////////////////////////////////////////////////////////////////////
// BoundingBox structure
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      コンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr BoundingBox::BoundingBox()
: Min( FLT_MAX,  FLT_MAX,  FLT_MAX)
, Max(-FLT_MAX, -FLT_MAX, -FLT_MAX)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr BoundingBox::BoundingBox(const Vector3& mini, const Vector3& maxi)
: Min(mini)
, Max(maxi)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      コピーコンストラクタです.
//-----------------------------------------------------------------------------
inline BoundingBox::BoundingBox(const BoundingBox& value)
: Min(value.Min)
, Max(value.Max)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      中心位置を求めます.
//-----------------------------------------------------------------------------
inline Vector3 BoundingBox::CalcCenter() const
{ return (Max + Min) * 0.5f; }

//-----------------------------------------------------------------------------
//      長さの半分を求めます.
//-----------------------------------------------------------------------------
inline Vector3 BoundingBox::CalcHalfExtent() const
{ return Vector3::Abs(Max - Min) * 0.5f; }

//-----------------------------------------------------------------------------
//      8角を取得します.
//-----------------------------------------------------------------------------
inline std::array<Vector3, 8> BoundingBox::GetCorners() const
{
    std::array<Vector3, 8> corners;

    corners[0] = Vector3(Min.x, Max.y, Max.z);
    corners[1] = Vector3(Max.x, Max.y, Max.z);
    corners[2] = Vector3(Max.x, Min.y, Max.z);
    corners[3] = Vector3(Min.x, Min.y, Max.z);
    corners[4] = Vector3(Min.x, Max.y, Min.z);
    corners[5] = Vector3(Max.x, Max.y, Min.z);
    corners[6] = Vector3(Max.x, Min.y, Min.z);
    corners[7] = Vector3(Min.x, Min.y, Min.z);

    return corners;
}

//-----------------------------------------------------------------------------
//      AABBとの交差判定を行います.
//-----------------------------------------------------------------------------
inline bool BoundingBox::Intersects(const BoundingBox& box) const
{
    return Max.x >= box.Min.x && Min.x <= box.Max.x
        && Max.y >= box.Min.y && Min.y <= box.Max.y
        && Max.z >= box.Min.z && Min.z <= box.Max.z;
}

//-----------------------------------------------------------------------------
//      球との交差判定を行います.
//-----------------------------------------------------------------------------
inline bool BoundingBox::Intersects(const BoundingSphere& sphere) const
{
    auto point = Vector3::Clamp(sphere.Center, Min, Max);
    return Vector3::DistanceSq(point, sphere.Center) <= sphere.Radius * sphere.Radius;
}

//-----------------------------------------------------------------------------
//      平面との交差判定を行います.
//-----------------------------------------------------------------------------
inline PlaneIntersectionType BoundingBox::Intersects(const Vector4& plane) const
{
    Vector3 v0, v1;
    v0.x = (plane.x >= 0.0f) ? Min.x : Max.x;
    v0.y = (plane.y >= 0.0f) ? Min.y : Max.y;
    v0.z = (plane.z >= 0.0f) ? Min.z : Max.z;

    v1.x = (plane.x >= 0.0f) ? Max.x : Min.x;
    v1.y = (plane.y >= 0.0f) ? Max.y : Min.y;
    v1.z = (plane.z >= 0.0f) ? Max.z : Min.z;

    auto d = Vector3::Dot(plane.ToVector3(), v0);
    if (d + plane.w > 0.0f)
        return PlaneIntersectionType::Front;

    d = Vector3::Dot(plane.ToVector3(), v1);
    if (d + plane.w < 0.0f)
        return PlaneIntersectionType::Back;

    return PlaneIntersectionType::Intersecting;
}

//-----------------------------------------------------------------------------
//      レイとの交差判定を行います.
//-----------------------------------------------------------------------------
inline bool BoundingBox::Intersects(const Vector3& origin, const Vector3& direction, float* distance) const
{ return IntersectRayAABB(origin, direction, Min, Max, distance); }

//-----------------------------------------------------------------------------
//      点が含まれるかどうか判定します.
//-----------------------------------------------------------------------------
inline ContainmentType BoundingBox::Contains(const Vector3& point) const
{
    if (Min.x > point.x || point.x > Max.x
     || Min.y > point.y || point.y > Max.y
     || Min.z > point.z || point.z > Max.z)
        return ContainmentType::Disjoint;

    return ContainmentType::Contains;
}

//-----------------------------------------------------------------------------
//      AABBが含まれるかどうか判定します.
//-----------------------------------------------------------------------------
inline ContainmentType BoundingBox::Contains(const BoundingBox& box) const
{
    if (Max.x <= box.Min.x || Min.x > box.Max.x)
        return ContainmentType::Disjoint;

    if (Max.y <= box.Min.y || Min.y > box.Max.y)
        return ContainmentType::Disjoint;

    if (Max.z <= box.Min.z || Min.z > box.Max.z)
        return ContainmentType::Disjoint;

    if (Min.x > box.Min.x || box.Max.x > Max.x
     || Min.y > box.Min.y || box.Max.y > Max.y
     || Min.z > box.Min.z || box.Max.z > Max.z)
        return ContainmentType::Intersects;

    return ContainmentType::Contains;
}

//-----------------------------------------------------------------------------
//      球が含まれるかどうか判定します.
//-----------------------------------------------------------------------------
inline ContainmentType BoundingBox::Contains(const BoundingSphere& sphere) const
{
    auto v = Vector3::Clamp(sphere.Center, Min, Max);
    auto d = Vector3::DistanceSq(sphere.Center, v);
    if (d > sphere.Radius * sphere.Radius)
        return ContainmentType::Disjoint;

    if (Min.x + sphere.Radius <= sphere.Center.x || sphere.Center.x > Max.x - sphere.Radius || Max.x - Min.x <= sphere.Radius
     || Min.y + sphere.Radius <= sphere.Center.y || sphere.Center.y > Max.y - sphere.Radius || Max.x - Min.y <= sphere.Radius
     || Min.z + sphere.Radius <= sphere.Center.z || sphere.Center.z > Max.z - sphere.Radius || Max.x - Min.z <= sphere.Radius)
        return ContainmentType::Intersects;

    return ContainmentType::Contains;
}

//-----------------------------------------------------------------------------
//      6平面によって含まれるかどうか判定します.
//-----------------------------------------------------------------------------
inline ContainmentType BoundingBox::ContainedBy(const std::array<Vector4, 6>& planes) const
{
    bool intersecting = false;
    for (const auto& plane : planes)
    {
        auto result = Intersects(plane);
        if (result == PlaneIntersectionType::Back)
            return ContainmentType::Disjoint;

        if (result == PlaneIntersectionType::Intersecting)
            intersecting = true;
    }
    return intersecting
        ? ContainmentType::Intersects 
        : ContainmentType::Contains;
}

//-----------------------------------------------------------------------------
//      等価比較演算子です.
//-----------------------------------------------------------------------------
inline bool BoundingBox::operator == (const BoundingBox& value) const
{
    return (Min == value.Min)
        && (Max == value.Max);
}

//-----------------------------------------------------------------------------
//      非等価比較演算子です.
//-----------------------------------------------------------------------------
inline bool BoundingBox::operator != (const BoundingBox& value) const
{
    return (Min != value.Min)
        || (Max != value.Max);
}

//-----------------------------------------------------------------------------
//      代入演算子です.
//-----------------------------------------------------------------------------
inline BoundingBox& BoundingBox::operator = (const BoundingBox& value)
{
    Min = value.Min;
    Max = value.Max;
    return *this;
}

//-----------------------------------------------------------------------------
//      マージします.
//-----------------------------------------------------------------------------
inline BoundingBox BoundingBox::CreateMerged(const BoundingBox& lhs, const BoundingBox& rhs)
{
    auto mini = Vector3::Min(lhs.Min, rhs.Max);
    auto maxi = Vector3::Max(lhs.Max, rhs.Max);
    return BoundingBox(mini, maxi);
}

//-----------------------------------------------------------------------------
//      球からAABBを生成します.
//-----------------------------------------------------------------------------
inline BoundingBox BoundingBox::CreateFromSphere(const BoundingSphere& sphere)
{ return BoundingBox(sphere.Center, Vector3(sphere.Radius, sphere.Radius, sphere.Radius)); }

//-----------------------------------------------------------------------------
//      点群からAABBを生成します.
//-----------------------------------------------------------------------------
inline BoundingBox BoundingBox::CreateFromPoints(const Vector3* points, size_t count)
{
    if (!points || count == 0) 
        return BoundingBox();

    auto mini = points[0];
    auto maxi = points[0];
    for (size_t i = 1; i < count; ++i) 
    {
        mini = Vector3::Min(mini, points[i]);
        maxi = Vector3::Max(maxi, points[i]);
    }
    return BoundingBox(mini, maxi);
}

//-----------------------------------------------------------------------------
//      点群からAABBを生成します.
//-----------------------------------------------------------------------------
inline BoundingBox BoundingBox::CreateFromPoints(const float* points, size_t count, size_t stride)
{
    if (!points || count == 0) 
        return BoundingBox();

    auto mini = Vector3(points[0], points[1], points[2]);
    auto maxi = Vector3(points[0], points[1], points[2]);
    points += stride;

    for (size_t i = 1; i < count; ++i) 
    {
        auto p = Vector3(points[0], points[1], points[2]);
        mini = Vector3::Min(mini, p);
        maxi = Vector3::Max(maxi, p);
        points += stride;
    }
    return BoundingBox(mini, maxi);
}

//-----------------------------------------------------------------------------
//      指定行列で変換します.
//-----------------------------------------------------------------------------
inline BoundingBox BoundingBox::Transform(const BoundingBox& box, const Matrix4x4& mtx)
{
    auto corners = box.GetCorners();
    for (auto& corner : corners) 
    { corner = Vector3::Transform(corner, mtx); }

    return CreateFromPoints(corners.data(), corners.size());
}

//-----------------------------------------------------------------------------
//      指定行列で変換します.
//-----------------------------------------------------------------------------
inline BoundingBox BoundingBox::Transform(const BoundingBox& box, const Matrix4x3& mtx)
{
    auto corners = box.GetCorners();
    for (auto& corner : corners) 
    { corner = Vector3::Transform(corner, mtx); }

    return CreateFromPoints(corners.data(), corners.size());
}


///////////////////////////////////////////////////////////////////////////////
// BoundingSphere structure
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      コンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr BoundingSphere::BoundingSphere()
: Center(0.0f, 0.0f, 0.0f)
, Radius(0.0f)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr BoundingSphere::BoundingSphere(const Vector3& center, float radius)
: Center(center)
, Radius(radius)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      コピーコンストラクタです.
//-----------------------------------------------------------------------------
inline BoundingSphere::BoundingSphere(const BoundingSphere& value)
: Center(value.Center), Radius(value.Radius)
{ /* DO_NOTHING */}

//-----------------------------------------------------------------------------
//      AABBとの交差判定を行います.
//-----------------------------------------------------------------------------
inline bool BoundingSphere::Intersects(const BoundingBox& box) const
{ return box.Intersects(*this); }

//-----------------------------------------------------------------------------
//      球との交差判定を行います.
//-----------------------------------------------------------------------------
inline bool BoundingSphere::Intersects(const BoundingSphere& sphere) const
{
    auto radius = Radius + sphere.Radius;
    return Vector3::DistanceSq(Center, sphere.Center) <= radius * radius;
}

//-----------------------------------------------------------------------------
//      平面との交差判定を行います.
//-----------------------------------------------------------------------------
inline PlaneIntersectionType BoundingSphere::Intersects(const Vector4& plane) const
{
    auto d = Vector4::PlaneDistance(plane, Center);
    if (d > Radius) 
        return PlaneIntersectionType::Front;
    if (d < -Radius)
        return PlaneIntersectionType::Back;

    return PlaneIntersectionType::Intersecting;
}

//-----------------------------------------------------------------------------
//      レイとの交差判定を行います.
//-----------------------------------------------------------------------------
inline bool BoundingSphere::Intersects(const Vector3& origin, const Vector3& direction, float* distance) const
{ return IntersectRaySphere(origin, direction, Center, Radius, distance); }

//-----------------------------------------------------------------------------
//      点が含まれるかどうか判定します.
//-----------------------------------------------------------------------------
inline ContainmentType BoundingSphere::Contains(const Vector3& point) const
{
    return Vector3::DistanceSq(Center, point) <= Radius * Radius
        ? ContainmentType::Contains 
        : ContainmentType::Disjoint;
}

//-----------------------------------------------------------------------------
//      AABBが含まれるかどうか判定します.
//-----------------------------------------------------------------------------
inline ContainmentType BoundingSphere::Contains(const BoundingBox& box) const
{
    auto corners = box.GetCorners();
    bool all = true;
    for (const auto& p : corners)
    {
        if (Contains(p) != ContainmentType::Contains) 
            all = false;
    }
    if (all)
        return ContainmentType::Contains;

    return Intersects(box)
        ? ContainmentType::Intersects
        : ContainmentType::Disjoint;
}

//-----------------------------------------------------------------------------
//      球が含まれるかどうか判定します.
//-----------------------------------------------------------------------------
inline ContainmentType BoundingSphere::Contains(const BoundingSphere& sphere) const
{
    auto d = Vector3::Distance(Center, sphere.Center);
    if (d + sphere.Radius <= Radius)
        return ContainmentType::Contains;

    return (d <= Radius + sphere.Radius)
        ? ContainmentType::Intersects
        : ContainmentType::Disjoint;
}

//-----------------------------------------------------------------------------
//      6平面によって含まれるかどうか判定します.
//-----------------------------------------------------------------------------
inline ContainmentType BoundingSphere::ContainedBy(const std::array<Vector4, 6>& planes) const
{
    bool intersecting = false;
    for (const auto& p : planes)
    {
        auto type = Intersects(p);
        if (type == PlaneIntersectionType::Back)
            return ContainmentType::Disjoint;

        if (type == PlaneIntersectionType::Intersecting) 
            intersecting = true;
    }
    return intersecting 
        ? ContainmentType::Intersects
        : ContainmentType::Contains;
}

//-----------------------------------------------------------------------------
//      等価比較演算子です
//-----------------------------------------------------------------------------
inline bool BoundingSphere::operator == (const BoundingSphere& value) const
{ return (Center == value.Center) && IsEqual(Radius, value.Radius); }

//-----------------------------------------------------------------------------
//      非等価比較演算子です.
//-----------------------------------------------------------------------------
inline bool BoundingSphere::operator != (const BoundingSphere& value) const
{ return !(*this == value); }

//-----------------------------------------------------------------------------
//      代入演算子です.
//-----------------------------------------------------------------------------
inline BoundingSphere& BoundingSphere::operator = (const BoundingSphere& value)
{
    Center = value.Center;
    Radius = value.Radius;
    return (*this);
}

//-----------------------------------------------------------------------------
//      マージします.
//-----------------------------------------------------------------------------
inline BoundingSphere BoundingSphere::CreateMerged(const BoundingSphere& lhs, const BoundingSphere& rhs)
{
    auto delta    = rhs.Center - lhs.Center;
    auto distance = delta.Length();
    if (lhs.Radius >= distance + rhs.Radius)
        return lhs;
    if (rhs.Radius >= distance + lhs.Radius) 
        return rhs;

    auto radius = (distance + lhs.Radius + rhs.Radius) * 0.5f;
    auto center = lhs.Center + delta * ((radius - lhs.Radius) / distance);
    return BoundingSphere(center, radius);
}

//-----------------------------------------------------------------------------
//      AABBから生成します.
//-----------------------------------------------------------------------------
inline BoundingSphere BoundingSphere::CreateFromBoundingBox(const BoundingBox& box)
{ return BoundingSphere((box.Min + box.Max) * 0.5f, (box.Max - box.Min).Length() * 0.5f); }

//-----------------------------------------------------------------------------
//      点群から生成します.
//-----------------------------------------------------------------------------
inline BoundingSphere BoundingSphere::CreateFromPoints(const Vector3* points, size_t count)
{
    auto box = BoundingBox::CreateFromPoints(points, count);
    return CreateFromBoundingBox(box);
}

//-----------------------------------------------------------------------------
//      点群から生成します.
//-----------------------------------------------------------------------------
inline BoundingSphere BoundingSphere::CreateFromPoints(const float* points, size_t count, size_t stride)
{
    auto box = BoundingBox::CreateFromPoints(points, count, stride);
    return CreateFromBoundingBox(box);
}

//-----------------------------------------------------------------------------
//      指定行列で変換します.
//-----------------------------------------------------------------------------
inline BoundingSphere BoundingSphere::Transform(const BoundingSphere& sphere, const Matrix4x4& value)
{
    auto center = Vector3::Transform(sphere.Center, value);
    auto x = Vector3::TransformNormal(Vector3(sphere.Radius, 0.0f, 0.0f), value).Length();
    auto y = Vector3::TransformNormal(Vector3(0.0f, sphere.Radius, 0.0f), value).Length();
    auto z = Vector3::TransformNormal(Vector3(0.0f, 0.0f, sphere.Radius), value).Length();
    return BoundingSphere(center, Max(x, Max(y, z)));
}

//-----------------------------------------------------------------------------
//      指定行列で変換します.
//-----------------------------------------------------------------------------
inline BoundingSphere BoundingSphere::Transform(const BoundingSphere& sphere, const Matrix4x3& value)
{
    auto center = Vector3::Transform(sphere.Center, value);
    auto x = Vector3::TransformNormal(Vector3(sphere.Radius, 0.0f, 0.0f), value).Length();
    auto y = Vector3::TransformNormal(Vector3(0.0f, sphere.Radius, 0.0f), value).Length();
    auto z = Vector3::TransformNormal(Vector3(0.0f, 0.0f, sphere.Radius), value).Length();
    return BoundingSphere(center, Max(x, Max(y, z)));
}


///////////////////////////////////////////////////////////////////////////////
// BoundingOrientedBox structure
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      コンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr BoundingOrientedBox::BoundingOrientedBox()
: Center        (0.0f, 0.0f, 0.0f)
, HalfExtents   (0.0f, 0.0f, 0.0f)
, Orientation   (0.0f, 0.0f, 0.0f, 1.0f)
{ /* DO_NOITHING */ }

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr BoundingOrientedBox::BoundingOrientedBox
(
    const Vector3&      center,
    const Vector3&      halfExtents,
    const Quaternion&   orientation
)
: Center        (center)
, HalfExtents   (halfExtents)
, Orientation   (orientation)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      コピーコンストラクタです.
//-----------------------------------------------------------------------------
inline BoundingOrientedBox::BoundingOrientedBox(const BoundingOrientedBox& value)
: Center        (value.Center)
, HalfExtents   (value.HalfExtents)
, Orientation   (value.Orientation)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      8角を取得します.
//-----------------------------------------------------------------------------
inline std::array<Vector3, 8> BoundingOrientedBox::GetCorners() const
{
    std::array<Vector3, 8> result;

    for(size_t i=0; i<result.size(); ++i)
        result[i] = Vector3::Rotate(HalfExtents * math::kBoxOffsets[i], Orientation) + Center;

    return result;
}

//-----------------------------------------------------------------------------
//      AABBとの交差判定を行います.
//-----------------------------------------------------------------------------
inline bool BoundingOrientedBox::Intersects(const BoundingBox& value) const
{
    auto obb = CreateFromBoundingBox(value);
    return Intersects(obb);
}

//-----------------------------------------------------------------------------
//      球との交差判定を行います.
//-----------------------------------------------------------------------------
inline bool BoundingOrientedBox::Intersects(const BoundingSphere& value) const
{
    auto sphereCenter = Vector3::InverseRotate(value.Center - Center, Orientation);

    float d2 = 0.0f;

    if (sphereCenter.x < -HalfExtents.x) 
        d2 += Pow2(sphereCenter.x + HalfExtents.x);
    else if (sphereCenter.x > HalfExtents.x) 
        d2 += Pow2(sphereCenter.x - HalfExtents.x);

    if (sphereCenter.y < -HalfExtents.y) 
        d2 += Pow2(sphereCenter.y + HalfExtents.y);
    else if (sphereCenter.y > HalfExtents.y) 
        d2 += Pow2(sphereCenter.y - HalfExtents.y);

    if (sphereCenter.z < -HalfExtents.z) 
        d2 += Pow2(sphereCenter.z + HalfExtents.z);
    else if (sphereCenter.z > HalfExtents.z) 
        d2 += Pow2(sphereCenter.z - HalfExtents.z);

    return (d2 < Pow2(value.Radius));
}

//-----------------------------------------------------------------------------
//      OBBとの交差判定を行います.
//-----------------------------------------------------------------------------
inline bool BoundingOrientedBox::Intersects(const BoundingOrientedBox& box) const
{
    //-------------------------------------------------------------------------
    // A = this
    // B = box
    //
    // すべて A のローカル座標系で計算する.
    //-------------------------------------------------------------------------

    //--------------------------------------------------------------------------
    // B の姿勢を A の座標系から見た相対回転.
    //
    // DirectXMath:
    //     Q = A_quat * conjugate(B_quat)
    //
    // と同じ.
    //--------------------------------------------------------------------------
    const auto Q = Quaternion::Multiply(Orientation, Quaternion::Conjugate(box.Orientation));

    //--------------------------------------------------------------------------
    // B のローカル X/Y/Z 軸を A の座標系へ変換.
    //
    // DirectXCollision の R の各行/列を、
    // Vector3::Rotate() によって直接取得する.
    //--------------------------------------------------------------------------
    const auto Bx = Vector3::Rotate(Vector3(1.0f, 0.0f, 0.0f), Q);
    const auto By = Vector3::Rotate(Vector3(0.0f, 1.0f, 0.0f), Q);
    const auto Bz = Vector3::Rotate(Vector3(0.0f, 0.0f, 1.0f), Q);

    //--------------------------------------------------------------------------
    // B の中心を A のローカル座標系へ変換.
    //
    // DirectXMath:
    //     t = XMVector3InverseRotate(B_cent - A_cent, A_quat)
    //--------------------------------------------------------------------------
    const auto t = Vector3::InverseRotate(box.Center - Center, Orientation);

    //--------------------------------------------------------------------------
    // 各 OBB の半サイズ.
    //--------------------------------------------------------------------------
    const Vector3 hA = HalfExtents;
    const Vector3 hB = box.HalfExtents;

    //--------------------------------------------------------------------------
    // Separating Axis Test.
    //
    // 軸 axis に対する各 OBB の射影半径を求め、
    //
    //     |dot(t, axis)| > radiusA + radiusB
    //
    // なら、その axis が分離軸となる.
    //
    // axis は正規化する必要がない.
    // 左辺・右辺とも axis の長さに比例するため.
    //--------------------------------------------------------------------------
    const auto TestAxis = [&](const Vector3& axis) -> bool
    {
        const float axisLengthSq = Vector3::Dot(axis, axis);

        // A_i と B_j が平行な場合など、Cross() が零ベクトルになる軸はテスト不要.
        if (axisLengthSq <= 1.0e-12f)
            return true;

        const float distance =
            std::fabs(Vector3::Dot(t, axis));

        // A の射影半径.
        //
        // A のローカル軸は
        //     (1,0,0)
        //     (0,1,0)
        //     (0,0,1)
        // なので、単純に axis の各成分を使用できる.
        const float radiusA =
            hA.x * std::fabs(axis.x) +
            hA.y * std::fabs(axis.y) +
            hA.z * std::fabs(axis.z);

        // B の射影半径.
        //
        // Bx / By / Bz は A の座標系で表された
        // B の各ローカル軸.
        const float radiusB =
            hB.x * std::fabs(Vector3::Dot(Bx, axis)) +
            hB.y * std::fabs(Vector3::Dot(By, axis)) +
            hB.z * std::fabs(Vector3::Dot(Bz, axis));

        // 分離軸が見つかった.
        if (distance > radiusA + radiusB)
            return false;

        return true;
    };

    //--------------------------------------------------------------------------
    // 1. A の 3 軸
    //
    //     A0 = (1,0,0)
    //     A1 = (0,1,0)
    //     A2 = (0,0,1)
    //--------------------------------------------------------------------------
    if (!TestAxis(Vector3(1.0f, 0.0f, 0.0f)))
        return false;

    if (!TestAxis(Vector3(0.0f, 1.0f, 0.0f)))
        return false;

    if (!TestAxis(Vector3(0.0f, 0.0f, 1.0f)))
        return false;

    //--------------------------------------------------------------------------
    // 2. B の 3 軸
    //--------------------------------------------------------------------------
    if (!TestAxis(Bx))
        return false;

    if (!TestAxis(By))
        return false;

    if (!TestAxis(Bz))
        return false;

    //--------------------------------------------------------------------------
    // 3. A_i x B_j
    //
    // OBB vs OBB の SAT で必要となる 9 本の軸.
    //
    //     A0 x B0
    //     A0 x B1
    //     A0 x B2
    //     A1 x B0
    //     A1 x B1
    //     A1 x B2
    //     A2 x B0
    //     A2 x B1
    //     A2 x B2
    //--------------------------------------------------------------------------
    const Vector3 A0(1.0f, 0.0f, 0.0f);
    const Vector3 A1(0.0f, 1.0f, 0.0f);
    const Vector3 A2(0.0f, 0.0f, 1.0f);

    if (!TestAxis(Vector3::Cross(A0, Bx)))
        return false;

    if (!TestAxis(Vector3::Cross(A0, By)))
        return false;

    if (!TestAxis(Vector3::Cross(A0, Bz)))
        return false;

    if (!TestAxis(Vector3::Cross(A1, Bx)))
        return false;

    if (!TestAxis(Vector3::Cross(A1, By)))
        return false;

    if (!TestAxis(Vector3::Cross(A1, Bz)))
        return false;

    if (!TestAxis(Vector3::Cross(A2, Bx)))
        return false;

    if (!TestAxis(Vector3::Cross(A2, By)))
        return false;

    if (!TestAxis(Vector3::Cross(A2, Bz)))
        return false;

    // 15 軸すべてで分離軸が見つからなかった.
    return true;
}

//-----------------------------------------------------------------------------
//      平面との交差判定を行います.
//-----------------------------------------------------------------------------
inline PlaneIntersectionType BoundingOrientedBox::Intersects(const Vector4& plane) const
{
    auto rotation = Matrix4x4::CreateFromQuaternion(Orientation);

    auto axisX = rotation.GetBasisX();
    auto axisY = rotation.GetBasisY();
    auto axisZ = rotation.GetBasisZ();

    auto n = plane.ToVector3();

    auto r = HalfExtents.x * fabs(Vector3::Dot(n, axisX))
           + HalfExtents.y * fabs(Vector3::Dot(n, axisY))
           + HalfExtents.z * fabs(Vector3::Dot(n, axisZ));

    auto s = Vector3::Dot(n, Center) - plane.w;

    if (-r > s)
        return PlaneIntersectionType::Back;
    else if (s > r)
        return PlaneIntersectionType::Front;

    return PlaneIntersectionType::Intersecting;
}

//-----------------------------------------------------------------------------
//      レイとの交差判定を行います.
//-----------------------------------------------------------------------------
inline bool BoundingOrientedBox::Intersects(const Vector3& origin, const Vector3& direction, float* distance) const
{
    return IntersectRayOBB(
        origin,
        direction,
        Center,
        HalfExtents,
        Orientation,
        distance);
}

//-----------------------------------------------------------------------------
//      点が含まれるかどうか判定します.
//-----------------------------------------------------------------------------
inline ContainmentType BoundingOrientedBox::Contains(const Vector3& value) const
{
    auto v = Vector3::InverseRotate(value - Center, Orientation);
    return Vector3::InBounds(v, HalfExtents) ? ContainmentType::Contains : ContainmentType::Disjoint;
}

//-----------------------------------------------------------------------------
//      AABBが含まれるかどうか判定します.
//-----------------------------------------------------------------------------
inline ContainmentType BoundingOrientedBox::Contains(const BoundingBox& value) const
{
    auto obb = CreateFromBoundingBox(value);
    return Contains(obb);
}

//-----------------------------------------------------------------------------
//      球が含まれるかどうか判定します.
//-----------------------------------------------------------------------------
inline ContainmentType BoundingOrientedBox::Contains(const BoundingSphere& value) const
{
    auto sphereCenter = Vector3::InverseRotate(value.Center - Center, Orientation);

    auto d2 = 0.0f;
    if (sphereCenter.x < -HalfExtents.x)
        d2 += Pow2(sphereCenter.x + HalfExtents.x);
    else if (sphereCenter.x > HalfExtents.x)
        d2 += Pow2(sphereCenter.x - HalfExtents.x);

    if (sphereCenter.y < -HalfExtents.y)
        d2 += Pow2(sphereCenter.y + HalfExtents.y);
    else if (sphereCenter.y > HalfExtents.y)
        d2 += Pow2(sphereCenter.y - HalfExtents.y);

    if (sphereCenter.z < -HalfExtents.z)
        d2 += Pow2(sphereCenter.z + HalfExtents.z);
    else if (sphereCenter.z > HalfExtents.z)
        d2 += Pow2(sphereCenter.z - HalfExtents.z);

    if (d2 > Pow2(value.Radius))
        return ContainmentType::Disjoint;

    auto mini = sphereCenter - Vector3(value.Radius, value.Radius, value.Radius);
    auto maxi = sphereCenter + Vector3(value.Radius, value.Radius, value.Radius);

    return Vector3::InBounds(mini, HalfExtents) && Vector3::InBounds(maxi, HalfExtents) 
        ? ContainmentType::Contains
        : ContainmentType::Intersects;
}

//-----------------------------------------------------------------------------
//      OBBが含まれるかどうか判定します.
//-----------------------------------------------------------------------------
inline ContainmentType BoundingOrientedBox::Contains(const BoundingOrientedBox& value) const
{
    if (!Intersects(value))
        return ContainmentType::Disjoint;

    auto offset = value.Center - Center;

    for(size_t i=0; i<8; ++i)
    {
        auto c = Vector3::Rotate(value.HalfExtents * math::kBoxOffsets[i], value.Orientation) + offset;
        c = Vector3::InverseRotate(c, Orientation);

        if (!Vector3::InBounds(c, HalfExtents))
            return ContainmentType::Intersects;
    }

    return ContainmentType::Contains;
}

//-----------------------------------------------------------------------------
//      錐台によって含まれるかどうか判定します.
//-----------------------------------------------------------------------------
inline ContainmentType BoundingOrientedBox::ContainedBy(const std::array<Vector4, 6>& planes) const
{
    bool outside = false;
    bool inside  = false;

    auto mtx = Matrix4x4::CreateFromQuaternion(Orientation);
    auto axis0 = mtx.GetBasisX();
    auto axis1 = mtx.GetBasisY();
    auto axis2 = mtx.GetBasisZ();

    math::FastIntersectOrientedBoxPlane(Center, HalfExtents, axis0, axis1, axis2, planes[0], outside, inside);

    bool anyOutside = outside;
    bool allInside  = inside;

    for(size_t i=1; i<6; ++i)
    {
        math::FastIntersectOrientedBoxPlane(Center, HalfExtents, axis0, axis1, axis2, planes[i], outside, inside);
        anyOutside |= outside;
        allInside  &= inside;
    }

    if (anyOutside)
        return ContainmentType::Disjoint;
    if (allInside)
        return ContainmentType::Contains;
    return ContainmentType::Intersects;
}

//-----------------------------------------------------------------------------
//      等価比較演算子です.
//-----------------------------------------------------------------------------
inline bool BoundingOrientedBox::operator == (const BoundingOrientedBox& value) const
{
    return (Center      == value.Center)
        && (HalfExtents == value.HalfExtents)
        && (Orientation == value.Orientation);
}

//-----------------------------------------------------------------------------
//      非等価比較演算子です.
//-----------------------------------------------------------------------------
inline bool BoundingOrientedBox::operator != (const BoundingOrientedBox& value) const
{
    return (Center      != value.Center)
        || (HalfExtents != value.HalfExtents)
        || (Orientation != value.Orientation);
}

//-----------------------------------------------------------------------------
//      代入演算子です.
//-----------------------------------------------------------------------------
inline BoundingOrientedBox& BoundingOrientedBox::operator = (const BoundingOrientedBox& value)
{
    Center      = value.Center;
    HalfExtents = value.HalfExtents;
    Orientation = value.Orientation;
    return (*this);
}

//-----------------------------------------------------------------------------
//      AABBからOBBを生成します.
//-----------------------------------------------------------------------------
inline BoundingOrientedBox BoundingOrientedBox::CreateFromBoundingBox(const BoundingBox& value)
{
    return BoundingOrientedBox(
        value.CalcCenter(),
        value.CalcHalfExtent(),
        Quaternion(0.0f, 0.0f, 0.0f, 1.0f));
}

//-----------------------------------------------------------------------------
//      点群からOBBを生成します.
//-----------------------------------------------------------------------------
inline BoundingOrientedBox BoundingOrientedBox::CreateFromPoints(const Vector3* point, size_t count)
{
    Vector3 centerOfMass(0.0f, 0.0f, 0.0f);

    for(size_t i=0; i<count; ++i)
    {
        centerOfMass += point[i];
    }
    centerOfMass /= float(count);

    auto xx_yy_zz = Vector3(0.0f, 0.0f, 0.0f);
    auto xy_xz_yz = Vector3(0.0f, 0.0f, 0.0f);

    for(size_t i=0; i<count; ++i)
    {
        xx_yy_zz += point[i] * point[i];

        auto xxy = Vector3(point[i].x, point[i].x, point[i].y);
        auto yzz = Vector3(point[i].y, point[i].z, point[i].z);

        xy_xz_yz += xxy * yzz;
    }

    Vector3 v1, v2, v3;
    math::CalculateEigenVectorsFromCovarianceMatrix(
        xx_yy_zz.x,
        xx_yy_zz.y,
        xx_yy_zz.z,
        xy_xz_yz.x,
        xy_xz_yz.y,
        xy_xz_yz.z,
        &v1,
        &v2,
        &v3);

    Matrix4x4 mtx(
        Vector4(v1, 0.0f),
        Vector4(v2, 0.0f),
        Vector4(v3, 0.0f),
        Vector4(0.0f, 0.0f, 0.0f, 1.0f));

    auto det = mtx.Determinant();

    if (det < 0.0f)
    {
        mtx.row[0] = -mtx.row[0];
        mtx.row[1] = -mtx.row[1];
        mtx.row[2] = -mtx.row[2];
    }

    auto orientation = Quaternion::CreateFromRotationMatrix(mtx);
    orientation = Quaternion::Normalize(orientation);

    mtx = Matrix4x4::CreateFromQuaternion(orientation);
    auto inverseMtx = Matrix4x4::Invert(mtx);

    Vector3 mini, maxi;
    mini = maxi = Vector3::TransformNormal(point[0], inverseMtx);

    for(size_t i=1; i<count; ++i)
    {
        auto p = Vector3::TransformNormal(point[i], inverseMtx);
        mini = Vector3::Min(mini, p);
        maxi = Vector3::Max(maxi, p);
    }

    auto center = (mini + maxi) * 0.5f;
    center = Vector3::TransformNormal(center, mtx);

    return BoundingOrientedBox(
        center,
        Vector3::Abs(maxi - mini) * 0.5f,
        orientation);
}

//-----------------------------------------------------------------------------
//      点群からOBBを生成します.
//-----------------------------------------------------------------------------
inline BoundingOrientedBox BoundingOrientedBox::CreateFromPoints(const float* points, size_t count, size_t stride)
{
    auto pnt = points;
    Vector3 centerOfMass(0.0f, 0.0f, 0.0f);

    for(size_t i=0; i<count; ++i)
    {
        auto p = Vector3(pnt[0], pnt[1], pnt[2]);
        pnt += stride;

        centerOfMass += p;
    }
    centerOfMass /= float(count);

    auto xx_yy_zz = Vector3(0.0f, 0.0f, 0.0f);
    auto xy_xz_yz = Vector3(0.0f, 0.0f, 0.0f);

    pnt = points;
    for(size_t i=0; i<count; ++i)
    {
        auto p = Vector3(pnt[0], pnt[1], pnt[2]);
        pnt += stride;

        xx_yy_zz += p * p;

        auto xxy = Vector3(p.x, p.x, p.y);
        auto yzz = Vector3(p.y, p.z, p.z);

        xy_xz_yz += xxy * yzz;
    }

    Vector3 v1, v2, v3;
    math::CalculateEigenVectorsFromCovarianceMatrix(
        xx_yy_zz.x,
        xx_yy_zz.y,
        xx_yy_zz.z,
        xy_xz_yz.x,
        xy_xz_yz.y,
        xy_xz_yz.z,
        &v1,
        &v2,
        &v3);

    Matrix4x4 mtx(
        Vector4(v1, 0.0f),
        Vector4(v2, 0.0f),
        Vector4(v3, 0.0f),
        Vector4(0.0f, 0.0f, 0.0f, 1.0f));

    auto det = mtx.Determinant();

    if (det < 0.0f)
    {
        mtx.row[0] = -mtx.row[0];
        mtx.row[1] = -mtx.row[1];
        mtx.row[2] = -mtx.row[2];
    }

    auto orientation = Quaternion::CreateFromRotationMatrix(mtx);
    orientation = Quaternion::Normalize(orientation);

    mtx = Matrix4x4::CreateFromQuaternion(orientation);
    auto inverseMtx = Matrix4x4::Invert(mtx);

    pnt = points;

    Vector3 mini, maxi;
    mini = maxi = Vector3::TransformNormal(Vector3(pnt[0], pnt[1], pnt[2]), inverseMtx);
    pnt += stride;

    for(size_t i=1; i<count; ++i)
    {
        auto pt = Vector3(pnt[0], pnt[1], pnt[2]);
        pnt += stride;

        auto p = Vector3::TransformNormal(pt, inverseMtx);
        mini = Vector3::Min(mini, p);
        maxi = Vector3::Max(maxi, p);
    }

    auto center = (mini + maxi) * 0.5f;
    center = Vector3::TransformNormal(center, mtx);

    return BoundingOrientedBox(
        center,
        Vector3::Abs(maxi - mini) * 0.5f,
        orientation);
}

//-----------------------------------------------------------------------------
//      指定行列で変換します.
//-----------------------------------------------------------------------------
inline BoundingOrientedBox BoundingOrientedBox::Transform(const BoundingOrientedBox& box, const Matrix4x4& mtx)
{
    auto corner = box.HalfExtents * math::kBoxOffsets[0] + box.Center;
    corner = Vector3::Transform(corner, mtx);

    Vector3 mini = corner;
    Vector3 maxi = corner;

    for(size_t i=1; i<8; ++i)
    {
        corner = box.HalfExtents * math::kBoxOffsets[i] + box.Center;
        corner = Vector3::Transform(corner, mtx);

        mini = Vector3::Min(mini, corner);
        maxi = Vector3::Max(mini, corner);
    }

    auto center  = (mini + maxi) * 0.5f;
    auto extents = Vector3::Abs(maxi - mini) * 0.5f;

    return BoundingOrientedBox(center, extents, box.Orientation);
}

//-----------------------------------------------------------------------------
//      指定行列で変換します.
//-----------------------------------------------------------------------------
inline BoundingOrientedBox BoundingOrientedBox::Transform(const BoundingOrientedBox& box, const Matrix4x3& mtx)
{
    auto corner = box.HalfExtents * math::kBoxOffsets[0] + box.Center;
    corner = Vector3::Transform(corner, mtx);

    Vector3 mini = corner;
    Vector3 maxi = corner;

    for(size_t i=1; i<8; ++i)
    {
        corner = box.HalfExtents * math::kBoxOffsets[i] + box.Center;
        corner = Vector3::Transform(corner, mtx);

        mini = Vector3::Min(mini, corner);
        maxi = Vector3::Max(mini, corner);
    }

    auto center  = (mini + maxi) * 0.5f;
    auto extents = Vector3::Abs(maxi - mini) * 0.5f;

    return BoundingOrientedBox(center, extents, box.Orientation);
}

///////////////////////////////////////////////////////////////////////////////
// Other functions.
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      正規直交基底を求めます.
//-----------------------------------------------------------------------------
inline void CalcONB(const Vector3& N, Vector3& T, Vector3& B)
{
    // Tom Duff, James Burgess, Per Christensen, Christophe Hery, Andrew Kensler, Max Liani, and Ryusuke Villemin
    // "Building an Orthonormal Bais, Revisited",
    // Journal of Computer Graphics Techniques Vol.6, No.1, 2017.
    // Listing 3.参照.
    float s = (N.z >= 0.0) ? 1.0f : -1.0f;
    float a = -1.0f / (s + N.z);
    float b = N.x * N.y * a;
    T = Vector3(1.0f + s * N.x * N.x * a, s * b, -s * N.x);
    B = Vector3(b, s + N.y * N.y * a, -N.y);
}

//-----------------------------------------------------------------------------
//      八面体リピート処理を行います.
//-----------------------------------------------------------------------------
inline Vector2 OctahedronWrap(const Vector2& value)
{
    return Vector2(
        1.0f - abs(value.y) * ((value.x >= 0.0f) ? 1.0f : -1.0f),
        1.0f - abs(value.x) * ((value.y >= 0.0f) ? 1.0f : -1.0f));
}

//-----------------------------------------------------------------------------
//      八面体エンコード処理を行います.
//-----------------------------------------------------------------------------
inline Vector2 EncodeOctahedron(const Vector3& value)
{
    // Octahedron normal vector encoding.
    // https://knarkowicz.wordpress.com/2014/04/16/octahedron-normal-vector-encoding/
    auto div = abs(value.x) + abs(value.y) + abs(value.z);
    Vector3 n = value / div;
    Vector2 ret = (n.z >= 0.0f) ? n.ToVector2() : OctahedronWrap(n.ToVector2());
    return ret * 0.5f + Vector2(0.5f, 0.5f);
}

//-----------------------------------------------------------------------------
//      八面体デコード処理を行います.
//-----------------------------------------------------------------------------
inline Vector3 DecodeOctahedron(const Vector2& value)
{
    // Octahedron normal vector encoding.
    // https://knarkowicz.wordpress.com/2014/04/16/octahedron-normal-vector-encoding/
    auto e = value * 2.0f - Vector2(1.0f, 1.0f);
    auto n = Vector3(e.x, e.y, 1.0f - abs(e.x) - abs(e.y));
    auto t = Saturate(-n.z);
    n.x += ((n.x >= 0.0f) ? -t : t);
    n.y += ((n.y >= 0.0f) ? -t : t);
    return Vector3::SafeNormalize(n, Vector3(0.0f, 0.0f, 0.0f));
}

//-----------------------------------------------------------------------------
//      ダイアモンドエンコード処理を行います.
//-----------------------------------------------------------------------------
inline float EncodeDiamond(const Vector2& value)
{
    auto m = abs(value.x) + abs(value.y);
    auto x = value.x / m;
    auto s = Sign(value.x);
    return -s * 0.25f * x + 0.5f + s * 0.25f;
}

//-----------------------------------------------------------------------------
//      ダイアモンドデコード処理を行います.
//-----------------------------------------------------------------------------
inline Vector2 DecodeDiamond(float value)
{
    Vector2 ret;
    auto s = Sign(value - 0.5f);
    ret.x = -s * 4.0f * value + 1.0f + s * 2.0f;
    ret.y =  s * (1.0f - abs(value));
    return Vector2::SafeNormalize(ret, Vector2(0.0f, 0.0f));
}

//-----------------------------------------------------------------------------
//      接線ベクトルをダイアモンドエンコードします.
//-----------------------------------------------------------------------------
inline float EncodeTangentByDiamond(const Vector3& normal, const Vector3& tangent)
{
    Vector3 t1;
    if (abs(normal.y) > abs(normal.z))
        t1 = Vector3(normal.y, -normal.x, 0.0f);
    else
        t1 = Vector3(normal.z, 0.0f, -normal.x);

    t1 = Vector3::Normalize(t1);
    auto t2 = Vector3::Cross(t1, normal);
    auto pt = Vector2(Vector3::Dot(tangent, t1), Vector3::Dot(tangent, t2));
    return EncodeDiamond(pt);
}

//-----------------------------------------------------------------------------
//      接線ベクトルをダイアモンドデコードします.
//-----------------------------------------------------------------------------
inline Vector3 DecodeTangentByDiamond(const Vector3& normal, float diamond)
{
    Vector3 t1;
    if (abs(normal.y) > abs(normal.z))
        t1 = Vector3(normal.y, -normal.x, 0.0f);
    else
        t1 = Vector3(normal.z, 0.0f, -normal.x);

    t1 = Vector3::Normalize(t1);
    auto t2 = Vector3::Cross(t1, normal);
    auto dt = DecodeDiamond(diamond);
    return dt.x * t1 + dt.y * t2;
}


//-----------------------------------------------------------------------------
//      Hammersleyサンプルを行います.
//-----------------------------------------------------------------------------
inline Vector2 Hammersley(uint32_t i, uint32_t numSamples)
{
    uint32_t bits = i;
    bits = (bits << 16u) | (bits >> 16u);
    bits = ((bits & 0x55555555u) << 1u) | ((bits & 0xAAAAAAAAu) >> 1u);
    bits = ((bits & 0x33333333u) << 2u) | ((bits & 0xCCCCCCCCu) >> 2u);
    bits = ((bits & 0x0F0F0F0Fu) << 4u) | ((bits & 0xF0F0F0F0u) >> 4u);
    bits = ((bits & 0x00FF00FFu) << 8u) | ((bits & 0xFF00FF00u) >> 8u);
    float result = float(bits) * 2.3283064365386963e-10f; // / 0x100000000

    return Vector2(float(i) / float(numSamples), result);
}

//-----------------------------------------------------------------------------
//      Radical Inverse Function of Sobol.
//-----------------------------------------------------------------------------
inline double Sobol(uint32_t i, uint32_t r)
{
    // [Kollig 2002] Thomas Kollig, Alexander Keller
    // "Efficient Multidimensional Sampling",
    // Eurographics 2002, Vol.21, No.3.
    // Section 7. Appendix: Algorithms.

    for(uint32_t v = 1 << 31; i; i >> 1, v ^= v >> 1)
    {
        if (i & 1)
        { r ^= v; }
    }

    return (double)r / (double)0x100000000LL;
}

//-----------------------------------------------------------------------------
//      Sobolサンプルを行います.
//-----------------------------------------------------------------------------
inline Vector2 Sobol(uint32_t index)
{
    auto x = Sobol(index + 1, 2);
    auto y = Sobol(index + 1, 3);
    return Vector2(float(x), float(y));
}

//-----------------------------------------------------------------------------
//      Radical Inverse Function of Larcher and Pillichshammer
//-----------------------------------------------------------------------------
inline double LarcherPillichshammer(uint32_t i, uint32_t r)
{
    // [Kollig 2002] Thomas Kollig, Alexander Keller
    // "Efficient Multidimensional Sampling",
    // Eurographics 2002, Vol.21, No.3.
    // Section 7. Appendix: Algorithms.

    for(uint32_t v = 1 << 31; i; i >>= 1, v |= v >> 1)
    {
        if (i & 1)
        { r ^= v; }
    }

    return (double)r / (double)0x100000000LL;
}

//-----------------------------------------------------------------------------
//      Larchar-Pillishshammerサンプルを行います.
//-----------------------------------------------------------------------------
inline Vector2 LarcherPillischshammer(uint32_t index)
{
    auto x = LarcherPillichshammer(index + 1, 2);
    auto y = LarcherPillichshammer(index + 1, 3);
    return Vector2(float(x), float(y));
}

//-----------------------------------------------------------------------------
//      視錐台を構成する6平面を求めます.
//-----------------------------------------------------------------------------
inline std::array<Vector4, 6> CalcFrustumPlanes(const Matrix4x4& view, const Matrix4x4& proj)
{
    // Gil Gribb, Klaus Hartmann,
    // "Fast Extraction of Viewing Frustum Planes from the World-View-Projection Matrix"
    // https://www.gamedevs.org/
    auto vp = Matrix4x4::MultiplyTranspose(view, proj);

    std::array<Vector4, 6> planes;

    planes[PLANE_LEFT]   = Vector4::NormalizePlane(vp.row[3] + vp.row[0]);
    planes[PLANE_RIGHT]  = Vector4::NormalizePlane(vp.row[3] - vp.row[0]);
    planes[PLANE_BOTTOM] = Vector4::NormalizePlane(vp.row[3] + vp.row[1]);
    planes[PLANE_TOP]    = Vector4::NormalizePlane(vp.row[3] - vp.row[1]);
    planes[PLANE_NEAR]   = Vector4::NormalizePlane(vp.row[2]);
    planes[PLANE_FAR]    = Vector4::NormalizePlane(vp.row[3] - vp.row[2]);

    return planes;
}

//-----------------------------------------------------------------------------
//      視錐台を構成する6平面を求めます.
//-----------------------------------------------------------------------------
inline std::array<Vector4, 6> CalcFrustumPlanes(const Matrix4x3& view, const Matrix4x4& proj)
{
    auto view44 = Matrix4x4(view);

    // Gil Gribb, Klaus Hartmann,
    // "Fast Extraction of Viewing Frustum Planes from the World-View-Projection Matrix"
    // https://www.gamedevs.org/
    auto vp = Matrix4x4::MultiplyTranspose(view44, proj);

    std::array<Vector4, 6> planes;

    planes[PLANE_LEFT]   = Vector4::NormalizePlane(vp.row[3] + vp.row[0]);
    planes[PLANE_RIGHT]  = Vector4::NormalizePlane(vp.row[3] - vp.row[0]);
    planes[PLANE_BOTTOM] = Vector4::NormalizePlane(vp.row[3] + vp.row[1]);
    planes[PLANE_TOP]    = Vector4::NormalizePlane(vp.row[3] - vp.row[1]);
    planes[PLANE_NEAR]   = Vector4::NormalizePlane(vp.row[2]);
    planes[PLANE_FAR]    = Vector4::NormalizePlane(vp.row[3] - vp.row[2]);

    return planes;
}

//-----------------------------------------------------------------------------
//      交差線を求めます.
//-----------------------------------------------------------------------------
inline void ComputeIntersectionLine(const Vector4& p1, const Vector4& p2, Vector3& orig, Vector3& dir)
{
    auto n1 = Vector3(p1.x, p1.y, p1.z);
    auto n2 = Vector3(p2.x, p2.y, p2.z);
    dir = Vector3::Cross(n1, n2);
    auto divider = Vector3::Dot(dir, dir);
    orig = Vector3::Cross(p1.w * n2 + p2.w * n1, dir) / divider;
}

//-----------------------------------------------------------------------------
//      平面とレイの交差点を求めます.
//-----------------------------------------------------------------------------
inline Vector3 ComputeIntersection(const Vector4& plane, const Vector3& orig, const Vector3& dir)
{
    auto normal = Vector3(plane.x, plane.y, plane.z);
    auto t = (-plane.w - Vector3::Dot(normal, orig)) / Vector3::Dot(normal, dir);
    return orig + dir * t;
}

//-----------------------------------------------------------------------------
//      視錐台の8角を求めます.
//-----------------------------------------------------------------------------
inline std::array<Vector3, 8> GetCorners(const std::array<Vector4, 6>& planes)
{
    std::array<Vector3, 8> corners;

    Vector3 orig, dir;
    ComputeIntersectionLine(planes[0], planes[2], orig, dir);
    corners[0] = ComputeIntersection(planes[4], orig, dir);
    corners[3] = ComputeIntersection(planes[5], orig, dir);
 
    ComputeIntersectionLine(planes[3], planes[0], orig, dir);
    corners[1] = ComputeIntersection(planes[4], orig, dir);
    corners[2] = ComputeIntersection(planes[5], orig, dir);

    ComputeIntersectionLine(planes[2], planes[1], orig, dir);
    corners[4] = ComputeIntersection(planes[4], orig, dir);
    corners[7] = ComputeIntersection(planes[5], orig, dir);

    ComputeIntersectionLine(planes[1], planes[3], orig, dir);
    corners[5] = ComputeIntersection(planes[4], orig, dir);
    corners[6] = ComputeIntersection(planes[5], orig, dir);

    return corners;
}

//-----------------------------------------------------------------------------
//      レイとボックスの交差判定を行います.
//-----------------------------------------------------------------------------
inline bool IntersectRayAABB
(
    const Vector3&  origin,
    const Vector3&  direction,
    const Vector3&  mini,
    const Vector3&  maxi,
    float*          distance
)
{
    auto tmin = 0.0f;
    auto tmax = FLT_MAX;
    const float pos[3] = { origin.x, origin.y, origin.z };
    const float dir[3] = { direction.x, direction.y, direction.z };
    const float minValue[3] = { mini.x, mini.y, mini.z };
    const float maxValue[3] = { maxi.x, maxi.y, maxi.z };

    for (auto i = 0; i < 3; ++i)
    {
        if (IsZero(dir[i]))
        {
            if (pos[i] < minValue[i] || pos[i] > maxValue[i])
            { return false; }

            continue;
        }
        auto inv = 1.0f / dir[i];
        auto t0  = (minValue[i] - pos[i]) * inv;
        auto t1  = (maxValue[i] - pos[i]) * inv;
        if (t0 > t1)
        { 
            auto t = t0;
            t0 = t1;
            t1 = t;
        }

        tmin = Max(tmin, t0);
        tmax = Min(tmax, t1);
        if (tmin > tmax)
        { return false; }
    }
    if (distance) 
    { *distance = tmin; }

    return true;
}

//-----------------------------------------------------------------------------
//      レイとOBBの交差判定を行います.
//-----------------------------------------------------------------------------
inline bool IntersectRayOBB
(
    const Vector3&      origin,
    const Vector3&      direction,
    const Vector3&      center,
    const Vector3&      halfExtent,
    const Quaternion&   orientation,
    float*              distance
)
{
    auto pos = Vector3::InverseRotate(origin - center, orientation);
    auto dir = Vector3::InverseRotate(direction, orientation);
    return IntersectRayAABB(pos, dir, -halfExtent, halfExtent, distance);
}

//-----------------------------------------------------------------------------
//      レイと球の交差判定を行います.
//-----------------------------------------------------------------------------
inline bool IntersectRaySphere
(
    const Vector3&  origin,
    const Vector3&  direction, 
    const Vector3&  center, 
    float           radius,
    float*          distance
)
{
    auto m = origin - center;
    auto a = Vector3::Dot(direction, direction);
    if (IsZero(a))
    { return false; }
    
    auto b = Vector3::Dot(m, direction);
    auto c = Vector3::Dot(m, m) - radius * radius;
    auto discriminant = b * b - a * c;
    if (discriminant < 0.0f) 
    { return false; }

    auto root = sqrtf(discriminant);
    auto t = (-b - root) / a;

    if (t < 0.0f)
    { t = (-b + root) / a; }

    if (t < 0.0f)
    { return false; }

    if (distance)
    { *distance = t; }
    
    return true;
}

//-----------------------------------------------------------------------------
//      レイと平面の交差判定を行います.
//-----------------------------------------------------------------------------
inline bool IntersectRayPlane
(
    const Vector3& origin,
    const Vector3& direction,
    const Vector4& plane,
    float* distance
)
{
    auto denominator = Vector3::Dot(Vector3(plane.x, plane.y, plane.z), direction);
    if (IsZero(denominator))
    { return false; }

    auto t = -(Vector3::Dot(Vector3(plane.x, plane.y, plane.z), origin) + plane.w) / denominator;
    if (t < 0.0f) 
    { return false; }

    if (distance)
    { *distance = t; }

    return true;
}

//-----------------------------------------------------------------------------
//      レイとポリゴンの交差判定を行います.
//-----------------------------------------------------------------------------
inline bool IntersectRayPolygon
(
    const Vector3& origin,
    const Vector3& direction,
    const Vector3& p0,
    const Vector3& p1,
    const Vector3& p2,
    float*         distance
)
{
    auto edge1 = p1 - p0;
    auto edge2 = p2 - p0;
    auto h = Vector3::Cross(direction, edge2);
    auto a = Vector3::Dot(edge1, h);
    if (IsZero(a)) 
    { return false; }

    auto f = 1.0f / a;
    auto s = origin - p0;
    auto u = f * Vector3::Dot(s, h);
    if (u < 0.0f || u > 1.0f) 
    { return false; }

    auto q = Vector3::Cross(s, edge1);
    auto v = f * Vector3::Dot(direction, q);
    if (v < 0.0f || u + v > 1.0f) 
    { return false; }

    auto t = f * Vector3::Dot(edge2, q);
    if (t < 0.0f)
    { return false; }

    if (distance)
    { *distance = t; }

    return true;
}

//-----------------------------------------------------------------------------
//      重心座標を求めます.
//-----------------------------------------------------------------------------
inline Vector2 CalcBarycentric
(
    const Vector3& a,   // vertex0
    const Vector3& b,   // vertex1
    const Vector3& c,   // vertex2
    const Vector3& p    // point.
)
{
    // [Ericson 2005] Christer Ericson,
    // "ゲームプログラミングのためのリアルタイム衝突判定",
    // 株式会社ボーンデジタル, pp.46-48, 2005.

    auto v0 = b - a;
    auto v1 = c - a;
    auto v2 = p - a;

    auto d00 = Vector3::Dot(v0, v0);
    auto d01 = Vector3::Dot(v0, v1);
    auto d11 = Vector3::Dot(v1, v1);
    auto d20 = Vector3::Dot(v2, v0);
    auto d21 = Vector3::Dot(v2, v1);

    auto denom = d00 * d11 - d01 * d01;

    Vector2 result;
    result.x = (d11 * d20 - d01 * d21) / denom;
    result.y = (d00 * d21 - d01 * d20) / denom;
    return result;
}

//-----------------------------------------------------------------------------
//      uv 色度図座標から xy 色度図座標を求めます.
//-----------------------------------------------------------------------------
inline Vector2 ColorCoord_uv_from_xy(float x, float y)
{
    return Vector2(
        (4.0f * x) / (-2.0f * x + 12.0f * y + 3.0f),
        (6.0f * y) / (-2.0f * x + 12.0f * y + 3.0f));
}

//-----------------------------------------------------------------------------
//      xy 色度図座標から uv 色度図座標を求めます.
//-----------------------------------------------------------------------------
inline Vector2 ColorCoord_xy_from_uv(float u, float v)
{
    return Vector2(
        (3.0f * u) / (2.0f * u - 8.0f * v + 4.0f),
        (2.0f * v) / (2.0f * u - 8.0f * v + 4.0f));
}

//-----------------------------------------------------------------------------
//      相関色温度から xy 色度図の座標を求めます.
//-----------------------------------------------------------------------------
inline Vector2 CCT_To_xy(float T)
{
    // https://en.wikipedia.org/wiki/Planckian_locus#Approximation
    // [Kang 2002] B.Kang, et.al., "Design of Advanced Color Temperature Control System for HDTV Applications", 2002.
    float invT  = 1.0f / T;
    float invT2 = invT * invT;
    float invT3 = invT * invT2;

    float x, y;

    if (T < 4000.0f)
        x = -0.2661239e9f * invT3 - 0.2343580e6f * invT2 + 0.8776956e3f * invT + 0.179910f;
    else
        x = -3.0258469e9f * invT3 + 2.1070379e6f * invT2 + 0.2226347e3f * invT + 0.240390f;

    float x2 = x * x;
    float x3 = x * x2;
 
    if (T < 2222.0f)
        y = -1.1063814f * x3 - 1.34811020f * x2 + 2.1855583f  * x - 0.20219683f;
    else if (T < 4000.0f)
        y = -0.9549476f * x3 - 1.37418593f * x2 + 2.09137015f * x - 0.16748867f;
    else
        y =  3.0817580f * x3 - 5.87338670f * x2 + 3.75112997f * x - 0.37001483f;

    return Vector2(x, y);
}

//-----------------------------------------------------------------------------
//      相関色温度から CIE 1931 XYZ 表色系の値を求めます.
//-----------------------------------------------------------------------------
inline Vector3 CCT_To_XYZ(float T, float Y)
{
    const auto coord = CCT_To_xy(T);
    const auto X = Y * (coord.x / coord.y);
    const auto Z = Y * ((1.0f - coord.x - coord.y) / coord.y);
    return Vector3(X, Y, Z);
}

//-----------------------------------------------------------------------------
//      相関色温度から ITU-R. BT.601 のRGB値を求めます.
//-----------------------------------------------------------------------------
inline Vector3 CCT_To_BT601(float T, float Y)
{
    const auto XYZ = CCT_To_XYZ(T, Y);
    return Vector3::TransformNormal(XYZ, Matrix4x4::CreateXYZToBT601());
}

//-----------------------------------------------------------------------------
//      相関色温度から ITU-R. BT.709 のRGB値を求めます.
//-----------------------------------------------------------------------------
inline Vector3 CCT_To_BT709(float T, float Y)
{
    const auto XYZ = CCT_To_XYZ(T, Y);
    return Vector3::TransformNormal(XYZ, Matrix4x4::CreateXYZToBT709());
}

//-----------------------------------------------------------------------------
//      相関色温度から ITU-R. BT.2020 のRGBを求めます.
//-----------------------------------------------------------------------------
inline Vector3 CCT_To_BT2020(float T, float Y)
{
    const auto XYZ = CCT_To_XYZ(T, Y);
    return Vector3::TransformNormal(XYZ, Matrix4x4::CreateXYZToBT2020());
}

//-----------------------------------------------------------------------------
//      リニアからsRGBへの変換.
//-----------------------------------------------------------------------------
inline Vector3 LinearToSRGB(const Vector3& value)
{
    Vector3 result;
    result.x = (value.x < 0.0031308f) ? 12.92f * value.x : 1.055f * powf(fabs(value.x), 1.0f / 2.4f) - 0.055f;
    result.y = (value.y < 0.0031308f) ? 12.92f * value.y : 1.055f * powf(fabs(value.y), 1.0f / 2.4f) - 0.055f;
    result.z = (value.z < 0.0031308f) ? 12.92f * value.z : 1.055f * powf(fabs(value.z), 1.0f / 2.4f) - 0.055f;
    return result;
}

//-----------------------------------------------------------------------------
//      リニアからsRGBへの変換.
//-----------------------------------------------------------------------------
inline Vector4 LinearToSRGB(const Vector4& value)
{
    Vector4 result;
    result.x = (value.x < 0.0031308f) ? 12.92f * value.x : 1.055f * powf(fabs(value.x), 1.0f / 2.4f) - 0.055f;
    result.y = (value.y < 0.0031308f) ? 12.92f * value.y : 1.055f * powf(fabs(value.y), 1.0f / 2.4f) - 0.055f;
    result.z = (value.z < 0.0031308f) ? 12.92f * value.z : 1.055f * powf(fabs(value.z), 1.0f / 2.4f) - 0.055f;
    result.w = value.w;
    return result;
}

//-----------------------------------------------------------------------------
//      sRGBからリニアへの変換.
//-----------------------------------------------------------------------------
inline Vector3 SRGBToLinear(const Vector3& value)
{
    Vector3 result;
    result.x = (value.x < 0.04045f) ? value.x / 12.92f : powf((fabs(value.x) + 0.055f) / 1.055f, 2.4f);
    result.y = (value.y < 0.04045f) ? value.y / 12.92f : powf((fabs(value.y) + 0.055f) / 1.055f, 2.4f);
    result.z = (value.z < 0.04045f) ? value.z / 12.92f : powf((fabs(value.z) + 0.055f) / 1.055f, 2.4f);
    return result;
}

//-----------------------------------------------------------------------------
//      sRGBからリニアへの変換.
//-----------------------------------------------------------------------------
inline Vector4 SRGBToLinear(const Vector4& value)
{
    Vector4 result;
    result.x = (value.x < 0.04045f) ? value.x / 12.92f : powf((fabs(value.x) + 0.055f) / 1.055f, 2.4f);
    result.y = (value.y < 0.04045f) ? value.y / 12.92f : powf((fabs(value.y) + 0.055f) / 1.055f, 2.4f);
    result.z = (value.z < 0.04045f) ? value.z / 12.92f : powf((fabs(value.z) + 0.055f) / 1.055f, 2.4f);
    result.w = value.w;
    return result;
}

//-----------------------------------------------------------------------------
//      ITU-R BT.601での輝度値を求めます.
//-----------------------------------------------------------------------------
inline float LuminanceBT601(const Vector3& value)
{ return Vector3::Dot(value, Vector3(0.299f, 0.587f, 0.114f)); }

//-----------------------------------------------------------------------------
//      ITU-R BT.709での輝度値を求めます.
//-----------------------------------------------------------------------------
inline float LuminanceBT709(const Vector3& value)
{ return Vector3::Dot(value, Vector3(0.2126f, 0.7152f, 0.0722f)); }

//-----------------------------------------------------------------------------
//      ITU-R BT.2020での輝度値を求めます.
//-----------------------------------------------------------------------------
inline float LuminanceBT2020(const Vector3& value)
{ return Vector3::Dot(value, Vector3(0.2627f, 0.6780f, 0.0593f)); }

//-----------------------------------------------------------------------------
//      円錐の立体角を求めます.
//-----------------------------------------------------------------------------
inline float ConeSolidAngle(float outerConeHalfAngle)
{
    const auto cosTheta = cosf(outerConeHalfAngle);
    return F_2PI * (1.0f - cosTheta);
}

//-----------------------------------------------------------------------------
//      カンデラからルクスに変換します.
//-----------------------------------------------------------------------------
inline float CandelaToLux(float cd, float distance, float cosIncidentAngle)
{
    assert(distance > 0.0f);
    return (cd * cosIncidentAngle) / (distance * distance);
}

//-----------------------------------------------------------------------------
//      ルクスからカンデラに変換します.
//-----------------------------------------------------------------------------
inline float LuxToCandela(float lux, float distance, float cosIncidentAngle)
{
    assert(distance > 0.0f);
    assert(cosIncidentAngle > 0.0f);
    return (lux * distance * distance) / cosIncidentAngle;
}

//-----------------------------------------------------------------------------
//      カンデラからルーメンに変換します.
//-----------------------------------------------------------------------------
inline float CandelaToLumen(float cd, float solidAngle)
{ return cd * solidAngle; }

//-----------------------------------------------------------------------------
//      ルーメンからカンデラに変換します.
//-----------------------------------------------------------------------------
inline float LumenToCandela(float lm, float solidAngle)
{
    assert(solidAngle > 0.0f);
    return lm / solidAngle;
}

//-----------------------------------------------------------------------------
//      ルクスからルーメンに変換します.
//-----------------------------------------------------------------------------
inline float LuxToLumen(float lux, float distance, float cosAngle)
{
    auto cd = LuxToCandela(lux, distance, cosAngle);
    auto omega = F_2PI * (1.0f - cosAngle);
    return CandelaToLumen(cd, omega);
}

//-----------------------------------------------------------------------------
//      ルーメンからルクスに変換します.
//-----------------------------------------------------------------------------
inline float LumenToLux(float lm, float distance, float cosAngle)
{
    auto omega = F_2PI * (1.0f - cosAngle);
    auto cd = LumenToCandela(lm, omega);
    return CandelaToLux(cd, distance, cosAngle);
}

//-----------------------------------------------------------------------------
//      ポイントライトをカンデラからルーメンに変換します.
//-----------------------------------------------------------------------------
inline float PointCandelaToLumen(float cd)
{
    // ConeSolidAngle() に 2π を渡し, CandelaToLumen() を呼んだ結果と同じ.
    return cd * 4.0f * F_PI;
}

//-----------------------------------------------------------------------------
//      ポイントライトをルーメンからカンデラに変換します.
//-----------------------------------------------------------------------------
inline float PointLumenToCandela(float lm)
{
    // ConeSolidAngle() に 2π を渡し, LumenToCandela() を呼んだ結果と同じ.
    return lm / (4.0f * F_PI);
}

//-----------------------------------------------------------------------------
//      スポットライトをカンデラからルーメンに変換します.
//-----------------------------------------------------------------------------
inline float SpotCandelaToLumen(float cd, float outerConeHalfAngle)
{
    auto omega = ConeSolidAngle(outerConeHalfAngle);
    return CandelaToLumen(cd, omega);
}

//-----------------------------------------------------------------------------
//      スポットライトをルーメンからカンデラに変換します.
//-----------------------------------------------------------------------------
inline float SpotLumenToCandela(float lm, float outerConeHalfAngle)
{
    auto omega = ConeSolidAngle(outerConeHalfAngle);
    return LumenToCandela(lm, omega);
}


///////////////////////////////////////////////////////////////////////////////
// Unorm2 structure
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Unorm2::Unorm2(uint8_t nx, uint8_t ny)
: x(nx)
, y(ny)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Unorm2::Unorm2(float nx, float ny)
: x(uint8_t(asdx::Saturate(nx) * 255.0f))
, y(uint8_t(asdx::Saturate(ny) * 255.0f))
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Unorm2::Unorm2(const Vector2& value)
: x(uint8_t(asdx::Saturate(value.x) * 255.0f))
, y(uint8_t(asdx::Saturate(value.y) * 255.0f))
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      Vector2型に変換します.
//-----------------------------------------------------------------------------
inline Vector2 Unorm2::ToVector2() const
{
    return Vector2(
        asdx::Saturate(x / 255.0f),
        asdx::Saturate(y / 255.0f));
}


///////////////////////////////////////////////////////////////////////////////
// Unorm3 structure
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Unorm3::Unorm3(uint8_t nx, uint8_t ny, uint8_t nz)
: x(nx)
, y(ny)
, z(nz)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Unorm3::Unorm3(float nx, float ny, float nz)
: x(uint8_t(asdx::Saturate(nx) * 255.0f))
, y(uint8_t(asdx::Saturate(ny) * 255.0f))
, z(uint8_t(asdx::Saturate(nz) * 255.0f))
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Unorm3::Unorm3(const Vector3& value)
: x(uint8_t(asdx::Saturate(value.x) * 255.0f))
, y(uint8_t(asdx::Saturate(value.y) * 255.0f))
, z(uint8_t(asdx::Saturate(value.z) * 255.0f))
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      Vector3型に変換します.
//-----------------------------------------------------------------------------
inline Vector3 Unorm3::ToVector3() const
{
    return Vector3(
        asdx::Saturate(x / 255.0f),
        asdx::Saturate(y / 255.0f),
        asdx::Saturate(z / 255.0f));
}

//-----------------------------------------------------------------------------
//      Unorm3に変換します.
//-----------------------------------------------------------------------------
inline Unorm3 Unorm3::FromRGB(uint32_t value)
{
    uint8_t r = (value >> 16) & 0xff;
    uint8_t g = (value >>  8) & 0xff;
    uint8_t b = (value & 0xff);
    return Unorm3(r, g, b);
}

//-----------------------------------------------------------------------------
//      Unorm3に変換します.
//-----------------------------------------------------------------------------
inline Unorm3 Unorm3::FromBGR(uint32_t value)
{
    uint8_t b = (value >> 16) & 0xff;
    uint8_t g = (value >>  8) & 0xff;
    uint8_t r = (value & 0xff);
    return Unorm3(r, g, b);
}


///////////////////////////////////////////////////////////////////////////////
// Unorm4 structure
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Unorm4::Unorm4(uint8_t nx, uint8_t ny, uint8_t nz, uint8_t nw)
: x(nx)
, y(ny)
, z(nz)
, w(nw)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Unorm4::Unorm4(float nx, float ny, float nz, float nw)
: x(uint8_t(asdx::Saturate(nx) * 255.0f))
, y(uint8_t(asdx::Saturate(ny) * 255.0f))
, z(uint8_t(asdx::Saturate(nz) * 255.0f))
, w(uint8_t(asdx::Saturate(nw) * 255.0f))
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
inline constexpr Unorm4::Unorm4(const Vector4& value)
: x(uint8_t(asdx::Saturate(value.x) * 255.0f))
, y(uint8_t(asdx::Saturate(value.y) * 255.0f))
, z(uint8_t(asdx::Saturate(value.z) * 255.0f))
, w(uint8_t(asdx::Saturate(value.w) * 255.0f))
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//     Vector4型に変換します.
//-----------------------------------------------------------------------------
inline Vector4 Unorm4::ToVector4() const
{
    return Vector4(
        asdx::Saturate(x / 255.0f),
        asdx::Saturate(y / 255.0f),
        asdx::Saturate(z / 255.0f),
        asdx::Saturate(w / 255.0f));
}

//-----------------------------------------------------------------------------
//      Unorm4に変換します.
//-----------------------------------------------------------------------------
inline Unorm4 Unorm4::FromRGBA(uint32_t value)
{
    uint8_t r = (value >> 24) & 0xff;
    uint8_t g = (value >> 16) & 0xff;
    uint8_t b = (value >>  8) & 0xff;
    uint8_t a = (value & 0xff);
    return Unorm4(r, g, b, a);
}

//-----------------------------------------------------------------------------
//      Unorm4に変換します.
//-----------------------------------------------------------------------------
inline Unorm4 Unorm4::FromARGB(uint32_t value)
{
    uint8_t a = (value >> 24) & 0xff;
    uint8_t r = (value >> 16) & 0xff;
    uint8_t g = (value >>  8) & 0xff;
    uint8_t b = (value & 0xff);
    return Unorm4(r, g, b, a);
}

//-----------------------------------------------------------------------------
//      Unorm4に変換します.
//-----------------------------------------------------------------------------
inline Unorm4 Unorm4::FromBGRA(uint32_t value)
{
    uint8_t b = (value >> 24) & 0xff;
    uint8_t g = (value >> 16) & 0xff;
    uint8_t r = (value >>  8) & 0xff;
    uint8_t a = (value & 0xff);
    return Unorm4(r, g, b, a);
}

//-----------------------------------------------------------------------------
//      Unorm4に変換します.
//-----------------------------------------------------------------------------
inline Unorm4 Unorm4::FromABGR(uint32_t value)
{
    uint8_t a = (value >> 24) & 0xff;
    uint8_t b = (value >> 16) & 0xff;
    uint8_t g = (value >>  8) & 0xff;
    uint8_t r = (value & 0xff);
    return Unorm4(r, g, b, a);
}

} // namespace asdx

