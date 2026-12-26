//-----------------------------------------------------------------------------
// File : asdxSwizzle.h
// Desc : Swizzle Pattern.
// Copyright(c) Project Asura. All right reserved.
//-----------------------------------------------------------------------------
#pragma once


namespace asdx {

///////////////////////////////////////////////////////////////////////////////
// Swizzle2 class
///////////////////////////////////////////////////////////////////////////////
template<typename V, typename E, size_t i0, size_t i1>
class Swizzle2
{
    //=========================================================================
    // list of friend classes and methods.
    //=========================================================================
    /* NOTHING */

public:
    //=========================================================================
    // public variables.
    //=========================================================================
    /* NOTHING */

    //=========================================================================
    // public methods.
    //=========================================================================

    //-------------------------------------------------------------------------
    //! @brief      コンストラクタです.
    //-------------------------------------------------------------------------
    Swizzle2() = default;

    //-------------------------------------------------------------------------
    //! @brief      デストラクタです.
    //-------------------------------------------------------------------------
    ~Swizzle2() = default;

    //-------------------------------------------------------------------------
    //! @brief      ベクトル型へのキャスト演算子です.
    //-------------------------------------------------------------------------
    operator V() const
    {
        const E* lhs = reinterpret_cast<const E*>(this);
        return V(lhs[i0], lhs[i1]);
    }

    //-------------------------------------------------------------------------
    //! @brief      任意のベクトル型へのキャスト演算子です.
    //-------------------------------------------------------------------------
    template<typename T>
    operator T() const
    {
        const E* lhs = reinterpret_cast<const E*>(this);
        return T(lhs[i0], lhs[i1]);
    }

    //-------------------------------------------------------------------------
    //! @brief      代入演算子です.
    //-------------------------------------------------------------------------
    V operator = (const V& value)
    {
        const E* rhs = reinterpret_cast<const E*>(&value);
        E* lhs = reinterpret_cast<E*>(this);

        lhs[i0] = rhs[0];
        lhs[i1] = rhs[1];

        return V(lhs[i0], lhs[i1]);
    }

    //-------------------------------------------------------------------------
    //! @brief      等価比較演算子です.
    //-------------------------------------------------------------------------
    bool operator == (const V& value) const
    {
        const E* rhs = reinterpret_cast<const E*>(&value);
        const E* lhs = reinterpret_cast<E*>(this);

        return (lhs[i0] == rhs[0])
            && (lhs[i1] == rhs[1]);
    }

    //-------------------------------------------------------------------------
    //! @brief      非等価比較演算子です.
    //-------------------------------------------------------------------------
    bool operator != (const V& value) const
    {
        const E* rhs = reinterpret_cast<const E*>(&value);
        const E* lhs = reinterpret_cast<E*>(this);

        return (lhs[i0] != rhs[0])
            || (lhs[i1] != rhs[1]);
    }
};

///////////////////////////////////////////////////////////////////////////////
// Swizzle3 class
///////////////////////////////////////////////////////////////////////////////
template<typename V, typename E, size_t i0, size_t i1, size_t i2>
class Swizzle3
{
    //=========================================================================
    // list of friend classes and methods.
    //=========================================================================]
    /* NOTHING */

public:
    //=========================================================================
    // public variables.
    //=========================================================================
    /* NOTHING */

    //=========================================================================
    // public methods.
    //=========================================================================

    //-------------------------------------------------------------------------
    //! @brief      コンストラクタです.
    //-------------------------------------------------------------------------
    Swizzle3() = default;

    //-------------------------------------------------------------------------
    //! @brief      デストラクタです.
    //-------------------------------------------------------------------------
    ~Swizzle3() = default;

    //-------------------------------------------------------------------------
    //! @brief      ベクトル型へのキャスト演算子です.
    //-------------------------------------------------------------------------
    operator V() const
    {
        const E* lhs = reinterpret_cast<const E*>(this);
        return V(lhs[i0], lhs[i1], lhs[i2]);
    }

    //-------------------------------------------------------------------------
    //! @brief      任意のベクトル型へのキャスト演算子です.
    //-------------------------------------------------------------------------
    template<typename T>
    operator T() const
    {
        const E* lhs = reinterpret_cast<const E*>(this);
        return T(lhs[i0], lhs[i1], lhs[i2]);
    }

