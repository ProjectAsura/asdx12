//-----------------------------------------------------------------------------
// File : asdxAllocationHolder.cpp
// Desc : Allocation Holder.
// Copyright(c) Project Asura. All right reserved.
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Includes
//-----------------------------------------------------------------------------
#include <gfx/asdxAllocationHolder.h>
#include <D3D12MemAlloc.h>


namespace asdx {

///////////////////////////////////////////////////////////////////////////////
// AllocationHolder class
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      コンストラクタです.
//-----------------------------------------------------------------------------
AllocationHolder::AllocationHolder()
: m_Allocation(nullptr)
{ /* DO_NOTHING */ }

//-----------------------------------------------------------------------------
//      引数付きコンストラクタです.
//-----------------------------------------------------------------------------
AllocationHolder::AllocationHolder(D3D12MA::Allocation* value)
: m_Allocation(value)
{
    if (m_Allocation != nullptr)
    { m_Allocation->AddRef(); }
}

//-----------------------------------------------------------------------------
//      コピーコンストラクタです.
//-----------------------------------------------------------------------------
AllocationHolder::AllocationHolder(const AllocationHolder& value)
{
    if (m_Allocation != nullptr)
    {
        m_Allocation->Release();
        m_Allocation = nullptr;
    }

    m_Allocation = value.m_Allocation;
    if (m_Allocation != nullptr)
    { m_Allocation->AddRef(); }
}

//-----------------------------------------------------------------------------
//      デストラクタです.
//-----------------------------------------------------------------------------
AllocationHolder::~AllocationHolder()
{ Reset(); }

//-----------------------------------------------------------------------------
//      解放処理を行います.
//-----------------------------------------------------------------------------
void AllocationHolder::Reset()
{
    if (m_Allocation != nullptr)
    {
        m_Allocation->Release();
        m_Allocation = nullptr;
    }
}

//-----------------------------------------------------------------------------
//      アタッチします.
//-----------------------------------------------------------------------------
void AllocationHolder::Attach(D3D12MA::Allocation* value)
{
    if (m_Allocation != nullptr)
    { 
        m_Allocation->Release();
        m_Allocation = nullptr;
    }
    m_Allocation = value;
}

//-----------------------------------------------------------------------------
//      デタッチします.
//-----------------------------------------------------------------------------
D3D12MA::Allocation* AllocationHolder::Detach()
{
    auto res = m_Allocation;
    m_Allocation = nullptr;
    return res;
}

//-----------------------------------------------------------------------------
//      ポインタを取得します.
//-----------------------------------------------------------------------------
D3D12MA::Allocation* AllocationHolder::GetPtr() const
{ return m_Allocation; }

//-----------------------------------------------------------------------------
//      アドレスを取得します.
//-----------------------------------------------------------------------------
D3D12MA::Allocation** AllocationHolder::GetAddress()
{ return &m_Allocation; }

//-----------------------------------------------------------------------------
//      アドレスを取得します.
//-----------------------------------------------------------------------------
D3D12MA::Allocation* const* AllocationHolder::GetAddress() const
{ return &m_Allocation; }

//-----------------------------------------------------------------------------
//      デバッグ名を設定します.
//-----------------------------------------------------------------------------
void AllocationHolder::SetName(const wchar_t* name)
{
    if (m_Allocation != nullptr)
    { m_Allocation->SetName(name); }
}

//-----------------------------------------------------------------------------
//      代入演算子です.
//-----------------------------------------------------------------------------
AllocationHolder& AllocationHolder::operator=(const AllocationHolder& value)
{
    if (m_Allocation != nullptr)
    {
        m_Allocation->Release();
        m_Allocation = nullptr;
    }

    m_Allocation = value.m_Allocation;
    if (m_Allocation != nullptr)
    { m_Allocation->AddRef(); }

    return *this;
}

} // namespace asdx
