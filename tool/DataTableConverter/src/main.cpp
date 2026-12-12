//-----------------------------------------------------------------------------
// File : main.cpp
// Desc : Data Table Converter Main Entry Point.
// Copyright(c) Project Asura. All right reserved.
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Includes
//-----------------------------------------------------------------------------
#include <cstdint>
#include <vector>
#include <DataTableConverter.h>
#include <cmdline.h>


//-----------------------------------------------------------------------------
//      メインエントリーポイントです.
//-----------------------------------------------------------------------------
int main(int argc, char** argv)
{
    if (argc < 2)
    {
        printf_s("DataTableConverter Failed. Invalid Arguments.\n");
        return -1;
    }

    cmdline::parser parser;

    // 引数指定を設定.
    parser.add<std::string>("input", 'i', "Input Excel(*.xlsx) file Path",        true, "");
    parser.add<std::string>("output",  'o', "Output Data Table Binary(*.dtb) Path",    true, "");
    parser.add("help", 'h', "show help");

    // 解析実行.
    parser.parse_check(argc, argv);

    DataTableConverter::Desc desc = {};
    desc.InputPath  = parser.get<std::string>("input");
    desc.OutputPath = parser.get<std::string>("output");

    auto ret = DataTableConverter::Convert(desc);
    if (ret)
    {
        fprintf_s(stdout, "DataTable Convert Success! OutputPath = %s\n", desc.OutputPath.c_str());
        return 0;
    }

    fprintf_s(stderr, "DataTable Convert Failed... ExcelPath = %s\n", desc.InputPath.c_str());
    return -1;

    return 0;
}