    //-------------------------------------------------------------------------
    //! @brief      代入演算子です.
    //-------------------------------------------------------------------------
    V operator = (const V& value)
    {
        const E* rhs = reinterpret_cast<const E*>(&value);
        E* lhs = reinterpret_cast<E*>(this);

        lhs[i0] = rhs[0];
        lhs[i1] = rhs[1];
        lhs[i2] = rhs[2];

        return V(lhs[i0], lhs[i1], lhs[i2]);
    }

    //-------------------------------------------------------------------------
    //! @brief      等価比較演算子です.
    //-------------------------------------------------------------------------
    bool operator == (const V& value) const
    {
        const E* rhs = reinterpret_cast<const E*>(&value);
        const E* lhs = reinterpret_cast<E*>(this);

        return (lhs[i0] == rhs[0])
            && (lhs[i1] == rhs[1])
            && (lhs[i2] == rhs[2]);
    }

    //-------------------------------------------------------------------------
    //! @brief      非等価比較演算子です.
    //-------------------------------------------------------------------------
    bool operator != (const V& value) const
    {
        const E* rhs = reinterpret_cast<const E*>(&value);
        const E* lhs = reinterpret_cast<E*>(this);

        return (lhs[i0] != rhs[0])
            || (lhs[i1] != rhs[1])
            || (lhs[i2] != rhs[2]);
    }
};

///////////////////////////////////////////////////////////////////////////////
// Swizzle4 class
///////////////////////////////////////////////////////////////////////////////
template<typename V, typename E, size_t i0, size_t i1, size_t i2, size_t i3>
class Swizzle4
{
    //=========================================================================
    // list of friend classses and methods.
    //=========================================================================
    /* NOTHING */

public:
    //=========================================================================
    // public variables.
    //=========================================================================
    /* NOTHING */

    //=========================================================================
    // public methods.
    //=========================================================================

    //-------------------------------------------------------------------------
    //! @brief      コンストラクタです.
    //-------------------------------------------------------------------------
    Swizzle4() = default;

    //-------------------------------------------------------------------------
    //! @brief      デストラクタです.
    //-------------------------------------------------------------------------
    ~Swizzle4() = default;

    //-------------------------------------------------------------------------
    //! @brief      ベクトル型へのキャスト演算子です.
    //-------------------------------------------------------------------------
    operator V() const
    {
        const E* lhs = reinterpret_cast<const E*>(this);
        return V(lhs[i0], lhs[i1], lhs[i2], lhs[i3]);
    }

    //-------------------------------------------------------------------------
    //! @brief      任意のベクトル型へのキャスト演算子です.
    //-------------------------------------------------------------------------
    template<typename T>
    operator T() const
    {
        const E* lhs = reinterpret_cast<const E*>(this);
        return T(lhs[i0], lhs[i1], lhs[i2], lhs[i3]);
    }

    //-------------------------------------------------------------------------
    //! @brief      代入演算子です.
    //-------------------------------------------------------------------------
    V operator = (const V& value)
    {
        const E* rhs = reinterpret_cast<const E*>(&value);
        E* lhs = reinterpret_cast<E*>(this);

        lhs[i0] = rhs[0];
        lhs[i1] = rhs[1];
        lhs[i2] = rhs[2];
        lhs[i3] = rhs[3];

        return V(lhs[i0], lhs[i1], lhs[i2], lhs[i3]);
    }

    //-------------------------------------------------------------------------
    //! @brief      等価比較演算子です.
    //-------------------------------------------------------------------------
    bool operator == (const V& value) const
    {
        const E* rhs = reinterpret_cast<const E*>(&value);
        const E* lhs = reinterpret_cast<E*>(this);

        return (lhs[i0] == rhs[0])
            && (lhs[i1] == rhs[1])
            && (lhs[i2] == rhs[2])
            && (lhs[i3] == rhs[3]);
    }

    //-------------------------------------------------------------------------
    //! @brief      非等価比較演算子です.
    //-------------------------------------------------------------------------
    bool operator != (const V& value) const
    {
        const E* rhs = reinterpret_cast<const E*>(&value);
        const E* lhs = reinterpret_cast<E*>(this);

        return (lhs[i0] != rhs[0])
            || (lhs[i1] != rhs[1])
            || (lhs[i2] != rhs[2])
            || (lhs[i3] != rhs[3]);
    }
};

} // namespace asdx


