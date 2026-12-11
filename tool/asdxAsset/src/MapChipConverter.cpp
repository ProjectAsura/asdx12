//-----------------------------------------------------------------------------
// File : MapChipConverter.cpp
// Desc : Map Chip Converter.
// Copyright(c) Project Asura. All right reserved.
//-----------------------------------------------------------------------------

#define NOMINMAX

//-----------------------------------------------------------------------------
// Includes
//-----------------------------------------------------------------------------
#include <cstdio>
#include <vector>
#include <string>
#include <sstream>
#include <MapChipConverter.h>
#include <TextureConverter.h>
#include <tinyxml2.h>
#include <filesystem>
#include "MapChipBinary_generated.h"
#include "../../../include/fnd/asdxLogger.h"


#define DEBUG_OUTPUT    (0)

namespace {

//-----------------------------------------------------------------------------
// Constant Values.
//-----------------------------------------------------------------------------
static constexpr uint32_t CURRENT_VERSION = 4u;     //!< 現在のバイナリバージョン.


///////////////////////////////////////////////////////////////////////////////
// TILE_FLAG enumeration
///////////////////////////////////////////////////////////////////////////////
enum TILE_FLAG
{
    TILE_FLAG_NONE      = 0x0,
    TILE_FLAG_COLLISION = 0x1 << 0,   //!< 衝突判定あり.
    TILE_FLAG_EVENT     = 0x1 << 1,   //!< イベントあり.
    TILE_FLAG_DAMAGE    = 0x1 << 2,   //!< ダメージあり.
    TILE_FLAG_HIDEBODY  = 0x1 << 3,   //!< キャラ胴体を隠す.
    TILE_FLAG_SEA_SHIP  = 0x1 << 4,   //!< 船発着可能.
    TILE_FLAG_AIR_SHIP  = 0x1 << 5,   //!< 飛行船発着可能.
};

///////////////////////////////////////////////////////////////////////////////
// TileProp structure
///////////////////////////////////////////////////////////////////////////////
struct TileProp
{
    uint8_t HasCollision : 1 = 0;
    uint8_t HasEvent     : 1 = 0;
    uint8_t HasDamage    : 1 = 0;
    uint8_t HideBody     : 1 = 0;
    uint8_t SeaShip      : 1 = 0;
    uint8_t AirShip      : 1 = 0;
    uint8_t NoAirShip    : 1 = 0;
    uint8_t NoSeaShip    : 1 = 0;
    uint8_t Prob             = 0;
};

////////////////////////////////////////////////////////////////////////////////
// Frame structure
////////////////////////////////////////////////////////////////////////////////
struct Frame
{
    uint32_t    Id          = 0;
    float       Duration    = 0.0f;
};

///////////////////////////////////////////////////////////////////////////////
// Tile structure
///////////////////////////////////////////////////////////////////////////////
struct Tile
{
    uint16_t                Id      = 0;
    TileProp                Prop    = {};
    std::vector<Frame>      Frames  = {};
};

///////////////////////////////////////////////////////////////////////////////
// Image structure
///////////////////////////////////////////////////////////////////////////////
struct Image
{
    uint32_t    Width   = 0;
    uint32_t    Height  = 0;
    std::string Source  = {};
};

///////////////////////////////////////////////////////////////////////////////
// TileSet structure
///////////////////////////////////////////////////////////////////////////////
struct TileSet
{
    std::string         Name        = {};
    uint16_t            FirstChipId = 0;
    uint32_t            ColumnCount = 0;
    uint32_t            TileWidth   = 0;
    uint32_t            TileHeight  = 0;
    uint32_t            TileCount   = 0;
    Image               Image       = {};
    std::vector<Tile>   Tiles       = {};
};

///////////////////////////////////////////////////////////////////////////////
// Layer structure
///////////////////////////////////////////////////////////////////////////////
struct Layer
{
    std::string             Name    = {};
    uint32_t                Id      = 0;
    uint32_t                Width   = 0;
    uint32_t                Height  = 0;
    std::vector<uint16_t>   Data    = {};
};

///////////////////////////////////////////////////////////////////////////////
// Object structure
///////////////////////////////////////////////////////////////////////////////
struct Object
{
    std::string Name;
    uint16_t    Id;
    uint16_t    EventId;
    uint32_t    X;
    uint32_t    Y;
    uint32_t    Width;
    uint32_t    Height;
};

///////////////////////////////////////////////////////////////////////////////
// ObjectGroup structure
///////////////////////////////////////////////////////////////////////////////
struct ObjectGroup
{
    uint32_t            Id;
    std::string         Name;
    bool                Locked;
    std::vector<Object> Objects;
};

///////////////////////////////////////////////////////////////////////////////
// MapData structure
///////////////////////////////////////////////////////////////////////////////
struct MapData
{
    uint32_t                    Width;
    uint32_t                    Height;
    uint32_t                    TileWidth;
    uint32_t                    TileHeight;
    bool                        Infinite;
    uint32_t                    NextLayerId;
    uint32_t                    NextObjectId;
    std::vector<TileSet>        TileSets;
    std::vector<Layer>          Layers;
    std::vector<ObjectGroup>    ObjectGroups;
};


//-----------------------------------------------------------------------------
//      カンマ区切りを配列に変換します.
//-----------------------------------------------------------------------------
std::vector<uint16_t> ParseCsv(const char* csv)
{
    std::istringstream stream(csv);

    std::string field;
    std::vector<uint16_t> result;
    while (std::getline(stream, field, ','))
    {
        auto u = uint16_t(std::stoi(field));
        result.push_back(u);
    }
    return result;
}

//-----------------------------------------------------------------------------
//      ファイルパスを連結します.
//-----------------------------------------------------------------------------
std::string PathCombine(const std::string& lhs, const std::string& rhs)
{
    if (rhs.empty())
        return std::string();
    if (lhs.empty())
        return rhs;

    return lhs + "\\" + rhs;
}

//-----------------------------------------------------------------------------
//      テクスチャコンバートを行います.
//-----------------------------------------------------------------------------
void ConvertTXB(const std::string& input, const std::string& output)
{
    TextureConverter::Desc desc = {};
    desc.InputPath  = input;
    desc.OutputPath = output;

    if (!TextureConverter::Convert(desc))
    { ELOGA("Error : TextureConverter::Convert() Failed. path = %s", input.c_str()); }
}

//-----------------------------------------------------------------------------
//      マップデータをロードします.
//-----------------------------------------------------------------------------
bool LoadMapData(const char* path, MapData& outData)
{
    tinyxml2::XMLDocument doc;
    auto err = doc.LoadFile(path);
    if (err != tinyxml2::XML_SUCCESS)
    {
        ELOGA("Error : Txm File Load Filed. path = %s, errcode = 0x%x", path, err);
        return false;
    }

    auto map = doc.FirstChildElement("map");
    if (map == nullptr)
    {
        ELOGA("Error : Map Element Not Found");
        return false;
    }

    outData.Width        = map->UnsignedAttribute("width");
    outData.Height       = map->UnsignedAttribute("height");
    outData.TileWidth    = map->UnsignedAttribute("tilewidth");
    outData.TileHeight   = map->UnsignedAttribute("tileheight");
    outData.Infinite     = map->BoolAttribute("infinite");
    outData.NextLayerId  = map->UnsignedAttribute("nextlayerid");
    outData.NextObjectId = map->UnsignedAttribute("nextobjectid");

    // tileset
    auto tileSet = map->FirstChildElement("tileset");
    if (tileSet != nullptr)
    {
        TileSet ts;
        ts.FirstChipId = tileSet->UnsignedAttribute("firstgid");
        ts.Name        = tileSet->Attribute("name");
        ts.ColumnCount = tileSet->UnsignedAttribute("columns");
        ts.TileWidth   = tileSet->UnsignedAttribute("tilewidth");
        ts.TileHeight  = tileSet->UnsignedAttribute("tileheight");
        ts.TileCount   = tileSet->UnsignedAttribute("tilecount");

        auto image = tileSet->FirstChildElement("image");
        if (image != nullptr)
        {
            ts.Image.Width  = image->UnsignedAttribute("width");
            ts.Image.Height = image->UnsignedAttribute("height");
            ts.Image.Source = image->Attribute("source");
        }

        for(auto tile = tileSet->FirstChildElement("tile"); tile != nullptr; tile = tile->NextSiblingElement("tile"))
        {
            Tile t;
            t.Id = tile->UnsignedAttribute("id");

            auto props = tile->FirstChildElement("properties");
            if (props != nullptr)
            {
                for(auto prop = props->FirstChildElement("property"); prop != nullptr; prop = prop->NextSiblingElement("property"))
                {
                    TileProp tp = {};
                    auto name = prop->Attribute("name");
                    if (_stricmp(name, "collision") == 0)
                    {
                        tp.HasCollision = prop->BoolAttribute("value") ? 1 : 0;
                    }
                    else if (_stricmp(name, "event") == 0)
                    {
                        tp.HasEvent = prop->BoolAttribute("value") ? 1 : 0;
                    }
                    else if (_stricmp(name, "damage") == 0)
                    {
                        tp.HasDamage = prop->BoolAttribute("value") ? 1 : 0;
                    }
                    else if (_stricmp(name, "seaship") == 0)
                    {
                        tp.SeaShip = prop->BoolAttribute("value") ? 1 : 0;
                    }
                    else if (_stricmp(name, "airship") == 0)
                    {
                        tp.AirShip = prop->BoolAttribute("value") ? 1 : 0;
                    }
                    else if (_stricmp(name, "prob") == 0)
                    {
                        tp.Prob = prop->IntAttribute("value");
                    }
                    else if (_stricmp(name, "hide") == 0)
                    {
                        tp.HideBody = prop->BoolAttribute("value") ? 1 : 0;
                    }
                    else if (_stricmp(name, "no_airship") == 0)
                    {
                        tp.NoAirShip = prop->BoolAttribute("value") ? 1 : 0;
                    }
                    else if (_stricmp(name, "no_seaship") == 0)
                    {
                        tp.NoSeaShip = prop->BoolAttribute("value") ? 1 : 0;
                    }

                    t.Prop = tp;
                }
            }

            auto anims = tile->FirstChildElement("animation");
            if (anims != nullptr)
            {
                for(auto frame = anims->FirstChildElement("frame"); frame != nullptr; frame = frame->NextSiblingElement("frame"))
                {
                    auto tileId   = frame->UnsignedAttribute("tileid");
                    auto duration = frame->FloatAttribute("duration");

                    Frame f;
                    f.Id        = tileId;
                    f.Duration  = duration;
                    t.Frames.push_back(f);
                }
            }

            ts.Tiles.emplace_back(t);
        }

        outData.TileSets.emplace_back(ts);
    }

    // layer
    for(auto layer = map->FirstChildElement("layer"); layer != nullptr; layer = layer->NextSiblingElement("layer"))
    {
        Layer l;
        l.Name   = layer->Attribute("name");
        l.Id     = layer->UnsignedAttribute("id");
        l.Width  = layer->UnsignedAttribute("width");
        l.Height = layer->UnsignedAttribute("height");

        auto data     = layer->FirstChildElement("data");
        auto encoding = data->Attribute("encoding");
        auto ret      = (strcmp(encoding, "csv") == 0);
        assert(ret);
        if (!ret)
        {
            ELOGA("Error : data encoding is not \"csv\".");
            return false;
        }

        l.Data = ParseCsv(data->GetText());

        outData.Layers.emplace_back(l);
    }

    // objectgroup
    for(auto objectGroup = map->FirstChildElement("objectgroup"); objectGroup != nullptr; objectGroup = objectGroup->NextSiblingElement("objectgroup"))
    {
        ObjectGroup og;
        og.Id     = objectGroup->UnsignedAttribute("id");
        og.Name   = objectGroup->Attribute("name");
        og.Locked = objectGroup->BoolAttribute("locked");
        for(auto object = objectGroup->FirstChildElement("object"); object != nullptr; object = object->NextSiblingElement("object"))
        {
            uint16_t eventId = UINT16_MAX;

            auto props = object->FirstChildElement("properties");
            if (props != nullptr)
            {
                for(auto prop = props->FirstChildElement("property"); prop != nullptr; prop = prop->NextSiblingElement("property"))
                {
                    auto name = prop->Attribute("name");
                    if (strcmp(name, "event") == 0)
                    {
                        eventId = uint16_t(prop->UnsignedAttribute("value"));
                        break;
                    }
                }
            }

            Object o;
            o.Id        = object->UnsignedAttribute("id");
            o.EventId   = eventId;
            o.Name      = object->Attribute("name");
            o.X         = object->UnsignedAttribute("x");
            o.Y         = object->UnsignedAttribute("y");
            o.Width     = object->UnsignedAttribute("width");
            o.Height    = object->UnsignedAttribute("height");
            og.Objects.emplace_back(o);
        }
        outData.ObjectGroups.emplace_back(og);
    }

#if DEBUG_OUTPUT
    printf_s("width        : %u\n", outData.Width);
    printf_s("height       : %u\n", outData.Height);
    printf_s("tileWidth    : %u\n", outData.TileWidth);
    printf_s("tileHeight   : %u\n", outData.TileHeight);
    printf_s("infinite     : %d\n", outData.Infinite);
    printf_s("nextLayerId  : %u\n", outData.NextLayerId);
    printf_s("nextObjectId : %u\n", outData.NextObjectId);

    for(size_t i=0; i<outData.TileSets.size(); ++i)
    {
        printf_s("TileSet[%zu]\n", i);
        printf_s("  name        : %s\n", outData.TileSets[i].Name.c_str());
        printf_s("  firstChipId : %u\n", outData.TileSets[i].FirstChipId);
        printf_s("  columnCount : %u\n", outData.TileSets[i].ColumnCount);
        printf_s("  tileWidth   : %u\n", outData.TileSets[i].TileWidth);
        printf_s("  tileHeight  : %u\n", outData.TileSets[i].TileHeight);
        printf_s("  tileCount   : %u\n", outData.TileSets[i].TileCount);
        printf_s("  imageWidth  : %u\n", outData.TileSets[i].Image.Width);
        printf_s("  imageHeight : %u\n", outData.TileSets[i].Image.Height);
        printf_s("  imageSource : %s\n", outData.TileSets[i].Image.Source.c_str());

        for(size_t j=0; j<outData.TileSets[i].Tiles.size(); ++j)
        {
            printf_s("  tiles[%zu]\n", j);
            printf_s("    id           : %u\n", outData.TileSets[i].Tiles[j].Id);
            printf_s("    hasCollision : %d\n", outData.TileSets[i].Tiles[j].Prop.HasCollision);
            printf_s("    hasEvent     : %d\n", outData.TileSets[i].Tiles[j].Prop.HasEvent);
            printf_s("    hasDamage    : %d\n", outData.TileSets[i].Tiles[j].Prop.HasDamage);
            printf_s("    enableToL    : %d\n", outData.TileSets[i].Tiles[j].Prop.EnableTOL);
            printf_s("    hideBody     : %d\n", outData.TileSets[i].Tiles[j].Prop.HideBody);

            for(size_t k=0; k<outData.TileSets[i].Tiles[j].Frames.size(); ++k)
            {
                printf_s("    frames[%zu]\n", k);
                printf_s("      id       : %u\n", outData.TileSets[i].Tiles[j].Frames[k].Id);
                printf_s("      duration : %f\n", outData.TileSets[i].Tiles[j].Frames[k].Duration);
            }
        }
    }

    for(size_t i=0; i<outData.Layers.size(); ++i)
    {
        printf_s("Layers[%zu]\n", i);
        printf_s("  name   : %s\n", outData.Layers[i].Name.c_str());
        printf_s("  id     : %u\n", outData.Layers[i].Id);
        printf_s("  width  : %u\n", outData.Layers[i].Width);
        printf_s("  height : %u\n", outData.Layers[i].Height);
        printf_s("  data   :\n");
        for(size_t j=0; j<outData.Layers[i].Data.size(); ++j)
        {
            printf_s("%u,", outData.Layers[i].Data[j]);
            if (j % outData.Width == 0)
            { printf_s("\n"); }
        }
    }

    for(size_t i=0; i<outData.ObjectGroups.size(); ++i)
    {
        printf_s("ObjectGroup[%zu]\n", i);
        printf_s("  id      : %u\n", outData.ObjectGroups[i].Id);
        printf_s("  name    : %s\n", outData.ObjectGroups[i].Name.c_str());
        printf_s("  locked  : %d\n", outData.ObjectGroups[i].Locked);
        printf_s("  objects :\n");
        for(size_t j=0; j<outData.ObjectGroups[i].Objects.size(); ++j)
        {
            printf_s("  Objects[%zu]\n", j);
            printf_s("    name    : %s\n", outData.ObjectGroups[i].Objects[j].Name.c_str());
            printf_s("    id      : %u\n", outData.ObjectGroups[i].Objects[j].Id);
            printf_s("    eventId : %u\n", outData.ObjectGroups[i].Objects[j].EventId);
            printf_s("    x       : %u\n", outData.ObjectGroups[i].Objects[j].X);
            printf_s("    y       : %u\n", outData.ObjectGroups[i].Objects[j].Y);
            printf_s("    width   : %u\n", outData.ObjectGroups[i].Objects[j].Width);
            printf_s("    height  : %u\n", outData.ObjectGroups[i].Objects[j].Height);
        }
    }
#endif

    return true;
}

} // namespace

