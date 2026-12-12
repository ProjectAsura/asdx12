//-----------------------------------------------------------------------------
// File : DataTableConverter.cpp
// Desc : Data Table (*.dtb) Converter.
// Copyright(c) Project Asura. All right reserved.
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Includes
//-----------------------------------------------------------------------------
#include <cassert>
#include <cstdio>
#include <DataTableConverter.h>
#include <StringPool.h>
#include <algorithm>
#include <BinaryWriter.h>
#include <filesystem>

#include <OpenXLSX.hpp>

#ifndef ELOG
#define ELOG(x, ...) fprintf_s(stderr, "[File: %s, Line:%d] " x "\n", __FILE__, __LINE__, ##__VA_ARGS__)
#endif//ELOG

namespace {

using RecordBinary = std::vector<uint8_t>;

///////////////////////////////////////////////////////////////////////////////
// CellType enum
///////////////////////////////////////////////////////////////////////////////
enum CellType
{
    BOOL,
    SINT8,
    SINT16,
    SINT32,
    SINT64,
    UINT8,
    UINT16,
    UINT32,
    UINT64,
    FLOAT,
    DOUBLE,
    STRING,
    VOID,
};

///////////////////////////////////////////////////////////////////////////////
// CellDefine structure
///////////////////////////////////////////////////////////////////////////////
struct CellDefine
{
    CellType        Type;       //!< データ型.
    StringHandle    Label;      //!< ラベル名.
};

///////////////////////////////////////////////////////////////////////////////
// DataTable structure
///////////////////////////////////////////////////////////////////////////////
struct DataTable
{
    uint32_t    RowCount;           //!< 行数.
    uint32_t    ColCount;           //!< 列数.
    uint32_t    RowPitch;           //!< 1行あたりのデータサイズ.
    size_t      DefineOffset;       //!< セルデータ定義へのオフセット.
    size_t      RecordOffset;       //!< レコードデータへのオフセット.
    size_t      StringOffset;       //!< 文字列データへのオフセット.
    // Defines      : セルの定義
    // Records      : レコードデータ.
    // String Pool  : 文字列.
};

static const size_t kTypeStringCount[] = {
    4,  // bool
    6,  // int8_t
    7,  // int16_t
    7,  // int32_t
    7,  // int64_t
    7,  // uint8_t
    8,  // uint16_t
    8,  // uint32_t
    8,  // uint64_t
    5,  // float
    6,  // double
    12, // StringHandle
};

} // namespace

