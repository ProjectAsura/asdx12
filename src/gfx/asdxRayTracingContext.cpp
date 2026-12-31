//-----------------------------------------------------------------------------
// File : asdxRayTracingContext.cpp
// Desc : Ray Tracing Context
// Copyright(c) Project Asura. All right reserved.
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Includes
//-----------------------------------------------------------------------------
#include <cassert>
#include <cstring>
#include <string>
#include <fnd/asdxLogger.h>
#include <fnd/asdxPath.h>
#include <gfx/asdxRayTracingContext.h>
#include <gfx/asdxDescriptorHeap.h>
#include <gfx/asdxDevice.h>
#include <gfx/asdxTexture.h>
#include <gfx/asdxTextureManager.h>
#include <res/asdxResMaterial.h>



namespace asdx {

static_assert(sizeof(asdx::ResMaterialBasicParam) == 48, "Unexpected basic material parameter layout.");

///////////////////////////////////////////////////////////////////////////////
// RayTracingContext class
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      デストラクタです.
//-----------------------------------------------------------------------------
RayTracingContext::~RayTracingContext()
{ Reset(); }

//-----------------------------------------------------------------------------
//      リセット処理を行います.
//-----------------------------------------------------------------------------
void RayTracingContext::Reset()
{
    ResetBuildResources();

    for(size_t i=0; i<m_Models.size(); ++i)
    { m_Models[i].Reset(); }
    m_Models.clear();
    m_Models.shrink_to_fit();
}

//-----------------------------------------------------------------------------
//      ビルド済みリソースを解放します.
//-----------------------------------------------------------------------------
void RayTracingContext::ResetBuildResources()
{
    m_Tlas.Term();

    m_TlasSRV.Reset();

    for(size_t i=0; i<m_Blas.size(); ++i)
    { m_Blas[i].Term(); }
    m_Blas.clear();
    m_Blas.shrink_to_fit();

    for(size_t i=0; i<m_MeshSRVs.size(); ++i)
    { m_MeshSRVs[i].Reset(); }
    m_MeshSRVs.clear();
    m_MeshSRVs.shrink_to_fit();

    m_InstanceTables.Term();
    m_MaterialTables.Term();

    for(size_t i=0; i<m_Materials.size(); ++i)
    { m_Materials[i].Reset(); }
    m_Materials.clear();
    m_Materials.shrink_to_fit();

    m_ModelMeshOffsets.clear();
    m_ModelMeshOffsets.shrink_to_fit();
    m_ModelMaterialOffsets.clear();
    m_ModelMaterialOffsets.shrink_to_fit();
}

//-----------------------------------------------------------------------------
//      モデルを追加します.
//-----------------------------------------------------------------------------
void RayTracingContext::AddModel(const ModelHolder& model)
{ m_Models.push_back(model); }

//-----------------------------------------------------------------------------
//      高速化機構をビルドします.
//-----------------------------------------------------------------------------
bool RayTracingContext::Build(ID3D12GraphicsCommandList4* pCmd)
{
    if (pCmd == nullptr || m_Models.empty())
    {
        ELOGA("Error : Invalid Argument.");
        return false;
    }

    ResetBuildResources();

    std::vector<D3D12_RAYTRACING_INSTANCE_DESC> instances;
    std::vector<RayTracingInstanceData>         instanceData;

    bool isSuccess = false;
    do
    {
        if (!CreateMeshSRVs())
            break;
        if (!CreateMaterialTable())
            break;
        if (!BuildBLAS(pCmd, instances, instanceData))
            break;
        if (!CreateInstanceTable(instanceData))
            break;
        if (!BuildTLAS(pCmd, instances))
            break;

        isSuccess = true;
    } while (false);

    if (!isSuccess)
    {
        ResetBuildResources();
        return false;
    }

    return true;
}

//-----------------------------------------------------------------------------
//      各メッシュのバインドレスSRVを生成します.
//-----------------------------------------------------------------------------
bool RayTracingContext::CreateMeshSRVs()
{
    auto pDevice         = GetD3D12Device();
    auto pDescriptorHeap = GetResourceDescriptorHeap();
    if (pDevice == nullptr || pDescriptorHeap == nullptr)
    {
        ELOGA("Error : Graphics device or resource descriptor heap is invalid.");
        return false;
    }

    size_t meshCount = 0;
    for(size_t i=0; i<m_Models.size(); ++i)
    {
        const auto pModel = m_Models[i].GetResource();
        if (pModel == nullptr)
        {
            ELOGA("Error : Model[%zu] is invalid.", i);
            return false;
        }
        meshCount += pModel->GetMeshCount();
    }

    m_MeshSRVs.reserve(meshCount);
    m_ModelMeshOffsets.reserve(m_Models.size());
    for(size_t i=0; i<m_Models.size(); ++i)
    {
        const auto* pModel = m_Models[i].GetResource();
        m_ModelMeshOffsets.push_back(m_MeshSRVs.size());

        for(size_t j=0; j<pModel->GetMeshCount(); ++j)
        {
            const auto& mesh = pModel->GetMesh(j);

            auto pVertexBuffer   = mesh.GetPositions    ().GetResource();
            auto pNormalBuffer   = mesh.GetNormals      ().GetResource();
            auto pTexCoordBuffer = mesh.GetTexCoords    ().GetResource();
            auto pIndexBuffer    = mesh.GetVertexIndices().GetResource();

            if (pVertexBuffer == nullptr 
             || pIndexBuffer  == nullptr
             || mesh.GetVertexCount() == 0 
             || mesh.GetIndexCount () == 0)
            {
                ELOGA("Error : Model[%zu] Mesh[%zu] has invalid vertex or index data.", i, j);
                return false;
            }

            auto descriptorHandle = pDescriptorHeap->Alloc(4);
            if (!descriptorHandle.IsValid())
            {
                ELOGA("Error : Resource descriptor allocation failed.");
                return false;
            }
            m_MeshSRVs.emplace_back(DescriptorHolder::HEAP_RES, descriptorHandle);

            {
                D3D12_SHADER_RESOURCE_VIEW_DESC viewDesc = {};
                viewDesc.Format                     = DXGI_FORMAT_UNKNOWN;
                viewDesc.ViewDimension              = D3D12_SRV_DIMENSION_BUFFER;
                viewDesc.Shader4ComponentMapping    = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
                viewDesc.Buffer.FirstElement        = 0;
                viewDesc.Buffer.NumElements         = mesh.GetVertexCount();
                viewDesc.Buffer.StructureByteStride = sizeof(Vector3);
                viewDesc.Buffer.Flags               = D3D12_BUFFER_SRV_FLAG_NONE;

                pDevice->CreateShaderResourceView(pVertexBuffer, &viewDesc, m_MeshSRVs.back().GetHandleCPU());
            }

            if (pNormalBuffer != nullptr)
            {
                D3D12_SHADER_RESOURCE_VIEW_DESC viewDesc = {};
                viewDesc.Format                     = DXGI_FORMAT_UNKNOWN;
                viewDesc.ViewDimension              = D3D12_SRV_DIMENSION_BUFFER;
                viewDesc.Shader4ComponentMapping    = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
                viewDesc.Buffer.FirstElement        = 0;
                viewDesc.Buffer.NumElements         = mesh.GetVertexCount();
                viewDesc.Buffer.StructureByteStride = sizeof(Vector3);
                viewDesc.Buffer.Flags               = D3D12_BUFFER_SRV_FLAG_NONE;

                pDevice->CreateShaderResourceView(pNormalBuffer, &viewDesc, m_MeshSRVs.back().GetHandleCPU(1));
            }

            if (pTexCoordBuffer != nullptr)
            {
                D3D12_SHADER_RESOURCE_VIEW_DESC viewDesc = {};
                viewDesc.Format                     = DXGI_FORMAT_UNKNOWN;
                viewDesc.ViewDimension              = D3D12_SRV_DIMENSION_BUFFER;
                viewDesc.Shader4ComponentMapping    = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
                viewDesc.Buffer.FirstElement        = 0;
                viewDesc.Buffer.NumElements         = mesh.GetVertexCount();
                viewDesc.Buffer.StructureByteStride = sizeof(Vector2);
                viewDesc.Buffer.Flags               = D3D12_BUFFER_SRV_FLAG_NONE;

                pDevice->CreateShaderResourceView(pTexCoordBuffer, &viewDesc, m_MeshSRVs.back().GetHandleCPU(2));
            }

            {
                D3D12_SHADER_RESOURCE_VIEW_DESC viewDesc = {};
                viewDesc.Format                     = DXGI_FORMAT_UNKNOWN;
                viewDesc.ViewDimension              = D3D12_SRV_DIMENSION_BUFFER;
                viewDesc.Shader4ComponentMapping    = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
                viewDesc.Buffer.FirstElement        = 0;
                viewDesc.Buffer.NumElements         = mesh.GetIndexCount();
                viewDesc.Buffer.StructureByteStride = sizeof(uint32_t);
                viewDesc.Buffer.Flags               = D3D12_BUFFER_SRV_FLAG_NONE;

                pDevice->CreateShaderResourceView(pIndexBuffer, &viewDesc, m_MeshSRVs.back().GetHandleCPU(3));
            }
        }
    }

    return true;
}

//-----------------------------------------------------------------------------
//      マテリアルを読み込み，GPUテーブルを生成します.
//-----------------------------------------------------------------------------
bool RayTracingContext::CreateMaterialTable()
{
    std::vector<BasicMaterialData> materialData;
    m_ModelMaterialOffsets.reserve(m_Models.size());

    auto& textureMgr = TextureManager::Instance();

    // 未設定テクスチャの参照先として，TextureManagerの既定テクスチャを取得します.
    auto defaultBaseColor   = textureMgr.GetOrCreate("default.BaseColor");
    auto defaultNormal      = textureMgr.GetOrCreate("default.Normal");
    auto defaultOrm         = textureMgr.GetOrCreate("default.Orm");
    auto defaultEmissive    = textureMgr.GetOrCreate("default.TransparentBlack");
    assert(defaultBaseColor.IsValid());
    assert(defaultNormal   .IsValid());
    assert(defaultOrm      .IsValid());
    assert(defaultEmissive .IsValid());

    const auto defaultBaseColorIndex = defaultBaseColor.GetResource()->GetBindlessIndex();
    const auto defaultNormalIndex    = defaultNormal   .GetResource()->GetBindlessIndex();
    const auto defaultOrmIndex       = defaultOrm      .GetResource()->GetBindlessIndex();
    const auto defaultEmissiveIndex  = defaultEmissive .GetResource()->GetBindlessIndex();
    assert(defaultBaseColorIndex != UINT32_MAX);
    assert(defaultNormalIndex    != UINT32_MAX);
    assert(defaultOrmIndex       != UINT32_MAX);
    assert(defaultEmissiveIndex  != UINT32_MAX);

    // マテリアル未指定のメッシュが参照するため，無効マテリアルをテーブルの0番に置きます.
    ResMaterialBasicParam defaultParams = {};
    BasicMaterialData invalidMaterial = {};
    invalidMaterial.BaseColor      = defaultParams.BaseColor;
    invalidMaterial.Orm            = defaultParams.Orm;
    invalidMaterial.Ior            = defaultParams.Ior;
    invalidMaterial.Emissive       = defaultParams.Emissive;
    invalidMaterial.AlphaCutOff    = defaultParams.AlphaCutOff;
    invalidMaterial.BaseColorMap   = defaultBaseColorIndex;
    invalidMaterial.NormalMap      = defaultNormalIndex;
    invalidMaterial.OrmMap         = defaultOrmIndex;
    invalidMaterial.EmissiveMap    = defaultEmissiveIndex;
    materialData.push_back(invalidMaterial);

    for(size_t modelIndex=0; modelIndex<m_Models.size(); ++modelIndex)
    {
        const auto pModel = m_Models[modelIndex].GetResource();
        if (pModel == nullptr)
        {
            ELOGA("Error : Model[%zu] is invalid.", modelIndex);
            return false;
        }

        m_ModelMaterialOffsets.push_back(materialData.size());
        const auto sourcePath = pModel->GetSourcePath();
        if (pModel->GetMaterialCount() > 0 && sourcePath.IsNullOrEmpty())
        {
            ELOGA("Error : Model[%zu] has materials but no source path.", modelIndex);
            return false;
        }

        for(size_t materialIndex=0; materialIndex<pModel->GetMaterialCount(); ++materialIndex)
        {
            const auto materialName = pModel->FindName(pModel->GetMaterial(materialIndex));
            if (materialName.IsNullOrEmpty())
            {
                ELOGA("Error : Model[%zu] Material[%zu] name is invalid.", modelIndex, materialIndex);
                return false;
            }

            // モデルファイルの隣にあるmaterialsフォルダーから，マテリアル名.mtbを読み込みます.
            const auto materialPath = (
                fs::path(sourcePath.c_str()).parent_path()
                / "materials"
                / (std::string(materialName.c_str()) + ".mtb")).string();
            auto materialHolder = MaterialManager::Instance().GetOrCreate(
                materialPath.c_str(), MATERIAL_FLAG_NO_CBV);
            if (!materialHolder.IsValid())
            {
                ELOGA("Error : Material[%zu] load failed. path = %s", materialIndex, materialPath.c_str());
                return false;
            }

            m_Materials.emplace_back();
            m_Materials.back().Swap(materialHolder);
            const auto pMaterial = m_Materials.back().GetResource();
            if (pMaterial == nullptr
             || pMaterial->GetParams() == nullptr
             || pMaterial->GetParamsSize() < sizeof(ResMaterialBasicParam))
            {
                ELOGA("Error : Material[%zu] has invalid basic parameters.", materialIndex);
                return false;
            }

            ResMaterialBasicParam params = {};
            std::memcpy(&params, pMaterial->GetParams(), sizeof(params));

            BasicMaterialData data = {};
            data.BaseColor      = params.BaseColor;
            data.Orm            = params.Orm;
            data.Ior            = params.Ior;
            data.Emissive       = params.Emissive;
            data.AlphaCutOff    = params.AlphaCutOff;

            // スロット未定義・無効なテクスチャは，マップの用途に対応する既定値へ置き換えます.
            auto getTextureIndex = [pMaterial](uint32_t index, BindlessIndex defaultIndex)
            {
                if (index >= pMaterial->GetTextureCount())
                    return defaultIndex;
                const auto pTexture = pMaterial->GetTexture(index).GetResource();
                if (pTexture == nullptr)
                    return defaultIndex;
                const auto textureIndex = pTexture->GetBindlessIndex();
                return (textureIndex != UINT32_MAX) ? textureIndex : defaultIndex;
            };
            data.BaseColorMap = getTextureIndex(0, defaultBaseColorIndex);
            data.NormalMap    = getTextureIndex(1, defaultNormalIndex);
            data.OrmMap       = getTextureIndex(2, defaultOrmIndex);
            data.EmissiveMap  = getTextureIndex(3, defaultEmissiveIndex);
            materialData.push_back(data);
        }
    }

    if (!m_MaterialTables.Init(
        materialData.size(),
        sizeof(BasicMaterialData),
        D3D12_RESOURCE_STATE_COMMON,
        BUFFER_OPTION_SRV))
    {
        ELOGA("Error : Material table initialization failed.");
        return false;
    }

    auto pData = m_MaterialTables.MapAs<BasicMaterialData>();
    if (pData == nullptr)
    {
        ELOGA("Error : Material table mapping failed.");
        return false;
    }
    std::memcpy(pData, materialData.data(), sizeof(BasicMaterialData) * materialData.size());
    m_MaterialTables.Unmap();
    return true;
}

//-----------------------------------------------------------------------------
//      BLASとTLASインスタンス情報を生成します.
//-----------------------------------------------------------------------------
bool RayTracingContext::BuildBLAS
(
    ID3D12GraphicsCommandList4*                     pCmd,
    std::vector<D3D12_RAYTRACING_INSTANCE_DESC>&    instances,
    std::vector<RayTracingInstanceData>&            instanceData
)
{
    for(size_t i=0; i<m_Models.size(); ++i)
    {
        const auto pModel = m_Models[i].GetResource();
        const auto geometryDescs = pModel->GetGeometryDescs();
        for(size_t j=0; j<pModel->GetMeshBatchCount(); ++j)
        {
            const auto batch = pModel->GetMeshBatch(j);
            if (batch.Meshes.empty() && batch.Instances.empty())
                continue;

            if (batch.Meshes.empty() || batch.Instances.empty())
            {
                ELOGA("Error : Model[%zu] Batch[%zu] has no meshes or instances.", i, j);
                return false;
            }

            std::vector<D3D12_RAYTRACING_GEOMETRY_DESC> batchGeometryDescs;
            batchGeometryDescs.reserve(batch.Meshes.size());
            for(size_t k=0; k<batch.Meshes.size(); ++k)
            {
                const auto meshIndex = batch.Meshes[k];
                if (meshIndex >= geometryDescs.size())
                {
                    ELOGA("Error : Model[%zu] Batch[%zu] has an invalid mesh index.", i, j);
                    return false;
                }
                batchGeometryDescs.push_back(geometryDescs[meshIndex]);
            }

            m_Blas.emplace_back();
            D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS blasInputs = {};
            blasInputs.Type           = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL;
            blasInputs.Flags          = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_TRACE;
            blasInputs.NumDescs       = UINT(batchGeometryDescs.size());
            blasInputs.pGeometryDescs = batchGeometryDescs.data();

            const auto blasIndex = m_Blas.size() - 1;
            if (!m_Blas[blasIndex].Init(pCmd, &blasInputs))
            {
                ELOGA("Error : BLAS[%zu] Init Failed.", blasIndex);
                return false;
            }

            for(size_t k=0; k<batch.Instances.size(); ++k)
            {
                if (instanceData.size() >= (1u << 24))
                {
                    ELOGA("Error : Instance data index exceeds the InstanceID limit.");
                    return false;
                }
                if (batch.Meshes.size() > UINT32_MAX - instanceData.size())
                {
                    ELOGA("Error : Instance data count exceeds the supported range.");
                    return false;
                }

                // InstanceIDをインスタンスデータの先頭要素に対応させ，シェーダーから参照できるようにします.
                D3D12_RAYTRACING_INSTANCE_DESC instanceDesc = {};
                std::memcpy(instanceDesc.Transform, batch.Instances[k].Transform.m, sizeof(instanceDesc.Transform));
                instanceDesc.InstanceID                          = UINT(instanceData.size());
                instanceDesc.InstanceMask                        = 0xFF;
                instanceDesc.InstanceContributionToHitGroupIndex = 0;
                instanceDesc.Flags                               = D3D12_RAYTRACING_INSTANCE_FLAG_NONE;
                instanceDesc.AccelerationStructure               = m_Blas[blasIndex].GetGpuAddress();
                instances.push_back(instanceDesc);

                for(size_t meshSlot=0; meshSlot<batch.Meshes.size(); ++meshSlot)
                {
                    const auto  meshIndex  = batch.Meshes[meshSlot];
                    const auto& mesh       = pModel->GetMesh(meshIndex);
                    const auto& descriptor = m_MeshSRVs[m_ModelMeshOffsets[i] + meshIndex];

                    // 法線は必須バッファとして検証し，テクスチャ座標が無い場合のみUINT32_MAXを番兵値にします.
                    RayTracingInstanceData data = {};
                    data.PositionBuffer = descriptor.GetIndex();

                    const auto pNormalBuffer = mesh.GetNormals().GetResource();
                    assert(pNormalBuffer != nullptr);
                    data.NormalBuffer = descriptor.GetIndex(1);
                    assert(data.NormalBuffer != UINT32_MAX);

                    const auto pTexCoordBuffer = mesh.GetTexCoords().GetResource();
                    if (pTexCoordBuffer != nullptr)
                    {
                        data.TexCoordBuffer = descriptor.GetIndex(2);
                        assert(data.TexCoordBuffer != UINT32_MAX);
                    }
                    else
                    {
                        data.TexCoordBuffer = UINT32_MAX;
                    }

                    data.VertexIndexBuffer = descriptor.GetIndex(3);

                    // マテリアル未指定時は，CreateMaterialTableで先頭に置いた無効マテリアルを参照します.
                    data.MaterialIndex = 0;

                    const auto materialId = mesh.GetMaterialId();
                    if (materialId != UINT32_MAX)
                    {
                        if (materialId >= pModel->GetMaterialCount())
                        {
                            ELOGA("Error : Model[%zu] Mesh[%zu] has an invalid material index.", i, meshIndex);
                            return false;
                        }

                        const auto materialIndex = m_ModelMaterialOffsets[i] + materialId;
                        if (materialIndex > m_Materials.size() || materialIndex > UINT32_MAX)
                        {
                            ELOGA("Error : Model[%zu] Mesh[%zu] material table index is out of range.", i, meshIndex);
                            return false;
                        }
                        data.MaterialIndex = uint32_t(materialIndex);
                    }
                    instanceData.push_back(data);
                }
            }
        }
    }

    if (instances.empty() || instanceData.empty())
    {
        ELOGA("Error : No mesh instances were found.");
        return false;
    }

    return true;
}

//-----------------------------------------------------------------------------
//      インスタンステーブルを生成します.
//-----------------------------------------------------------------------------
bool RayTracingContext::CreateInstanceTable(
    const std::vector<RayTracingInstanceData>& instanceData
)
{
    if (!m_InstanceTables.Init(
        instanceData.size(),
        sizeof(RayTracingInstanceData),
        D3D12_RESOURCE_STATE_COMMON,
        BUFFER_OPTION_SRV))
    {
        ELOGA("Error : Instance data buffer initialization failed.");
        return false;
    }

    auto pInstanceData = m_InstanceTables.MapAs<RayTracingInstanceData>();
    if (pInstanceData == nullptr)
    {
        ELOGA("Error : Instance data buffer mapping failed.");
        return false;
    }
    std::memcpy(pInstanceData, instanceData.data(), sizeof(RayTracingInstanceData) * instanceData.size());
    m_InstanceTables.Unmap();
    return true;
}

//-----------------------------------------------------------------------------
//      TLASを生成します.
//-----------------------------------------------------------------------------
bool RayTracingContext::BuildTLAS(
    ID3D12GraphicsCommandList4*                         pCmd,
    const std::vector<D3D12_RAYTRACING_INSTANCE_DESC>&  instances
)
{
    ByteAddressBuffer uploadBuffer;
    const auto instanceBufferSize = sizeof(D3D12_RAYTRACING_INSTANCE_DESC) * instances.size();
    if (!uploadBuffer.Init(instanceBufferSize, D3D12_RESOURCE_STATE_COMMON, BUFFER_OPTION_NONE))
    {
        ELOGA("Error : TLAS instance buffer initialization failed.");
        return false;
    }

    auto pTlasInstanceData = uploadBuffer.Map();
    if (pTlasInstanceData == nullptr)
    {
        ELOGA("Error : TLAS instance buffer mapping failed.");
        return false;
    }
    std::memcpy(pTlasInstanceData, instances.data(), instanceBufferSize);
    uploadBuffer.Unmap();

    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS tlasInputs = {};
    tlasInputs.Type          = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL;
    tlasInputs.Flags         = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_TRACE;
    tlasInputs.NumDescs      = UINT(instances.size());
    tlasInputs.DescsLayout   = D3D12_ELEMENTS_LAYOUT_ARRAY;
    tlasInputs.InstanceDescs = uploadBuffer.GetGpuAddress();

    if (!m_Tlas.Init(pCmd, &tlasInputs))
    {
        ELOGA("Error : TLAS Init Failed.");
        return false;
    }

    if (!asdx::CreateTlasSRV(m_Tlas.GetGpuAddress(), m_TlasSRV))
    {
        ELOGA("Error : TLAS SRV Init Failed.");
        return false;
    }

    return true;
}

//-----------------------------------------------------------------------------
//     モデルを取得します. 
//-----------------------------------------------------------------------------
const std::vector<ModelHolder>& RayTracingContext::GetModels() const
{ return m_Models; }

//-----------------------------------------------------------------------------
//      BLAS を取得します.
//-----------------------------------------------------------------------------
const std::vector<AccelerationStructure>& RayTracingContext::GetBlas() const
{ return m_Blas; }

//-----------------------------------------------------------------------------
//      TLAS を取得します.
//-----------------------------------------------------------------------------
const AccelerationStructure& RayTracingContext::GetTlas() const
{ return m_Tlas; }

//-----------------------------------------------------------------------------
//      TLAS用SRVを取得します.
//-----------------------------------------------------------------------------
const DescriptorHolder& RayTracingContext::GetTlasSRV() const
{ return m_TlasSRV; }

//-----------------------------------------------------------------------------
//      インスタンステーブルを取得します
//-----------------------------------------------------------------------------
const StructuredBuffer& RayTracingContext::GetInstanceTables() const
{ return m_InstanceTables; }

//-----------------------------------------------------------------------------
//      マテリアルテーブルを取得します.
//-----------------------------------------------------------------------------
const StructuredBuffer& RayTracingContext::GetMaterialTables() const
{ return m_MaterialTables; }

//-----------------------------------------------------------------------------
//      デバッグ名を設定します.
//-----------------------------------------------------------------------------
void RayTracingContext::SetName(LPCWSTR name)
{ 
    m_Tlas.SetName(name);

    for(size_t i=0; i<m_Blas.size(); ++i)
    {
        wchar_t tag[256] = {};
        swprintf_s(tag, L"%s_Blas[%llu]", name, i);
        m_Blas[i].SetName(tag);
    }

    {
        wchar_t tag[256] = {};
        swprintf_s(tag, L"%s_InstanceTable", name);
        m_InstanceTables.SetName(tag);
    }

    {
        wchar_t tag[256] = {};
        swprintf_s(tag, L"%s_MaterialTable", name);
        m_MaterialTables.SetName(tag);
    }
}

} // namespace asdx