namespace asdx {

///////////////////////////////////////////////////////////////////////////////
// MapChipConverter class
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      現在のバイナリバージョンを取得します.
//-----------------------------------------------------------------------------
uint32_t MapChipConverter::GetCurrentVersion()
{ return CURRENT_VERSION; }

//-----------------------------------------------------------------------------
//      変換処理を行います.
//-----------------------------------------------------------------------------
bool MapChipConverter::Convert(const Desc& desc)
{
    if (desc.InputPath.empty() || desc.OutputPath.empty())
    {
        ELOGA("Error : Invalid Argument.");
        return false;
    }

    MapData mapData = {};
    if (!LoadMapData(desc.InputPath.c_str(), mapData))
    {
        ELOGA("Error : LoadMapData() Failed.");
        return false;
    }

    flatbuffers::FlatBufferBuilder builder(1024);

    const auto& tileSet = mapData.TileSets[0];

    std::vector<flatbuffers::Offset<asdx::res::MapChip>> dstChips;
    for(auto i=0; i<tileSet.Tiles.size(); ++i)
    {
        const auto& tile = tileSet.Tiles[i];

        std::vector<asdx::res::MapChipFrame> dstFrames;
        for(auto j=0; j<tile.Frames.size(); ++j)
        {
            dstFrames.emplace_back(
                asdx::res::MapChipFrame(tile.Frames[j].Id, tile.Frames[j].Duration * 0.001f));
        }

        auto dstChip = asdx::res::CreateMapChipDirect(
            builder,
            tile.Id,
            &dstFrames);
        dstChips.push_back(dstChip);
    }

    struct ConvTileProp
    {
        uint8_t    Flags   = 0;
        uint8_t    Prob    = 0;
        uint16_t   EventId = 0;
    };

    auto tileCount = mapData.Width * mapData.Height;

    std::vector<ConvTileProp> convProps;
    convProps.resize(tileCount);
    for(auto i=0; i<convProps.size(); ++i)
    {
        convProps[i].Flags   = 0;
        convProps[i].Prob    = 0;
        convProps[i].EventId = UINT16_MAX;
    }

    std::vector<flatbuffers::Offset<asdx::res::MapLayer>> dstLayers;
    for(auto i=0; i<mapData.Layers.size(); ++i)
    {
        for(auto j=0u; j<tileCount; ++j)
        {
            auto id = mapData.Layers[i].Data[j];
            if (id < tileSet.FirstChipId)
                continue;

            auto idx = id - tileSet.FirstChipId;
            auto itr = std::find_if(
                tileSet.Tiles.begin(),
                tileSet.Tiles.end(),
                [idx](const Tile& val){ return idx == val.Id; });

            if (itr == tileSet.Tiles.end())
                continue;

            const auto& tile = (*itr);

            uint8_t flags = 0;
            // フラグを立てる
            {
                if (tile.Prop.HasCollision)
                    flags |= TILE_FLAG_COLLISION;

                if (tile.Prop.HasEvent)
                    flags |= TILE_FLAG_EVENT;

                if (tile.Prop.HasDamage)
                    flags |= TILE_FLAG_DAMAGE;

                if (tile.Prop.SeaShip)
                    flags |= TILE_FLAG_SEA_SHIP;

                if (tile.Prop.AirShip)
                    flags |= TILE_FLAG_AIR_SHIP;

                if (tile.Prop.HideBody)
                    flags |= TILE_FLAG_HIDEBODY;
            }

            // フラグを落とす.
            {
                if (tile.Prop.NoAirShip)
                    flags &= ~TILE_FLAG_AIR_SHIP;

                if (tile.Prop.NoSeaShip)
                    flags &= ~TILE_FLAG_SEA_SHIP;
            }

            convProps[j].Flags |= flags;
            convProps[j].Prob = tile.Prop.Prob;
        }

        dstLayers.emplace_back(
            asdx::res::CreateMapLayerDirect(
                builder,
                mapData.Layers[i].Name.c_str(),
                &mapData.Layers[i].Data));
    }

    // イベントIDを仕込む
    for(auto i=0; i<mapData.ObjectGroups.size(); ++i)
    {
        const auto& group = mapData.ObjectGroups[i];
        for(auto j=0; j<group.Objects.size(); ++j)
        {
            auto& obj = group.Objects[j];

            if (obj.EventId == UINT16_MAX)
                continue;

            // 配置位置からタイルを算出.
            auto x0 = obj.X / mapData.TileWidth;
            auto y0 = obj.Y / mapData.TileHeight;

            auto x1 = uint32_t((float(obj.X + obj.Width)  / float(mapData.TileWidth) ) + 0.5f);
            auto y1 = uint32_t((float(obj.Y + obj.Height) / float(mapData.TileHeight)) + 0.5f);

            for(auto y=y0; y<y1; ++y)
            {
                for(auto x=x0; x<x1; ++x)
                {
                    auto tileId = y * mapData.Width + x;
                    if (tileId >= convProps.size())
                        continue;

                    // タイルがイベントを持つかどうかチェック.
                    if (!(convProps[tileId].Flags & TILE_FLAG_EVENT))
                        continue;

                    // タイルにイベントIDを仕込む.
                    convProps[tileId].EventId = obj.EventId;
                }
            }
        }
    }

    std::vector<asdx::res::MapTileProp> dstProps;
    for(auto i=0; i<convProps.size(); ++i)
    {
        dstProps.emplace_back(
            asdx::res::MapTileProp(
                convProps[i].Flags,
                convProps[i].Prob,
                convProps[i].EventId)
        );
    }

    auto tileRows   = tileSet.TileCount / tileSet.ColumnCount;
    auto tileCols   = tileSet.ColumnCount;
    auto chipWidth  = mapData.TileWidth;
    auto chipHeight = mapData.TileHeight;
    assert(mapData.TileSets[0].Image.Width  / mapData.TileWidth  == tileCols);
    assert(mapData.TileSets[0].Image.Height / mapData.TileHeight == tileRows);

    asdx::res::Uint2 mapCount    = {mapData.Width, mapData.Height};
    asdx::res::Uint2 chipCount   = {tileCols, tileRows};
    asdx::res::Uint2 chipSize    = {chipWidth, chipHeight};
    asdx::res::Uint2 textureSize = {tileSet.Image.Width, tileSet.Image.Height};

    std::filesystem::path p = tileSet.Image.Source.c_str();
    std::string texturePath = "textures\\" + p.filename().replace_extension(".txb").string();

    auto firstChipId = tileSet.FirstChipId;

#if DEBUG_OUTPUT
    for(size_t i=0; i<convProps.size(); ++i)
    {
        auto x = i % mapData.Width;
        auto y = i / mapData.Width;

        printf_s("convProps[%zu]<%u, %u> (", i, x, y);
        for(size_t j=0; j<mapData.Layers.size(); ++j)
        {
            printf_s("%u", mapData.Layers[j].Data[i]);
            if (j != mapData.Layers.size() - 1)
            { printf_s(", "); }
        }
        printf_s(")\n");

        printf_s("  flags   : 0x%x\n", convProps[i].Flags);
        printf_s("  eventId : %u\n", convProps[i].EventId);
    }

    printf_s("tileRows : %u\n", tileRows);
    printf_s("tileCols : %u\n", tileCols);
#endif

    // Binary出力.
    {
        auto bin = asdx::res::CreateMapChipBinaryDirect(
            builder,
            CURRENT_VERSION,
            &mapCount,
            &chipCount,
            &chipSize,
            &textureSize,
            texturePath.c_str(),
            firstChipId,
            &dstLayers,
            &dstProps,
            &dstChips);

        builder.Finish(bin);

        auto buf =builder.GetBufferPointer();
        auto size = builder.GetSize();

        FILE* fp = nullptr;
        auto err = fopen_s(&fp, desc.OutputPath.c_str(), "wb");
        if (err != 0)
        {
            ELOGA("Error : Output File Open Failed. path = %s, errcode = 0x%x", desc.OutputPath.c_str(), err);
            return false;
        }

        fwrite(buf, size, 1, fp);
        fclose(fp);
    }

    return true;
}

} // namespace asdx
