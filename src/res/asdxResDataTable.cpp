//-----------------------------------------------------------------------------
// File : asdxResDataTable.cpp
// Desc : Data Table Resource.
// Copyright(c) Project Asura. All right reserved.
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Includes
//-----------------------------------------------------------------------------
#include <res/asdxResDataTable.h>
#include <fnd/asdxRelativePtr.h>


namespace {

//-----------------------------------------------------------------------------
// Type Aliasing.
//-----------------------------------------------------------------------------
using CellType   = asdx::ResDataTable::CellData::TYPE;


///////////////////////////////////////////////////////////////////////////////
// DataTable structure
///////////////////////////////////////////////////////////////////////////////
struct DataTable
{
    uint32_t            RowCount;   //!< 行数.
    uint32_t            ColCount;   //!< 列数.
    uint32_t            RowPitch;   //!< 1行のデータサイズ.
    asdx::RelativePtr   Defines;    //!< セル定義.
    asdx::RelativePtr   Records;    //!< レコードデータ.
    asdx::RelativePtr   Strings;    //!< 文字列データ.
};

//-----------------------------------------------------------------------------
//      データテーブルを取得します.
//-----------------------------------------------------------------------------
const DataTable& GetTable(const std::vector<uint8_t>& binary)
{
    assert(!binary.empty());
    return *reinterpret_cast<const DataTable*>(binary.data());
}

//-----------------------------------------------------------------------------
//      文字列を取得します.
//-----------------------------------------------------------------------------
asdx::StringView GetString(const DataTable& table, size_t offset)
{
    const char* data = table.Strings.GetAs<char>();
    return asdx::StringView(data + offset);
}

//-----------------------------------------------------------------------------
//      データサイズを取得します.
//-----------------------------------------------------------------------------
size_t GetDataSize(CellType type)
{
    switch(type)
    {
    case CellType::TYPE_BOOL:
    case CellType::TYPE_SINT8:
    case CellType::TYPE_UINT8:
        return 1;

    case CellType::TYPE_SINT16:
    case CellType::TYPE_UINT16:
        return 2;

    case CellType::TYPE_SINT32:
    case CellType::TYPE_UINT32:
    case CellType::TYPE_FLOAT:
        return 4;

    case CellType::TYPE_SINT64:
    case CellType::TYPE_UINT64:
    case CellType::TYPE_DOUBLE:
        return 8;

    default:
        assert(false);
        return 0;
    }
}

} // namespace


namespace asdx {

///////////////////////////////////////////////////////////////////////////////
// ResDataTable class
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      デストラクタです.
//-----------------------------------------------------------------------------
ResDataTable::~ResDataTable()
{ Term(); }

//-----------------------------------------------------------------------------
//      メモリからロードします.
//-----------------------------------------------------------------------------
void ResDataTable::Load(std::vector<uint8_t>&& binary)
{
    assert(!binary.empty());
    m_Binary = std::move(binary);
}

//-----------------------------------------------------------------------------
//      終了処理を行います.
//-----------------------------------------------------------------------------
void ResDataTable::Term()
{
    m_Binary.clear();
    m_Binary.shrink_to_fit();
}

//-----------------------------------------------------------------------------
//      セル定義を取得します.
//-----------------------------------------------------------------------------
ArrayView<ResDataTable::CellData> ResDataTable::GetHeader() const
{
    assert(!m_Binary.empty());
    const auto& table = GetTable(m_Binary);
    return ArrayView<CellData>(table.Defines.GetAs<CellData>(), table.ColCount);
}

//-----------------------------------------------------------------------------
//      行数を取得します.
//-----------------------------------------------------------------------------
uint32_t ResDataTable::GetRowCount() const
{
    assert(!m_Binary.empty());
    const auto& table = GetTable(m_Binary);
    return table.RowCount;
}

//-----------------------------------------------------------------------------
//      1行当たりのデータサイズを取得します.
//-----------------------------------------------------------------------------
uint32_t ResDataTable::GetRowPitch() const
{
    assert(!m_Binary.empty());
    const auto& table = GetTable(m_Binary);
    return table.RowPitch;
}

//-----------------------------------------------------------------------------
//      列数を取得します.
//-----------------------------------------------------------------------------
uint32_t ResDataTable::GetColCount() const
{
    assert(!m_Binary.empty());
    const auto& table = GetTable(m_Binary);
    return table.ColCount;
}

//-----------------------------------------------------------------------------
//      レコードデータを取得します.
//-----------------------------------------------------------------------------
uintptr_t ResDataTable::GetRecords() const
{
    assert(!m_Binary.empty());
    const auto& table = GetTable(m_Binary);
    return table.Records.Get();
}

//-----------------------------------------------------------------------------
//      行データを取得します.
//-----------------------------------------------------------------------------
uintptr_t ResDataTable::GetRecord(uint32_t index) const
{
    assert(!m_Binary.empty());
    const auto& table = GetTable(m_Binary);
    return table.Records.Get() + uintptr_t(table.RowPitch * index);
}

//-----------------------------------------------------------------------------
//      文字列を取得します.
//-----------------------------------------------------------------------------
StringView ResDataTable::GetString(StringHandle handle) const
{
    assert(!m_Binary.empty());
    const auto& table = GetTable(m_Binary);
    return ::GetString(table, handle);
}

} // namespace asdx