#define ASDX_SWIZZLE_MEMBER2(V, E, X, Y, NAME)          asdx::Swizzle2<V, E, X, Y>       NAME;
#define ASDX_SWIZZLE_MEMBER3(V, E, X, Y, Z, NAME)       asdx::Swizzle3<V, E, X, Y, Z>    NAME;
#define ASDX_SWIZZLE_MEMBER4(V, E, X, Y, Z, W, NAME)    asdx::Swizzle4<V, E, X, Y, Z, W> NAME;

#define ASDX_DEFINE_SWIZZLE2_FOR_VECTOR2(V, E) \
    ASDX_SWIZZLE_MEMBER2(V, E, 0, 0, xx) \
    ASDX_SWIZZLE_MEMBER2(V, E, 0, 1, xy) \
    ASDX_SWIZZLE_MEMBER2(V, E, 1, 0, yx) \
    ASDX_SWIZZLE_MEMBER2(V, E, 1, 1, yy) \
    ASDX_SWIZZLE_MEMBER2(V, E, 0, 0, rr) \
    ASDX_SWIZZLE_MEMBER2(V, E, 0, 1, rg) \
    ASDX_SWIZZLE_MEMBER2(V, E, 1, 0, gr) \
    ASDX_SWIZZLE_MEMBER2(V, E, 1, 1, gg)

#define ASDX_DEFINE_SWIZZLE2_FOR_VECTOR3(V, E) \
    ASDX_SWIZZLE_MEMBER2(V, E, 0, 0, xx) \
    ASDX_SWIZZLE_MEMBER2(V, E, 0, 1, xy) \
    ASDX_SWIZZLE_MEMBER2(V, E, 0, 2, xz) \
    ASDX_SWIZZLE_MEMBER2(V, E, 1, 0, yx) \
    ASDX_SWIZZLE_MEMBER2(V, E, 1, 1, yy) \
    ASDX_SWIZZLE_MEMBER2(V, E, 1, 2, yz) \
    ASDX_SWIZZLE_MEMBER2(V, E, 2, 0, zx) \
    ASDX_SWIZZLE_MEMBER2(V, E, 2, 1, zy) \
    ASDX_SWIZZLE_MEMBER2(V, E, 2, 2, zz) \
    ASDX_SWIZZLE_MEMBER2(V, E, 0, 0, rr) \
    ASDX_SWIZZLE_MEMBER2(V, E, 0, 1, rg) \
    ASDX_SWIZZLE_MEMBER2(V, E, 0, 2, rb) \
    ASDX_SWIZZLE_MEMBER2(V, E, 1, 0, gr) \
    ASDX_SWIZZLE_MEMBER2(V, E, 1, 1, gg) \
    ASDX_SWIZZLE_MEMBER2(V, E, 1, 2, gb) \
    ASDX_SWIZZLE_MEMBER2(V, E, 2, 0, br) \
    ASDX_SWIZZLE_MEMBER2(V, E, 2, 1, bg) \
    ASDX_SWIZZLE_MEMBER2(V, E, 2, 2, bb)

#define ASDX_DEFINE_SWIZZLE3_FOR_VECTOR3(V, E) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 0, 0, xxx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 0, 1, xxy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 0, 2, xxz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 1, 0, xyx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 1, 1, xyy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 1, 2, xyz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 2, 0, xzx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 2, 1, xzy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 2, 2, xzz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 0, 0, yxx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 0, 1, yxy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 0, 2, yxz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 1, 0, yyx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 1, 1, yyy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 1, 2, yyz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 2, 0, yzx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 2, 1, yzy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 2, 2, yzz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 0, 0, zxx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 0, 1, zxy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 0, 2, zxz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 1, 0, zyx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 1, 1, zyy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 1, 2, zyz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 2, 0, zzx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 2, 1, zzy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 2, 2, zzz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 0, 0, rrr) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 0, 1, rrg) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 0, 2, rrb) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 1, 0, rgr) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 1, 1, rgg) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 1, 2, rgb) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 2, 0, rbr) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 2, 1, rbg) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 2, 2, rbb) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 0, 0, grr) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 0, 1, grg) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 0, 2, grb) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 1, 0, ggr) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 1, 1, ggg) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 1, 2, ggb) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 2, 0, gbr) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 2, 1, gbg) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 2, 2, gbb) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 0, 0, brr) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 0, 1, brg) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 0, 2, brb) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 1, 0, bgr) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 1, 1, bgg) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 1, 2, bgb) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 2, 0, bbr) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 2, 1, bbg) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 2, 2, bbb)