///////////////////////////////////////////////////////////////////////////////
// DataTableConverter class
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      バイナリデータに変換します.
//-----------------------------------------------------------------------------
bool DataTableConverter::Convert(const Desc& desc)
{
    if (desc.InputPath.empty() || desc.OutputPath.empty())
        return false;

    // Excelファイルを開く.
    OpenXLSX::XLDocument doc;
    doc.open(desc.InputPath);

    if (!doc.isOpen())
    {
        ELOG("Error : File Open Failed. path = %s", desc.InputPath.c_str());
        return false;
    }

    // NOTE : エクセルデータは "1" はじまりなので注意. インデックスのようにゼロで始めることはできない.

    auto book  = doc.workbook();
    auto sheet = book.worksheet(1); // 必ず最初のシート.

    // 行数・列数取得.
    auto rowCount = sheet.cell(1, 1).value().get<uint32_t>();
    auto colCount = sheet.cell(1, 2).value().get<uint32_t>();

    // データタグ名取得.
    auto dataTag = sheet.cell(1, 3).value().getString();

    StringPool pool;

    std::vector<CellDefine> defines;
    defines.resize(colCount);

    size_t rowPitch = 0;

    size_t maxTypeStringCount = 0;

    // セル定義取得.
    for(auto x=0u; x<colCount; ++x)
    {
        auto label = sheet.cell(2, x+1).value().getString();
        auto types = sheet.cell(3, x+1).value().getString();

        CellType cellType = CellType::SINT32;

        if (types == "bool")
        {
            cellType = CellType::BOOL;
            rowPitch += sizeof(bool);
        }
        else if (types == "int8_t")
        {
            cellType = CellType::SINT8;
            rowPitch += sizeof(int8_t);
        }
        else if (types == "int16_t")
        {
            cellType = CellType::SINT16;
            rowPitch += sizeof(int16_t);
        }
        else if (types == "int32_t")
        {
            cellType = CellType::SINT32;
            rowPitch += sizeof(int32_t);
        }
        else if (types == "int64_t")
        {
            cellType = CellType::SINT64;
            rowPitch += sizeof(int64_t);
        }
        else if (types == "uint8_t")
        {
            cellType = CellType::UINT8;
            rowPitch += sizeof(uint8_t);
        }
        else if (types == "uint16_t")
        {
            cellType = CellType::UINT16;
            rowPitch += sizeof(uint16_t);
        }
        else if (types == "uint32_t")
        {
            cellType = CellType::UINT32;
            rowPitch += sizeof(uint32_t);
        }
        else if (types == "uint64_t")
        {
            cellType = CellType::UINT64;
            rowPitch += sizeof(uint64_t);
        }
        else if (types == "float")
        {
            cellType = CellType::FLOAT;
            rowPitch += sizeof(float);
        }
        else if (types == "double")
        {
            cellType = CellType::DOUBLE;
            rowPitch += sizeof(double);
        }
        else if (types == "string")
        {
            cellType = CellType::STRING;
            rowPitch += sizeof(size_t);
        }

        maxTypeStringCount = std::max(maxTypeStringCount, kTypeStringCount[cellType]);

        defines[x].Label = pool.Add(label);
        defines[x].Type  = cellType;
    }

    // C++ヘッダファイル出力.
    {
        std::string code;
        code += "//-----------------------------------------------------------------------------\n";
        code += "// auto generated code do not modify.\n";
        code += "//-----------------------------------------------------------------------------\n";
        code += "#pragma once\n";
        code += "\n";
        code += "//-----------------------------------------------------------------------------\n";
        code += "// Includes\n";
        code += "//-----------------------------------------------------------------------------\n";
        code += "#include <res/asdxResDataTable.h>\n";
        code += "\n\n";
        code += "namespace DataTable {\n\n";

        code += "struct " + dataTag + "\n";
        code += "{\n";

        for(auto x=0u; x<colCount; ++x)
        {
            const auto& def = defines[x];
            // インデント.
            code += "    ";

            // データ型.
            switch(def.Type)
            {
                case CellType::BOOL  : { code += "bool"; } break;
                case CellType::SINT8 : { code += "int8_t"; } break;
                case CellType::SINT16: { code += "int16_t"; } break;
                case CellType::SINT32: { code += "int32_t"; } break;
                case CellType::SINT64: { code += "int64_t"; } break;
                case CellType::UINT8 : { code += "uint8_t"; } break;
                case CellType::UINT16: { code += "uint16_t"; } break;
                case CellType::UINT32: { code += "uint32_t"; } break;
                case CellType::UINT64: { code += "uint64_t"; } break;
                case CellType::FLOAT : { code += "float"; } break;
                case CellType::DOUBLE: { code += "double"; } break;
                case CellType::STRING: { code += "StringHandle"; } break;
                default: { code += "void"; } break;
            }

            auto typeCount = kTypeStringCount[def.Type];
            auto space = (maxTypeStringCount + 1) - typeCount;
            assert(space != 0);

            for(auto s=0; s<space; ++s)
            {
                code += " ";
            }

            code += pool.Get(def.Label);
            code += ";\n";
        }

        code += "};\n";
        code += "\n";

        code += "} // namespace DataTable\n";

        std::filesystem::path outputPath = desc.OutputPath;
        outputPath.replace_extension(".h");

        FILE* fp = nullptr;
        auto err = fopen_s(&fp, outputPath.string().c_str(), "wb");
        if (err == 0)
        {
            fwrite(code.data(), code.size(), 1, fp);
            fclose(fp);
        }
    }

    size_t recordSize = 0;
    std::vector<RecordBinary> records;
    for(auto y=0u; y<rowCount; ++y)
    {
        BinaryWriter writer;

        for(auto x=0u; x<colCount; ++x)
        {
            // セルデータ取得.
            auto cell = sheet.cell(y+4, x+1);  // 実データは3行目以降.

            // データが空でないことをチェック.
            assert(cell.value().type() != OpenXLSX::XLValueType::Empty);

            const auto& def = defines[x];

            switch(def.Type)
            {
            case CellType::BOOL:
                {
                    auto val = cell.value().get<bool>();
                    writer.WriteBool(val);
                }
                break;

            case CellType::SINT8:
                {
                    auto val = cell.value().get<int8_t>();
                    writer.WriteInt8(val);
                }
                break;

            case CellType::SINT16:
                {
                    auto val = cell.value().get<int16_t>();
                    writer.WriteInt16(val);
                }
                break;

            case CellType::SINT32:
                {
                    auto val = cell.value().get<int32_t>();
                    writer.WriteInt32(val);
                }
                break;

            case CellType::SINT64:
                {
                    auto val = cell.value().get<int64_t>();
                    writer.WriteInt64(val);
                }
                break;

            case CellType::UINT8:
                {
                    auto val = cell.value().get<uint8_t>();
                    writer.WriteUInt8(val);
                }
                break;

            case CellType::UINT16:
                {
                    auto val = cell.value().get<uint16_t>();
                    writer.WriteUInt16(val);
                }
                break;

            case CellType::UINT32:
                {
                    auto val = cell.value().get<uint32_t>();
                    writer.WriteUInt32(val);
                }
                break;

            case CellType::UINT64:
                {
                    auto val = cell.value().get<uint64_t>();
                    writer.WriteUInt64(val);
                }
                break;

            case CellType::FLOAT:
                {
                    auto val = cell.value().get<float>();
                    writer.WriteFloat(val);
                }
                break;

            case CellType::DOUBLE:
                {
                    auto val = cell.value().get<double>();
                    writer.WriteDouble(val);
                }
                break;

            case CellType::STRING:
                {
                    auto val = cell.value().getString();
                    auto handle = pool.Add(val);
                    writer.WriteStringHandle(handle);
                }
                break;

            default:
                assert(false);
                break;
            }
        }

        auto bin = writer.TakeData();
        recordSize += bin.size();
        records.emplace_back(std::move(bin));
    }

    doc.close();

    // バイナリ変換
    {
        FILE* fp = nullptr;
        auto err = fopen_s(&fp, desc.OutputPath.c_str(), "wb");
        if (err != 0)
        {
            ELOG("Error : File Open Failed. path = %s", desc.OutputPath.c_str());
            return false;
        }

        DataTable tableHeader = {};
        tableHeader.RowCount = rowCount;
        tableHeader.ColCount = colCount;
        tableHeader.RowPitch = uint32_t(rowPitch);
        tableHeader.DefineOffset = sizeof(size_t) * 2;
        tableHeader.RecordOffset = sizeof(size_t) + sizeof(CellDefine) * defines.size();
        tableHeader.StringOffset = sizeof(CellDefine) * defines.size() + recordSize;

        // ヘッダ書き込み.
        fwrite(&tableHeader, sizeof(tableHeader), 1, fp);

        // セル定義書き込み.
        fwrite(defines.data(), sizeof(CellDefine), defines.size(), fp);

        // 行データ書き込み.
        for(size_t i=0; i<records.size(); ++i)
            fwrite(records[i].data(), records[i].size(), 1, fp);

        // 文字列データ書き込み.
        fwrite(pool.GetData().data(), pool.GetData().size(), 1, fp);

        // ファイルを閉じる.
        fclose(fp);
    }

    return true;
}