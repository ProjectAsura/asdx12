//-----------------------------------------------------------------------------
// File : DataTableConverter.cpp
// Desc : Data Table (*.dtb) Converter.
// Copyright(c) Project Asura. All right reserved.
//-----------------------------------------------------------------------------

#define NOMINMAX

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

#ifdef _MSC_VER
    #pragma warning(push)
    #pragma warning(disable : 4244)
    #pragma warning(disable : 4267)
#endif // _MSC_VER

#include <OpenXLSX.hpp>

#ifdef _MSC_VER
    #pragma warning(pop)
#endif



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
    TYPE_BOOL,
    TYPE_SINT8,
    TYPE_SINT16,
    TYPE_SINT32,
    TYPE_SINT64,
    TYPE_UINT8,
    TYPE_UINT16,
    TYPE_UINT32,
    TYPE_UINT64,
    TYPE_FLOAT,
    TYPE_DOUBLE,
    TYPE_STRING,
    TYPE_VOID,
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
    uint64_t    DefineOffset;       //!< セルデータ定義へのオフセット.
    uint64_t    RecordOffset;       //!< レコードデータへのオフセット.
    uint64_t    StringOffset;       //!< 文字列データへのオフセット.
    // Defines      : セルの定義
    // Records      : レコードデータ.
    // String Pool  : 文字列.
};