#define ASDX_DEFINE_SWIZZLE2_FOR_VECTOR4(V, E) \
    ASDX_SWIZZLE_MEMBER2(V, E, 0, 0, xx) \
    ASDX_SWIZZLE_MEMBER2(V, E, 0, 1, xy) \
    ASDX_SWIZZLE_MEMBER2(V, E, 0, 2, xz) \
    ASDX_SWIZZLE_MEMBER2(V, E, 0, 3, xw) \
    ASDX_SWIZZLE_MEMBER2(V, E, 1, 0, yx) \
    ASDX_SWIZZLE_MEMBER2(V, E, 1, 1, yy) \
    ASDX_SWIZZLE_MEMBER2(V, E, 1, 2, yz) \
    ASDX_SWIZZLE_MEMBER2(V, E, 1, 3, yw) \
    ASDX_SWIZZLE_MEMBER2(V, E, 2, 0, zx) \
    ASDX_SWIZZLE_MEMBER2(V, E, 2, 1, zy) \
    ASDX_SWIZZLE_MEMBER2(V, E, 2, 2, zz) \
    ASDX_SWIZZLE_MEMBER2(V, E, 2, 3, zw) \
    ASDX_SWIZZLE_MEMBER2(V, E, 3, 0, wx) \
    ASDX_SWIZZLE_MEMBER2(V, E, 3, 1, wy) \
    ASDX_SWIZZLE_MEMBER2(V, E, 3, 2, wz) \
    ASDX_SWIZZLE_MEMBER2(V, E, 3, 3, ww) \
    ASDX_SWIZZLE_MEMBER2(V, E, 0, 0, rr) \
    ASDX_SWIZZLE_MEMBER2(V, E, 0, 1, rg) \
    ASDX_SWIZZLE_MEMBER2(V, E, 0, 2, rb) \
    ASDX_SWIZZLE_MEMBER2(V, E, 0, 3, ra) \
    ASDX_SWIZZLE_MEMBER2(V, E, 1, 0, gr) \
    ASDX_SWIZZLE_MEMBER2(V, E, 1, 1, gg) \
    ASDX_SWIZZLE_MEMBER2(V, E, 1, 2, gb) \
    ASDX_SWIZZLE_MEMBER2(V, E, 1, 3, ga) \
    ASDX_SWIZZLE_MEMBER2(V, E, 2, 0, br) \
    ASDX_SWIZZLE_MEMBER2(V, E, 2, 1, bg) \
    ASDX_SWIZZLE_MEMBER2(V, E, 2, 2, bb) \
    ASDX_SWIZZLE_MEMBER2(V, E, 2, 3, ba) \
    ASDX_SWIZZLE_MEMBER2(V, E, 3, 0, ar) \
    ASDX_SWIZZLE_MEMBER2(V, E, 3, 1, ag) \
    ASDX_SWIZZLE_MEMBER2(V, E, 3, 2, ab) \
    ASDX_SWIZZLE_MEMBER2(V, E, 3, 3, aa)

