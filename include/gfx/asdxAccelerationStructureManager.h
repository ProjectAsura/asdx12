//-----------------------------------------------------------------------------
// File : asdxAccelerationStructureManager.h
// Desc : Ray Tracing Acceleration Structure Manager.
// Copyright(c) Project Asura. All right reserved.
//-----------------------------------------------------------------------------
#pragma once

//-----------------------------------------------------------------------------
// Includes
//-----------------------------------------------------------------------------
#include <cstdint>
#include <gfx/asdxBuffer.h>
#include <gfx/asdxMaterialManager.h>
#include <gfx/asdxModelManager.h>


namespace asdx {

using BindlessIndex = uint32_t;

///////////////////////////////////////////////////////////////////////////////
// AccelerationStructureInstanceData
// TLASのInstanceIDを先頭として，BLASのジオメトリ順に参照するデータです.
///////////////////////////////////////////////////////////////////////////////
struct AccelerationStructureInstanceData
{
    BindlessIndex   PositionBuffer;         //!< 位置座標バッファ.
    BindlessIndex   NormalBuffer;           //!< 法線バッファ.
    BindlessIndex   TexCoordBuffer;         //!< テクスチャ座標バッファ.
    BindlessIndex   VertexIndexBuffer;      //!< 頂点インデックスバッファ.
    uint32_t        MaterialIndex;          //!< マテリアル番号.
    uint32_t        Reserved;
};

///////////////////////////////////////////////////////////////////////////////
// BasicMaterialData structure
///////////////////////////////////////////////////////////////////////////////
struct BasicMaterialData
{
    Vector4         BaseColor;      //!< ベースカラーとアルファ値.
    Vector3         Orm;            //!< オクルージョン/ ラフネス/ メタルネス.
    float           Ior;            //!< 屈折率.
    Vector3         Emissive;       //!< エミッシブ.
    float           AlphaCutOff;    //!< アルファテスト値.
    BindlessIndex   BaseColorMap;   //!< ベースカラーマップ.
    BindlessIndex   NormalMap;      //!< 法線マップ.
    BindlessIndex   OrmMap;         //!< オクルージョン/ ラフネス/ メタルネスマップ.
    BindlessIndex   EmissiveMap;    //!< エミッシブマップ.
};

///////////////////////////////////////////////////////////////////////////////
// AccelerationStructureManager
///////////////////////////////////////////////////////////////////////////////
class AccelerationStructureManager
{
public:
    //-------------------------------------------------------------------------
    //! @brief      コンストラクタです.
    //-------------------------------------------------------------------------
    AccelerationStructureManager() = default;

    //-------------------------------------------------------------------------
    //! @brief      デストラクタです.
    //-------------------------------------------------------------------------
    ~AccelerationStructureManager();

    //-------------------------------------------------------------------------
    //! @brief      解放処理を行います.
    //-------------------------------------------------------------------------
    void Reset();

    //-------------------------------------------------------------------------
    //! @brief      モデルを追加します.
    //-------------------------------------------------------------------------
    void AddModel(const ModelHolder& model);

    //-------------------------------------------------------------------------
    //! @brief      ビルドします.
    //-------------------------------------------------------------------------
    bool Build(ID3D12GraphicsCommandList4* pCmd);

    //-------------------------------------------------------------------------
    //! @brief      モデルを取得します.
    //-------------------------------------------------------------------------
    const std::vector<ModelHolder>& GetModels() const;

    //-------------------------------------------------------------------------
    //! @brief      Bottom Level Accelaration Structure を取得します.
    //-------------------------------------------------------------------------
    const std::vector<AccelerationStructure>& GetBLAS() const;

    //-------------------------------------------------------------------------
    //! @brief      Top Level Acceleration Structure を取得します.
    //-------------------------------------------------------------------------
    const AccelerationStructure& GetTLAS() const;

    //-------------------------------------------------------------------------
    //! @brief      インスタンステーブルを取得します.
    //-------------------------------------------------------------------------
    const StructuredBuffer& GetInstanceTables() const;

    //-------------------------------------------------------------------------
    //! @brief      マテリアルテーブルを取得します.
    //-------------------------------------------------------------------------
    const StructuredBuffer& GetMaterialTables() const;

private:
    //=========================================================================
    // private variabbles.
    //=========================================================================
    AccelerationStructure                 m_TLAS;
    std::vector<AccelerationStructure>    m_BLAS;
    std::vector<ModelHolder>              m_Models;
    std::vector<MaterialHolder>           m_Materials;
    StructuredBuffer                      m_InstanceTables;
    StructuredBuffer                      m_MaterialTables;
    std::vector<DescriptorHolder>         m_MeshSRVs;
    std::vector<size_t>                   m_ModelMeshOffsets;
    std::vector<size_t>                   m_ModelMaterialOffsets;

    //=========================================================================
    // private methods.
    //=========================================================================

    //-------------------------------------------------------------------------
    //! @brief      ビルド済みリソースを解放します.
    //-------------------------------------------------------------------------
    void ResetBuildResources();

    //-------------------------------------------------------------------------
    //! @brief      メッシュのSRVを生成します.
    //-------------------------------------------------------------------------
    bool CreateMeshSRVs();

    //-------------------------------------------------------------------------
    //! @brief      マテリアルを読み込み，テーブルを生成します.
    //-------------------------------------------------------------------------
    bool CreateMaterialTable();

    //-------------------------------------------------------------------------
    //! @brief      BLASを構築します.
    //-------------------------------------------------------------------------
    bool BuildBLAS(
        ID3D12GraphicsCommandList4* pCmd,
        std::vector<D3D12_RAYTRACING_INSTANCE_DESC>& instances,
        std::vector<AccelerationStructureInstanceData>& instanceData);

    //-------------------------------------------------------------------------
    //! @brief      インタンステーブルを生成します.
    //-------------------------------------------------------------------------
    bool CreateInstanceTable(
        const std::vector<AccelerationStructureInstanceData>& instanceData);

    //-------------------------------------------------------------------------
    //! @brief      TLASを構築します.
    //-------------------------------------------------------------------------
    bool BuildTLAS(
        ID3D12GraphicsCommandList4* pCmd,
        const std::vector<D3D12_RAYTRACING_INSTANCE_DESC>& instances);
};

} // namespace asdx