// 文字数.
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
    18, // asdx::StringHandle
    4,  // void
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

    if (rowCount == 0)
        rowCount = sheet.rowCount();
    if (colCount == 0)
        colCount = sheet.columnCount();

    // データタグ名取得.
    auto dataTag = sheet.cell(1, 3).value().getString();

    StringPool pool;

    std::vector<CellDefine> defines;
    defines.resize(colCount);

    size_t rowPitch = 0;

    size_t maxTypeStringCount = 0;

    bool hasString = false;

    // セル定義取得.
    for(auto x=0u; x<colCount; ++x)
    {
        auto label = sheet.cell(2, x+1).value().getString();
        auto types = sheet.cell(3, x+1).value().getString();

        CellType cellType = TYPE_VOID;

        if (types == "bool")
        {
            cellType = TYPE_BOOL;
            rowPitch += sizeof(bool);
        }
        else if (types == "int8_t")
        {
            cellType = TYPE_SINT8;
            rowPitch += sizeof(int8_t);
        }
        else if (types == "int16_t")
        {
            cellType = TYPE_SINT16;
            rowPitch += sizeof(int16_t);
        }
        else if (types == "int32_t")
        {
            cellType = TYPE_SINT32;
            rowPitch += sizeof(int32_t);
        }
        else if (types == "int64_t")
        {
            cellType = TYPE_SINT64;
            rowPitch += sizeof(int64_t);
        }
        else if (types == "uint8_t")
        {
            cellType = TYPE_UINT8;
            rowPitch += sizeof(uint8_t);
        }
        else if (types == "uint16_t")
        {
            cellType = TYPE_UINT16;
            rowPitch += sizeof(uint16_t);
        }
        else if (types == "uint32_t")
        {
            cellType = TYPE_UINT32;
            rowPitch += sizeof(uint32_t);
        }
        else if (types == "uint64_t")
        {
            cellType = TYPE_UINT64;
            rowPitch += sizeof(uint64_t);
        }
        else if (types == "float")
        {
            cellType = TYPE_FLOAT;
            rowPitch += sizeof(float);
        }
        else if (types == "double")
        {
            cellType = TYPE_DOUBLE;
            rowPitch += sizeof(double);
        }
        else if (types == "string")
        {
            cellType = TYPE_STRING;
            rowPitch += sizeof(size_t);
            hasString = true;
        }
        else
        {
            assert(false);
        }

        maxTypeStringCount = std::max(maxTypeStringCount, kTypeStringCount[cellType]);

        defines[x].Label = pool.Add(label);
        defines[x].Type  = cellType;
    }

    // C++ヘッダファイル出力.
    {
        std::string code;
        code += "//-----------------------------------------------------------------------------\r\n";
        code += "// <auto-generated />\r\n";
        code += "// This file is generated. DO NOT EDIT.\r\n";
        code += "// Modify the source template and regenerate.\r\n";
        code += "//-----------------------------------------------------------------------------\r\n";
        code += "#pragma once\r\n";
        code += "\r\n";
        code += "//-----------------------------------------------------------------------------\r\n";
        code += "// Includes\r\n";
        code += "//-----------------------------------------------------------------------------\r\n";
        code += "#include <res/asdxResDataTable.h>\r\n";
        code += "\r\n\r\n";

        code += "#pragma pack(push, 1)\r\n";
        code += "struct " + dataTag + "\r\n";
        code += "{\r\n";

        for(auto x=0u; x<colCount; ++x)
        {
            const auto& def = defines[x];
            // インデント.
            code += "    ";

            // データ型.
            switch(def.Type)
            {
                case TYPE_BOOL  : { code += "bool"; } break;
                case TYPE_SINT8 : { code += "int8_t"; } break;
                case TYPE_SINT16: { code += "int16_t"; } break;
                case TYPE_SINT32: { code += "int32_t"; } break;
                case TYPE_SINT64: { code += "int64_t"; } break;
                case TYPE_UINT8 : { code += "uint8_t"; } break;
                case TYPE_UINT16: { code += "uint16_t"; } break;
                case TYPE_UINT32: { code += "uint32_t"; } break;
                case TYPE_UINT64: { code += "uint64_t"; } break;
                case TYPE_FLOAT : { code += "float"; } break;
                case TYPE_DOUBLE: { code += "double"; } break;
                case TYPE_STRING: { code += "asdx::StringHandle"; } break;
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
            code += ";\r\n";
        }

        code += "};\r\n";
        code += "#pragma pack(pop)\r\n";
        code += "\r\n";

        if (hasString)
        {
            code += "struct Resolved" + dataTag + "\r\n";
            code += "{\r\n";

            for(auto x=0u; x<colCount; ++x)
            {
                const auto& def = defines[x];
                // インデント.
                code += "    ";

                // データ型.
                switch(def.Type)
                {
                    case TYPE_BOOL  : { code += "bool"; } break;
                    case TYPE_SINT8 : { code += "int8_t"; } break;
                    case TYPE_SINT16: { code += "int16_t"; } break;
                    case TYPE_SINT32: { code += "int32_t"; } break;
                    case TYPE_SINT64: { code += "int64_t"; } break;
                    case TYPE_UINT8 : { code += "uint8_t"; } break;
                    case TYPE_UINT16: { code += "uint16_t"; } break;
                    case TYPE_UINT32: { code += "uint32_t"; } break;
                    case TYPE_UINT64: { code += "uint64_t"; } break;
                    case TYPE_FLOAT : { code += "float"; } break;
                    case TYPE_DOUBLE: { code += "double"; } break;
                    case TYPE_STRING: { code += "asdx::StringView  "; } break;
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
                code += ";\r\n";
            }


            code += "};\r\n";
            code += "\r\n";
        }



        code += "inline asdx::ArrayView<" + dataTag + "> Get" + dataTag + "Records(const asdx::ResDataTable& table)\r\n";
        code += "{ return table.GetRecordsAs<" + dataTag + ">(); }\r\n";
        code += "\r\n";
        code += "inline const " + dataTag + "& Get" + dataTag + "Record(const asdx::ResDataTable& table uint32_t index)\r\n";
        code += "{ return table.GetRecordAs<" + dataTag + ">(index); }\r\n";
        code += "\r\n";

        if (hasString)
        {
            code += "inline Resolved" + dataTag + " GetResolved" + dataTag + "Record(const asdx::ResDataTable& table, uint32_t index)\r\n";
            code += "{\r\n";

            code += "    const " + dataTag + "& src = Get" + dataTag + "Record(table, index);\r\n";
            code += "    Resolved" + dataTag + " dst = {};\r\n";

            for(auto x=0u; x<colCount; ++x)
            {
                const auto& def = defines[x];
                auto tag = std::string(pool.Get(def.Label));

                if (def.Type == TYPE_STRING)
                {
                    code += "    dst." + tag + " = table.GetString(src." + tag + ");\r\n";
                }
                else
                {
                    code += "    dst." + tag + " = src." + tag + ";\r\n";
                }
            }

            code += "    return dst;\r\n";

            code += "}\r\n";
            code += "\r\n";
        }

        code += "} // namespace DataTable\r\n";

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

            const auto& def = defines[x];

            // データが空でないことをチェック.
            auto isEmpty = (cell.value().type() == OpenXLSX::XLValueType::Empty);


            switch(def.Type)
            {
            case TYPE_BOOL:
                {
                    bool val = isEmpty ? false : cell.value().get<bool>();
                    writer.WriteBool(val);
                }
                break;

            case TYPE_SINT8:
                {
                    int8_t val = isEmpty ? 0 : cell.value().get<int8_t>();
                    writer.WriteInt8(val);
                }
                break;

            case TYPE_SINT16:
                {
                    int16_t val = isEmpty ? 0 : cell.value().get<int16_t>();
                    writer.WriteInt16(val);
                }
                break;

            case TYPE_SINT32:
                {
                    int32_t val = isEmpty ? 0 : cell.value().get<int32_t>();
                    writer.WriteInt32(val);
                }
                break;

            case TYPE_SINT64:
                {
                    int64_t val = isEmpty ? 0 : cell.value().get<int64_t>();
                    writer.WriteInt64(val);
                }
                break;

            case TYPE_UINT8:
                {
                    uint8_t val = isEmpty ? 0 : cell.value().get<uint8_t>();
                    writer.WriteUInt8(val);
                }
                break;

            case TYPE_UINT16:
                {
                    uint16_t val = isEmpty ? 0 : cell.value().get<uint16_t>();
                    writer.WriteUInt16(val);
                }
                break;

            case TYPE_UINT32:
                {
                    uint32_t val = isEmpty ? 0 : cell.value().get<uint32_t>();
                    writer.WriteUInt32(val);
                }
                break;

            case TYPE_UINT64:
                {
                    uint64_t val = isEmpty ? 0 : cell.value().get<uint64_t>();
                    writer.WriteUInt64(val);
                }
                break;

            case TYPE_FLOAT:
                {
                    float val = isEmpty ? 0.0f : cell.value().get<float>();
                    writer.WriteFloat(val);
                }
                break;

            case TYPE_DOUBLE:
                {
                    double val = isEmpty ? 0.0 : cell.value().get<double>();
                    writer.WriteDouble(val);
                }
                break;

            case TYPE_STRING:
                {
                    std::string val = isEmpty ? "" : cell.value().getString();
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
        tableHeader.DefineOffset = sizeof(size_t) * 3;
        tableHeader.RecordOffset = sizeof(size_t) * 2 + sizeof(CellDefine) * defines.size();
        tableHeader.StringOffset = sizeof(size_t) * 1 + sizeof(CellDefine) * defines.size() + recordSize;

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