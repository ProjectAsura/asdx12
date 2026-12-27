//-----------------------------------------------------------------------------
// File : asdxAccelerationStructureManager.cpp
// Desc : Ray Tracing Acceleration Structure Manager.
// Copyright(c) Project Asura. All right reserved.
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Includes
//-----------------------------------------------------------------------------
#include <cstring>
#include <fnd/asdxLogger.h>
#include <gfx/asdxAccelerationStructureManager.h>


namespace asdx {

///////////////////////////////////////////////////////////////////////////////
// AccelerationstructureMangaer class
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
//      デストラクタです.
//-----------------------------------------------------------------------------
AccelerationStructureManager::~AccelerationStructureManager()
{ Reset(); }

//-----------------------------------------------------------------------------
//      リセット処理を行います.
//-----------------------------------------------------------------------------
void AccelerationStructureManager::Reset()
{
    m_TLAS.Term();

    for(size_t i=0; i<m_BLAS.size(); ++i)
    { m_BLAS[i].Term(); }
    m_BLAS.clear();
    m_BLAS.shrink_to_fit();

    for(size_t i=0; i<m_Models.size(); ++i)
    { m_Models[i].Reset(); }
    m_Models.clear();
    m_Models.shrink_to_fit();
}

//-----------------------------------------------------------------------------
//      モデルを追加します.
//-----------------------------------------------------------------------------
void AccelerationStructureManager::AddModel(const ModelHolder& model)
{ m_Models.push_back(model); }

//-----------------------------------------------------------------------------
//      高速化機構をビルドします.
//-----------------------------------------------------------------------------
bool AccelerationStructureManager::Build(ID3D12GraphicsCommandList4* pCmd)
{
    if (pCmd == nullptr || m_Models.empty())
    {
        ELOGA("Error : Invalid Argument.");
        return false;
    }

    std::vector<D3D12_RAYTRACING_INSTANCE_DESC> instances;

    for(size_t i=0; i<m_Models.size(); ++i)
    {
        const auto* pModel = m_Models[i].GetResource();
        if (pModel == nullptr)
        {
            ELOGA("Error : Model[%zu] is invalid.", i);
            return false;
        }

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

            m_BLAS.emplace_back();
            D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS blasInputs = {};
            blasInputs.Type           = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL;
            blasInputs.Flags          = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_TRACE;
            blasInputs.NumDescs       = UINT(batchGeometryDescs.size());
            blasInputs.pGeometryDescs = batchGeometryDescs.data();

            const auto blasIndex = m_BLAS.size() - 1;
            if (!m_BLAS[blasIndex].Init(pCmd, &blasInputs, BUFFER_OPTION_NONE))
            {
                ELOGA("Error : BLAS[%zu] Init Failed.", blasIndex);
                return false;
            }

            for(size_t k=0; k<batch.Instances.size(); ++k)
            {
                if (instances.size() >= (1u << 24))
                {
                    ELOGA("Error : TLAS instance count exceeds the InstanceID limit.");
                    return false;
                }

                D3D12_RAYTRACING_INSTANCE_DESC instanceDesc = {};
                std::memcpy(instanceDesc.Transform, batch.Instances[k].Transform.m, sizeof(instanceDesc.Transform));
                instanceDesc.InstanceID                          = UINT(instances.size());
                instanceDesc.InstanceMask                        = 0xFF;
                instanceDesc.InstanceContributionToHitGroupIndex = 0;
                instanceDesc.Flags                               = D3D12_RAYTRACING_INSTANCE_FLAG_NONE;
                instanceDesc.AccelerationStructure               = m_BLAS[blasIndex].GetGpuAddress();
                instances.push_back(instanceDesc);
            }
        }
    }

    if (instances.empty())
    {
        ELOGA("Error : No mesh instances were found.");
        return false;
    }

    ByteAddressBuffer uploadBuffer;
    const auto instanceBufferSize = sizeof(D3D12_RAYTRACING_INSTANCE_DESC) * instances.size();
    if (!uploadBuffer.Init(
        instanceBufferSize,
        D3D12_RESOURCE_STATE_GENERIC_READ,
        BUFFER_OPTION_NONE))
    {
        ELOGA("Error : Instance buffer initialization failed.");
        return false;
    }

    auto* pInstanceData = uploadBuffer.Map();
    if (pInstanceData == nullptr)
    {
        ELOGA("Error : Instance buffer mapping failed.");
        return false;
    }
    std::memcpy(pInstanceData, instances.data(), instanceBufferSize);
    uploadBuffer.Unmap();

    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS tlasInputs = {};
    tlasInputs.Type          = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL;
    tlasInputs.Flags         = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_TRACE;
    tlasInputs.NumDescs      = UINT(instances.size());
    tlasInputs.DescsLayout   = D3D12_ELEMENTS_LAYOUT_ARRAY;
    tlasInputs.InstanceDescs = uploadBuffer.GetGpuAddress();

    if (!m_TLAS.Init(pCmd, &tlasInputs, BUFFER_OPTION_SRV))
    {
        ELOGA("Error : TLAS Init Failed.");
        return false;
    }

    uploadBuffer.Term();

    return true;
}

//-----------------------------------------------------------------------------
//     モデルを取得します. 
//-----------------------------------------------------------------------------
const std::vector<ModelHolder>& AccelerationStructureManager::GetModels() const
{ return m_Models; }

//-----------------------------------------------------------------------------
//      Bottom Level Acceleration Structure を取得します.
//-----------------------------------------------------------------------------
const std::vector<AccelerationStructure>& AccelerationStructureManager::GetBLAS() const
{ return m_BLAS; }

//-----------------------------------------------------------------------------
//      Top Level Acceleration Structure を取得します.
//-----------------------------------------------------------------------------
const AccelerationStructure& AccelerationStructureManager::GetTLAS() const
{ return m_TLAS; }

} // namespace asdx