#define ASDX_DEFINE_SWIZZLE3_FOR_VECTOR4(V, E) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 0, 0, xxx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 0, 1, xxy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 0, 2, xxz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 0, 3, xxw) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 1, 0, xyx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 1, 1, xyy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 1, 2, xyz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 1, 3, xyw) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 2, 0, xzx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 2, 1, xzy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 2, 2, xzz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 2, 3, xzw) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 3, 0, xwx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 3, 1, xwy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 3, 2, xwz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 3, 3, xww) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 0, 0, yxx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 0, 1, yxy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 0, 2, yxz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 0, 3, yxw) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 1, 0, yyx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 1, 1, yyy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 1, 2, yyz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 1, 3, yyw) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 2, 0, yzx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 2, 1, yzy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 2, 2, yzz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 2, 3, yzw) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 3, 0, ywx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 3, 1, ywy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 3, 2, ywz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 3, 3, yww) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 0, 0, zxx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 0, 1, zxy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 0, 2, zxz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 0, 3, zxw) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 1, 0, zyx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 1, 1, zyy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 1, 2, zyz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 1, 3, zyw) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 2, 0, zzx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 2, 1, zzy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 2, 2, zzz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 2, 3, zzw) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 3, 0, zwx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 3, 1, zwy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 3, 2, zwz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 3, 3, zww) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 0, 0, wxx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 0, 1, wxy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 0, 2, wxz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 0, 3, wxw) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 1, 0, wyx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 1, 1, wyy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 1, 2, wyz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 1, 3, wyw) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 2, 0, wzx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 2, 1, wzy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 2, 2, wzz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 2, 3, wzw) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 3, 0, wwx) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 3, 1, wwy) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 3, 2, wwz) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 3, 3, www) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 0, 0, rrr) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 0, 1, rrg) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 0, 2, rrb) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 0, 3, rra) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 1, 0, rgr) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 1, 1, rgg) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 1, 2, rgb) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 1, 3, rga) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 2, 0, rbr) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 2, 1, rbg) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 2, 2, rbb) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 2, 3, rba) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 3, 0, rar) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 3, 1, rag) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 3, 2, rab) \
    ASDX_SWIZZLE_MEMBER3(V, E, 0, 3, 3, raa) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 0, 0, grr) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 0, 1, grg) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 0, 2, grb) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 0, 3, gra) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 1, 0, ggr) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 1, 1, ggg) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 1, 2, ggb) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 1, 3, gga) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 2, 0, gbr) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 2, 1, gbg) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 2, 2, gbb) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 2, 3, gba) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 3, 0, gar) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 3, 1, gag) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 3, 2, gab) \
    ASDX_SWIZZLE_MEMBER3(V, E, 1, 3, 3, gaa) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 0, 0, brr) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 0, 1, brg) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 0, 2, brb) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 0, 3, bra) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 1, 0, bgr) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 1, 1, bgg) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 1, 2, bgb) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 1, 3, bga) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 2, 0, bbr) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 2, 1, bbg) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 2, 2, bbb) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 2, 3, bba) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 3, 0, bar) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 3, 1, bag) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 3, 2, bab) \
    ASDX_SWIZZLE_MEMBER3(V, E, 2, 3, 3, baa) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 0, 0, arr) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 0, 1, arg) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 0, 2, arb) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 0, 3, ara) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 1, 0, agr) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 1, 1, agg) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 1, 2, agb) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 1, 3, aga) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 2, 0, abr) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 2, 1, abg) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 2, 2, abb) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 2, 3, aba) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 3, 0, aar) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 3, 1, aag) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 3, 2, aab) \
    ASDX_SWIZZLE_MEMBER3(V, E, 3, 3, 3, aaa)

#define ASDX_DEFINE_SWIZZLE4_FOR_VECTOR4(V, E) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 0, 0, xxxx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 0, 1, xxxy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 0, 2, xxxz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 0, 3, xxxw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 1, 0, xxyx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 1, 1, xxyy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 1, 2, xxyz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 1, 3, xxyw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 2, 0, xxzx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 2, 1, xxzy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 2, 2, xxzz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 2, 3, xxzw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 3, 0, xxwx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 3, 1, xxwy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 3, 2, xxwz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 3, 3, xxww) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 0, 0, xyxx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 0, 1, xyxy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 0, 2, xyxz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 0, 3, xyxw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 1, 0, xyyx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 1, 1, xyyy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 1, 2, xyyz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 1, 3, xyyw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 2, 0, xyzx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 2, 1, xyzy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 2, 2, xyzz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 2, 3, xyzw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 3, 0, xywx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 3, 1, xywy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 3, 2, xywz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 3, 3, xyww) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 0, 0, xzxx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 0, 1, xzxy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 0, 2, xzxz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 0, 3, xzxw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 1, 0, xzyx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 1, 1, xzyy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 1, 2, xzyz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 1, 3, xzyw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 2, 0, xzzx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 2, 1, xzzy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 2, 2, xzzz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 2, 3, xzzw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 3, 0, xzwx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 3, 1, xzwy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 3, 2, xzwz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 3, 3, xzww) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 0, 0, xwxx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 0, 1, xwxy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 0, 2, xwxz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 0, 3, xwxw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 1, 0, xwyx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 1, 1, xwyy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 1, 2, xwyz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 1, 3, xwyw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 2, 0, xwzx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 2, 1, xwzy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 2, 2, xwzz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 2, 3, xwzw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 3, 0, xwwx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 3, 1, xwwy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 3, 2, xwwz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 3, 3, xwww) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 0, 0, yxxx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 0, 1, yxxy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 0, 2, yxxz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 0, 3, yxxw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 1, 0, yxyx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 1, 1, yxyy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 1, 2, yxyz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 1, 3, yxyw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 2, 0, yxzx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 2, 1, yxzy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 2, 2, yxzz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 2, 3, yxzw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 3, 0, yxwx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 3, 1, yxwy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 3, 2, yxwz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 3, 3, yxww) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 0, 0, yyxx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 0, 1, yyxy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 0, 2, yyxz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 0, 3, yyxw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 1, 0, yyyx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 1, 1, yyyy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 1, 2, yyyz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 1, 3, yyyw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 2, 0, yyzx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 2, 1, yyzy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 2, 2, yyzz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 2, 3, yyzw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 3, 0, yywx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 3, 1, yywy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 3, 2, yywz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 3, 3, yyww) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 0, 0, yzxx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 0, 1, yzxy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 0, 2, yzxz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 0, 3, yzxw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 1, 0, yzyx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 1, 1, yzyy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 1, 2, yzyz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 1, 3, yzyw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 2, 0, yzzx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 2, 1, yzzy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 2, 2, yzzz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 2, 3, yzzw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 3, 0, yzwx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 3, 1, yzwy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 3, 2, yzwz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 3, 3, yzww) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 0, 0, ywxx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 0, 1, ywxy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 0, 2, ywxz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 0, 3, ywxw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 1, 0, ywyx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 1, 1, ywyy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 1, 2, ywyz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 1, 3, ywyw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 2, 0, ywzx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 2, 1, ywzy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 2, 2, ywzz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 2, 3, ywzw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 3, 0, ywwx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 3, 1, ywwy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 3, 2, ywwz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 3, 3, ywww) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 0, 0, zxxx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 0, 1, zxxy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 0, 2, zxxz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 0, 3, zxxw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 1, 0, zxyx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 1, 1, zxyy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 1, 2, zxyz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 1, 3, zxyw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 2, 0, zxzx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 2, 1, zxzy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 2, 2, zxzz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 2, 3, zxzw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 3, 0, zxwx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 3, 1, zxwy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 3, 2, zxwz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 3, 3, zxww) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 0, 0, zyxx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 0, 1, zyxy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 0, 2, zyxz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 0, 3, zyxw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 1, 0, zyyx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 1, 1, zyyy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 1, 2, zyyz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 1, 3, zyyw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 2, 0, zyzx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 2, 1, zyzy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 2, 2, zyzz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 2, 3, zyzw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 3, 0, zywx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 3, 1, zywy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 3, 2, zywz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 3, 3, zyww) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 0, 0, zzxx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 0, 1, zzxy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 0, 2, zzxz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 0, 3, zzxw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 1, 0, zzyx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 1, 1, zzyy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 1, 2, zzyz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 1, 3, zzyw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 2, 0, zzzx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 2, 1, zzzy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 2, 2, zzzz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 2, 3, zzzw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 3, 0, zzwx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 3, 1, zzwy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 3, 2, zzwz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 3, 3, zzww) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 0, 0, zwxx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 0, 1, zwxy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 0, 2, zwxz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 0, 3, zwxw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 1, 0, zwyx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 1, 1, zwyy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 1, 2, zwyz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 1, 3, zwyw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 2, 0, zwzx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 2, 1, zwzy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 2, 2, zwzz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 2, 3, zwzw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 3, 0, zwwx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 3, 1, zwwy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 3, 2, zwwz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 3, 3, zwww) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 0, 0, wxxx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 0, 1, wxxy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 0, 2, wxxz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 0, 3, wxxw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 1, 0, wxyx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 1, 1, wxyy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 1, 2, wxyz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 1, 3, wxyw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 2, 0, wxzx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 2, 1, wxzy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 2, 2, wxzz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 2, 3, wxzw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 3, 0, wxwx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 3, 1, wxwy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 3, 2, wxwz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 3, 3, wxww) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 0, 0, wyxx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 0, 1, wyxy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 0, 2, wyxz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 0, 3, wyxw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 1, 0, wyyx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 1, 1, wyyy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 1, 2, wyyz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 1, 3, wyyw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 2, 0, wyzx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 2, 1, wyzy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 2, 2, wyzz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 2, 3, wyzw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 3, 0, wywx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 3, 1, wywy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 3, 2, wywz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 3, 3, wyww) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 0, 0, wzxx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 0, 1, wzxy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 0, 2, wzxz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 0, 3, wzxw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 1, 0, wzyx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 1, 1, wzyy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 1, 2, wzyz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 1, 3, wzyw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 2, 0, wzzx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 2, 1, wzzy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 2, 2, wzzz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 2, 3, wzzw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 3, 0, wzwx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 3, 1, wzwy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 3, 2, wzwz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 3, 3, wzww) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 0, 0, wwxx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 0, 1, wwxy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 0, 2, wwxz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 0, 3, wwxw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 1, 0, wwyx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 1, 1, wwyy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 1, 2, wwyz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 1, 3, wwyw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 2, 0, wwzx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 2, 1, wwzy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 2, 2, wwzz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 2, 3, wwzw) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 3, 0, wwwx) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 3, 1, wwwy) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 3, 2, wwwz) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 3, 3, wwww) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 0, 0, rrrr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 0, 1, rrrg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 0, 2, rrrb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 0, 3, rrra) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 1, 0, rrgr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 1, 1, rrgg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 1, 2, rrgb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 1, 3, rrga) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 2, 0, rrbr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 2, 1, rrbg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 2, 2, rrbb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 2, 3, rrba) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 3, 0, rrar) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 3, 1, rrag) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 3, 2, rrab) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 0, 3, 3, rraa) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 0, 0, rgrr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 0, 1, rgrg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 0, 2, rgrb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 0, 3, rgra) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 1, 0, rggr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 1, 1, rggg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 1, 2, rggb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 1, 3, rgga) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 2, 0, rgbr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 2, 1, rgbg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 2, 2, rgbb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 2, 3, rgba) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 3, 0, rgar) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 3, 1, rgag) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 3, 2, rgab) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 1, 3, 3, rgaa) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 0, 0, rbrr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 0, 1, rbrg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 0, 2, rbrb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 0, 3, rbra) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 1, 0, rbgr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 1, 1, rbgg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 1, 2, rbgb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 1, 3, rbga) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 2, 0, rbbr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 2, 1, rbbg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 2, 2, rbbb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 2, 3, rbba) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 3, 0, rbar) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 3, 1, rbag) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 3, 2, rbab) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 2, 3, 3, rbaa) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 0, 0, rarr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 0, 1, rarg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 0, 2, rarb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 0, 3, rara) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 1, 0, ragr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 1, 1, ragg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 1, 2, ragb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 1, 3, raga) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 2, 0, rabr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 2, 1, rabg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 2, 2, rabb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 2, 3, raba) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 3, 0, raar) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 3, 1, raag) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 3, 2, raab) \
    ASDX_SWIZZLE_MEMBER4(V, E, 0, 3, 3, 3, raaa) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 0, 0, grrr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 0, 1, grrg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 0, 2, grrb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 0, 3, grra) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 1, 0, grgr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 1, 1, grgg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 1, 2, grgb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 1, 3, grga) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 2, 0, grbr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 2, 1, grbg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 2, 2, grbb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 2, 3, grba) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 3, 0, grar) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 3, 1, grag) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 3, 2, grab) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 0, 3, 3, graa) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 0, 0, ggrr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 0, 1, ggrg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 0, 2, ggrb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 0, 3, ggra) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 1, 0, gggr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 1, 1, gggg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 1, 2, gggb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 1, 3, ggga) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 2, 0, ggbr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 2, 1, ggbg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 2, 2, ggbb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 2, 3, ggba) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 3, 0, ggar) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 3, 1, ggag) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 3, 2, ggab) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 1, 3, 3, ggaa) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 0, 0, gbrr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 0, 1, gbrg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 0, 2, gbrb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 0, 3, gbra) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 1, 0, gbgr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 1, 1, gbgg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 1, 2, gbgb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 1, 3, gbga) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 2, 0, gbbr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 2, 1, gbbg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 2, 2, gbbb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 2, 3, gbba) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 3, 0, gbar) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 3, 1, gbag) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 3, 2, gbab) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 2, 3, 3, gbaa) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 0, 0, garr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 0, 1, garg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 0, 2, garb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 0, 3, gara) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 1, 0, gagr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 1, 1, gagg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 1, 2, gagb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 1, 3, gaga) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 2, 0, gabr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 2, 1, gabg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 2, 2, gabb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 2, 3, gaba) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 3, 0, gaar) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 3, 1, gaag) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 3, 2, gaab) \
    ASDX_SWIZZLE_MEMBER4(V, E, 1, 3, 3, 3, gaaa) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 0, 0, brrr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 0, 1, brrg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 0, 2, brrb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 0, 3, brra) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 1, 0, brgr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 1, 1, brgg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 1, 2, brgb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 1, 3, brga) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 2, 0, brbr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 2, 1, brbg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 2, 2, brbb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 2, 3, brba) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 3, 0, brar) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 3, 1, brag) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 3, 2, brab) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 0, 3, 3, braa) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 0, 0, bgrr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 0, 1, bgrg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 0, 2, bgrb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 0, 3, bgra) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 1, 0, bggr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 1, 1, bggg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 1, 2, bggb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 1, 3, bgga) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 2, 0, bgbr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 2, 1, bgbg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 2, 2, bgbb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 2, 3, bgba) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 3, 0, bgar) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 3, 1, bgag) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 3, 2, bgab) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 1, 3, 3, bgaa) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 0, 0, bbrr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 0, 1, bbrg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 0, 2, bbrb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 0, 3, bbra) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 1, 0, bbgr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 1, 1, bbgg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 1, 2, bbgb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 1, 3, bbga) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 2, 0, bbbr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 2, 1, bbbg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 2, 2, bbbb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 2, 3, bbba) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 3, 0, bbar) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 3, 1, bbag) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 3, 2, bbab) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 2, 3, 3, bbaa) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 0, 0, barr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 0, 1, barg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 0, 2, barb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 0, 3, bara) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 1, 0, bagr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 1, 1, bagg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 1, 2, bagb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 1, 3, baga) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 2, 0, babr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 2, 1, babg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 2, 2, babb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 2, 3, baba) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 3, 0, baar) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 3, 1, baag) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 3, 2, baab) \
    ASDX_SWIZZLE_MEMBER4(V, E, 2, 3, 3, 3, baaa) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 0, 0, arrr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 0, 1, arrg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 0, 2, arrb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 0, 3, arra) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 1, 0, argr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 1, 1, argg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 1, 2, argb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 1, 3, arga) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 2, 0, arbr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 2, 1, arbg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 2, 2, arbb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 2, 3, arba) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 3, 0, arar) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 3, 1, arag) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 3, 2, arab) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 0, 3, 3, araa) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 0, 0, agrr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 0, 1, agrg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 0, 2, agrb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 0, 3, agra) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 1, 0, aggr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 1, 1, aggg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 1, 2, aggb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 1, 3, agga) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 2, 0, agbr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 2, 1, agbg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 2, 2, agbb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 2, 3, agba) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 3, 0, agar) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 3, 1, agag) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 3, 2, agab) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 1, 3, 3, agaa) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 0, 0, abrr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 0, 1, abrg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 0, 2, abrb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 0, 3, abra) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 1, 0, abgr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 1, 1, abgg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 1, 2, abgb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 1, 3, abga) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 2, 0, abbr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 2, 1, abbg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 2, 2, abbb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 2, 3, abba) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 3, 0, abar) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 3, 1, abag) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 3, 2, abab) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 2, 3, 3, abaa) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 0, 0, aarr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 0, 1, aarg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 0, 2, aarb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 0, 3, aara) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 1, 0, aagr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 1, 1, aagg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 1, 2, aagb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 1, 3, aaga) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 2, 0, aabr) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 2, 1, aabg) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 2, 2, aabb) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 2, 3, aaba) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 3, 0, aaar) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 3, 1, aaag) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 3, 2, aaab) \
    ASDX_SWIZZLE_MEMBER4(V, E, 3, 3, 3, 3, aaaa)

#define ASDX_DEFINE_VECTOR2_SWIZZLES(V, E) \
    ASDX_DEFINE_SWIZZLE2_FOR_VECTOR2(V, E)

#define ASDX_DEFINE_VECTOR3_SWIZZLES(V, E) \
    ASDX_DEFINE_SWIZZLE2_FOR_VECTOR3(V, E) \
    ASDX_DEFINE_SWIZZLE3_FOR_VECTOR3(V, E)

#define ASDX_DEFINE_VECTOR4_SWIZZLES(V, E) \
    ASDX_DEFINE_SWIZZLE2_FOR_VECTOR4(V, E) \
    ASDX_DEFINE_SWIZZLE3_FOR_VECTOR4(V, E) \
    ASDX_DEFINE_SWIZZLE4_FOR_VECTOR4(V, E)

