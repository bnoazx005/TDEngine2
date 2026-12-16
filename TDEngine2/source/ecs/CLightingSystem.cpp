#include "../../include/ecs/CLightingSystem.h"
#include "../../include/ecs/CWorld.h"
#include "../../include/ecs/CEntity.h"
#include "../../include/ecs/CTransform.h"
#include "../../include/ecs/CSystemManager.h"
#include "../../include/ecs/CSkinnedMeshRendererSystem.h"
#include "../../include/ecs/CStaticMeshRendererSystem.h"
#include "../../include/ecs/CCameraSystem.h"
#include "../../include/ecs/CSpriteRendererSystem.h"
#include "../../include/graphics/CStaticMesh.h"
#include "../../include/graphics/ICamera.h"
#include "../../include/graphics/CStaticMeshContainer.h"
#include "../../include/graphics/CSkinnedMesh.h"
#include "../../include/graphics/CSkinnedMeshContainer.h"
#include "../../include/graphics/IRenderer.h"
#include "../../include/graphics/InternalShaderData.h"
#include "../../include/graphics/IGraphicsObjectManager.h"
#include "../../include/graphics/IVertexDeclaration.h"
#include "../../include/graphics/CRenderQueue.h"
#include "../../include/graphics/CFramePacketsStorage.h"
#include "../../include/graphics/CBaseMaterial.h"
#include "../../include/core/IResourceManager.h"
#include "../../include/core/IGraphicsContext.h"
#include "../../include/core/IWindowSystem.h"
#include "../../include/core/CGameUserSettings.h"
#include "../../include/core/IJobManager.h"
#include "../../include/utils/ITimer.h"
#include "../../include/scene/components/CDirectionalLight.h"
#include "../../include/scene/components/CPointLight.h"
#include "../../include/scene/components/CSpotLight.h"
#include "../../include/scene/components/ShadowMappingComponents.h"
#include "../../include/utils/CFileLogger.h"
#include "../../include/editor/CPerfProfiler.h"


namespace TDEngine2
{
	typedef std::array<F32, MaxShadowCascadesCount + 1>  TShadowMapCascadesSplitsArray;
	typedef std::array<TMatrix4, MaxShadowCascadesCount> TShadowMapCascadesMatrixArray;



	CLightingSystem::CLightingSystem() :
		CBaseSystem(),
		mShadowPassMaterialHandle(TResourceId::Invalid),
		mShadowPassSkinnedMaterialHandle(TResourceId::Invalid)
	{
	}

	E_RESULT_CODE CLightingSystem::Init(IRenderer* pRenderer, IGraphicsObjectManager* pGraphicsObjectManager, TPtr<ITimer> pTimer)
	{
		TDE2_PROFILER_SCOPE("CLightingSystem::Init");

		if (mIsInitialized)
		{
			return RC_FAIL;
		}

		if (!pRenderer || !pGraphicsObjectManager || !pTimer)
		{
			return RC_INVALID_ARGS;
		}

		mpRenderer              = pRenderer;
		mpGraphicsObjectManager = pGraphicsObjectManager;
		mpResourceManager       = mpRenderer->GetResourceManager();
		mpGraphicsContext       = pGraphicsObjectManager->GetGraphicsContext();
		mpTimer                 = pTimer;

		E_RESULT_CODE result = _prepareResources();
		if (result != RC_OK)
		{
			return result;
		}

		mIsInitialized = true;

		return RC_OK;
	}

	void CLightingSystem::InjectBindings(IWorld* pWorld)
	{
		TDE2_PROFILER_SCOPE("CLightingSystem::InjectBindings");

		mDirectionalLightsContext = pWorld->CreateLocalComponentsSlice<CDirectionalLight, CTransform>();
		mPointLightsContext       = pWorld->CreateLocalComponentsSlice<CPointLight, CTransform>();
		mSpotLightsContext        = pWorld->CreateLocalComponentsSlice<CSpotLight, CTransform>();
		
		mStaticShadowCastersContext  = pWorld->CreateLocalComponentsSlice<CShadowCasterComponent, CStaticMeshContainer, CTransform>();
		mSkinnedShadowCastersContext = pWorld->CreateLocalComponentsSlice<CShadowCasterComponent, CSkinnedMeshContainer, CTransform>();

		mStaticShadowReceiversContext = pWorld->CreateLocalComponentsSlice<CShadowReceiverComponent, CStaticMeshContainer>();
		mSkinnedShadowReceiversContext = pWorld->CreateLocalComponentsSlice<CShadowReceiverComponent, CSkinnedMeshContainer>();

		mShadowCastersData.reserve(mStaticShadowCastersContext.mComponentsCount + mSkinnedShadowCastersContext.mComponentsCount);
	}


	struct TProcessParams
	{
		IResourceManager*   mpResourceManager;
		TMaterialProxyId    mMaterialProxyId;
		U32                 mDrawIndex;
		CRenderQueue*       mpRenderQueue;
	};


	static E_RESULT_CODE ProcessStaticMeshCasterEntity(const TProcessParams& params, CTransform* pTransform, CStaticMeshContainer* pStaticMeshContainer)
	{
		TDE2_PROFILER_SCOPE("ProcessStaticMeshCasterEntity");

		if (!pStaticMeshContainer || !pTransform)
		{
			return RC_INVALID_ARGS;
		}

		IResourceManager* pResourceManager = params.mpResourceManager;

		TResourceId meshResourceHandle = pResourceManager->Load<IStaticMesh>(pStaticMeshContainer->GetMeshName());
		TDE2_ASSERT(meshResourceHandle != TResourceId::Invalid);

		if (auto pStaticMeshResource = pResourceManager->GetResource<IStaticMesh>(meshResourceHandle))
		{
			auto&& subMeshInfo = pStaticMeshContainer->GetSubMeshInfo();

			/// \note Skip rest steps if the resource isn't loaded yet
			if (auto pResource = pResourceManager->GetResource(meshResourceHandle))
			{
				if (E_RESOURCE_STATE_TYPE::RST_LOADED != pResource->GetState() || !subMeshInfo.mIndicesCount)
				{
					return RC_FAIL;
				}
			}

			if (TDrawIndexedCommand* pDrawCommand = params.mpRenderQueue->SubmitDrawCommand<TDrawIndexedCommand>(params.mDrawIndex))
			{
				pDrawCommand->mVertexBufferHandle      = pStaticMeshResource->GetVertexBufferForStream(E_VERTEX_STREAM_TYPE::POSITIONS);
				pDrawCommand->mIndexBufferHandle       = pStaticMeshResource->GetSharedIndexBuffer();
				pDrawCommand->mMaterialProxyHandle     = params.mMaterialProxyId;
				pDrawCommand->mPrimitiveType           = E_PRIMITIVE_TOPOLOGY_TYPE::PTT_TRIANGLE_LIST;
				pDrawCommand->mObjectData.mModelMatrix = Transpose(pTransform->GetLocalToWorldTransform());
				pDrawCommand->mObjectData.mObjectID    = static_cast<U32>(params.mDrawIndex);
				pDrawCommand->mStartIndex              = subMeshInfo.mStartIndex;
				pDrawCommand->mStartVertex             = 0;
				pDrawCommand->mNumOfIndices            = subMeshInfo.mIndicesCount;
			}
		}

		return RC_OK;
	}

	static U32 ProcessSkinnedMeshCasterEntity(const TProcessParams& params, CTransform* pTransform, CSkinnedMeshContainer* pSkinnedMeshContainer)
	{
		TDE2_PROFILER_SCOPE("ProcessSkinnedMeshCasterEntity");

		if (!pSkinnedMeshContainer || !pTransform)
		{
			return RC_INVALID_ARGS;
		}

		IResourceManager* pResourceManager = params.mpResourceManager;

		TResourceId meshResourceHandle = pResourceManager->Load<ISkinnedMesh>(pSkinnedMeshContainer->GetMeshName());
		TDE2_ASSERT(meshResourceHandle != TResourceId::Invalid);

		if (auto pSkinnedMeshResource = pResourceManager->GetResource<ISkinnedMesh>(meshResourceHandle))
		{
			/// \note Skip rest steps if the resource isn't loaded yet
			if (auto pResource = pResourceManager->GetResource(meshResourceHandle))
			{
				if (E_RESOURCE_STATE_TYPE::RST_LOADED != pResource->GetState())
				{
					return params.mDrawIndex;
				}
			}

			auto&& subMeshInfo = pSkinnedMeshContainer->GetSubMeshInfo();

			if (TDrawIndexedCommand* pDrawCommand = params.mpRenderQueue->SubmitDrawCommand<TDrawIndexedCommand>(params.mDrawIndex))
			{
				pDrawCommand->mVertexBufferHandle      = pSkinnedMeshResource->GetVertexBufferForStream(E_VERTEX_STREAM_TYPE::POSITIONS);
				pDrawCommand->mIndexBufferHandle       = pSkinnedMeshResource->GetSharedIndexBuffer();
				pDrawCommand->mMaterialProxyHandle     = params.mMaterialProxyId;
				pDrawCommand->mPrimitiveType           = E_PRIMITIVE_TOPOLOGY_TYPE::PTT_TRIANGLE_LIST;
				pDrawCommand->mObjectData.mModelMatrix = Transpose(pTransform->GetLocalToWorldTransform());
				pDrawCommand->mObjectData.mObjectID    = static_cast<U32>(params.mDrawIndex);
				pDrawCommand->mStartIndex              = subMeshInfo.mStartIndex;
				pDrawCommand->mStartVertex             = 0;
				pDrawCommand->mNumOfIndices            = subMeshInfo.mIndicesCount;
			}
		}

		return params.mDrawIndex + 1;
	}


	static TShadowMapCascadesSplitsArray CalcShadowSplitsPlane(IGraphicsContext* pGraphicsContext, ICamera* pActiveCamera, U32 cascadesCount)
	{
		TDE2_PROFILER_SCOPE("CLightingSystem::CalcShadowSplitsPlane");

		const auto& gameSettings = CGameUserSettings::Get();

		TShadowMapCascadesSplitsArray output;

		const F32 zn = pActiveCamera->GetNearPlane();
		const F32 zf = pActiveCamera->GetFarPlane();

		output.front() = zn;
		
		for (USIZE i = 1; i < cascadesCount; i++)
		{
			output[i] = CMathUtils::Lerp(zn, zf, CGameUserSettings::Get()->mpShadowCascadesSplitsCVar[i - 1]->Get());
		}

		output[cascadesCount] = zf;

		return output;
	}


	static std::array<TVector4, 8> GetCascadeFrustumVertices(IGraphicsContext* pGraphicsContext, ICamera* pActiveCamera, F32 zn, F32 zf) /// zMin - least value for Z axis in NDC space (depends on GAPI)
	{
		TDE2_PROFILER_SCOPE("CLightingSystem::GetCascadeFrustumVertices");

		if (!pActiveCamera)
		{
			TDE2_ASSERT(pActiveCamera);
			return {};
		}

		auto&& ndcBox = pGraphicsContext->GetContextInfo().mNDCBox;

		TMatrix4 invViewProj{};

		switch (pActiveCamera->GetProjectionType())
		{
			case E_CAMERA_PROJECTION_TYPE::PERSPECTIVE:
				invViewProj = pGraphicsContext->CalcPerspectiveMatrix(pActiveCamera->GetFOV(), pActiveCamera->GetAspect(), zn, zf);
				break;

			case E_CAMERA_PROJECTION_TYPE::ORTHOGRAPHIC:
			{
				const F32 halfWidth  = pActiveCamera->GetWidth() * 0.5f;
				const F32 halfHeight = pActiveCamera->GetHeight() * 0.5f;

				invViewProj = pGraphicsContext->CalcOrthographicMatrix(-halfWidth, halfHeight, halfWidth, -halfHeight, zn, zf);
			}
				break;
		}

		invViewProj = Inverse(invViewProj * pActiveCamera->GetViewMatrix());

		std::array<TVector4, 8> frustumVertices
		{
			invViewProj * TVector4(-1.0f,  1.0f, ndcBox.min.z, 1.0f), // near plane of the cube
			invViewProj * TVector4(1.0f,  1.0f, ndcBox.min.z, 1.0f),
			invViewProj * TVector4(-1.0f, -1.0f, ndcBox.min.z, 1.0f),
			invViewProj * TVector4(1.0f, -1.0f, ndcBox.min.z, 1.0f),

			invViewProj * TVector4(-1.0f,  1.0f, 1.0f, 1.0f),
			invViewProj * TVector4(1.0f,  1.0f, 1.0f, 1.0f),
			invViewProj * TVector4(-1.0f, -1.0f, 1.0f, 1.0f),
			invViewProj * TVector4(1.0f, -1.0f, 1.0f, 1.0f),
		};

		for (TVector4& currVertex : frustumVertices)
		{
			currVertex = currVertex * (1.0f / currVertex.w);
		}

		return frustumVertices;
	}


	static TMatrix4 ConstructSunLightMatrix(IGraphicsContext* pGraphicsContext, ICamera* pActiveCamera, CTransform* pLightTransform, F32 zn, F32 zf)
	{
		TDE2_PROFILER_SCOPE("CLightingSystem::ConstructSunLightMatrix");

		if (!pLightTransform || !pActiveCamera)
		{
			TDE2_ASSERT(false);
			return IdentityMatrix4;
		}

		const F32 handedness = pGraphicsContext->GetPositiveZAxisDirection();

		auto&& cascadeFrustumCorners = GetCascadeFrustumVertices(pGraphicsContext, pActiveCamera, zn, zf);

		TVector3 frustumCenter;
		{
			for (auto&& v : cascadeFrustumCorners)
			{
				frustumCenter = frustumCenter + v;
			}

			frustumCenter = frustumCenter * 0.125f;
		}

		const TMatrix4 viewMatrix = LookAt(frustumCenter + handedness * Normalize(pLightTransform->GetForwardVector()) /*pLightTransform->GetPosition()*/, UpVector3, frustumCenter, -handedness);

		F32 minX = std::numeric_limits<F32>::max();
		F32 maxX = std::numeric_limits<F32>::lowest();
		F32 minY = std::numeric_limits<F32>::max();
		F32 maxY = std::numeric_limits<F32>::lowest();
		F32 minZ = std::numeric_limits<F32>::max();
		F32 maxZ = std::numeric_limits<F32>::lowest();

		for (const auto& v : cascadeFrustumCorners)
		{
			const auto& lightSpaceVert = viewMatrix * v;

			minX = std::min(minX, lightSpaceVert.x);
			maxX = std::max(maxX, lightSpaceVert.x);
			minY = std::min(minY, lightSpaceVert.y);
			maxY = std::max(maxY, lightSpaceVert.y);
			minZ = std::min(minZ, lightSpaceVert.z);
			maxZ = std::max(maxZ, lightSpaceVert.z);
		}

		constexpr F32 zMult = 10.0f;

		minZ = (minZ < 0) ? minZ * zMult : minZ / zMult;
		maxZ = (maxZ < 0) ? maxZ / zMult : maxZ * zMult;

		TMatrix4 projMatrix = pGraphicsContext->CalcOrthographicMatrix(minX, maxY, maxX, minY, minZ, maxZ); 

		return Transpose(Mul(projMatrix, viewMatrix));
	}


	static const TShadowMapCascadesMatrixArray& CalcSunLightCascadesMatrices(IGraphicsContext* pGraphicsContext, ICamera* pActiveCamera, CTransform* pLightTransform, const TShadowMapCascadesSplitsArray& cascadesSplits, U32 cascadesCount)
	{
		TDE2_PROFILER_SCOPE("CLightingSystem::CalcSunLightCascadesMatrices");

		static TShadowMapCascadesMatrixArray cascadesMats;

		for (U32 cascadeIndex = 0; cascadeIndex < cascadesCount; cascadeIndex++)
		{
			cascadesMats[cascadeIndex] = ConstructSunLightMatrix(pGraphicsContext, pActiveCamera, pLightTransform, cascadesSplits[cascadeIndex], cascadesSplits[cascadeIndex + 1]);
		}

		return cascadesMats;
	}


	static void ProcessDirectionalLights(IGraphicsContext* pGraphicsContext, ICamera* pCamera, TLightingShaderData& lightingData, CLightingSystem::TDirLightsContext& directionalLightsContext)
	{
		TDE2_PROFILER_SCOPE("CLightingSystem::ProcessDirectionalLights");

		const auto& transforms = std::get<Vector<CTransform*>>(directionalLightsContext.mComponentsSlice);
		const auto& dirLights = std::get<Vector<CDirectionalLight*>>(directionalLightsContext.mComponentsSlice);

		TDE2_ASSERT(transforms.size() <= 1); // \note For now only single sun light source is supported

		const U32 shadowMapCascadesCount = static_cast<U32>(CGameUserSettings::Get()->mpShadowCascadesCountCVar->Get());

		if (transforms.empty())
		{
			LOG_WARNING("[LightingSystem] There is no a directional light source. Use default sun light's direction");

			lightingData.mIsShadowMappingEnabled = false;
			lightingData.mSunLightDirection      = Normalize(TVector4(-0.5f, -0.5f, 0.0f, 0.0f));
			lightingData.mSunLightPosition       = Normalize(TVector4(0.0f, 10.0f, 0.0f, 1.0f));
			lightingData.mSunLightColor          = TColorUtils::mWhite;
			lightingData.mShadowCascadesCount    = shadowMapCascadesCount;
			lightingData.mShadowCascadesSplits =
				TVector4
				{
					CGameUserSettings::Get()->mpShadowCascadesSplitsCVar[0]->Get(),
					CGameUserSettings::Get()->mpShadowCascadesSplitsCVar[1]->Get(),
					CGameUserSettings::Get()->mpShadowCascadesSplitsCVar[2]->Get(),
					CGameUserSettings::Get()->mpShadowCascadesSplitsCVar[3]->Get(),
				};

			return;
		}

		auto&& cascadesSplitsPlanes = CalcShadowSplitsPlane(pGraphicsContext, pCamera, shadowMapCascadesCount);

		bool isShadowMappingEnabled = static_cast<U32>(CGameUserSettings::Get()->mpIsShadowMappingEnabledCVar->Get());

		// \note Prepare lighting data
		CTransform* pLightTransform   = transforms.front();
		CDirectionalLight* pCurrLight = dirLights.front();

		lightingData.mSunLightDirection = Normalize(TVector4(pLightTransform->GetForwardVector(), 0.0f)); //TVector4(Normalize(pSunLight->GetDirection()), 0.0f);
		lightingData.mSunLightPosition  = TVector4(pLightTransform->GetPosition(), 1.0f);
		lightingData.mSunLightColor     = pCurrLight->GetData().mColor;

		auto&& sunLightMatrices = CalcSunLightCascadesMatrices(pGraphicsContext, pCamera, pLightTransform, cascadesSplitsPlanes, shadowMapCascadesCount);

		for (USIZE cascadeIndex = 0; cascadeIndex < sunLightMatrices.size(); cascadeIndex++)
		{
			lightingData.mSunLightMatrix[cascadeIndex] = sunLightMatrices[cascadeIndex];
		}

		lightingData.mIsShadowMappingEnabled = isShadowMappingEnabled;
		lightingData.mShadowCascadesCount    = shadowMapCascadesCount;
		lightingData.mShadowCascadesSplits   = TVector4(&cascadesSplitsPlanes[1]);
	}


	static TMatrix4 ConstructPointLightMatrix(IGraphicsContext* pGraphicsContext, CPointLight* pPointLight, const TVector3& lightPos, USIZE i)
	{
		const F32 handedness = -pGraphicsContext->GetPositiveZAxisDirection();
		auto&& ndcInfo = pGraphicsContext->GetContextInfo().mNDCBox;

		static const std::array<TVector3, 6> lightUpVectors
		{
			TVector3(0.0f, 1.0f, 0.0f),
			TVector3(0.0f, 1.0f, 0.0f),
			TVector3(0.0f, 0.0f, -1.0f),
			TVector3(0.0f, 0.0f, 1.0f),
			TVector3(0.0f, 1.0f, 0.0f),
			TVector3(0.0f, 1.0f, 0.0f)
		};

		static const std::array<TVector3, 6> lightPosOffsets
		{
			TVector3(1.0f, 0.0f, 0.0f), 
			TVector3(-1.0f, 0.0f, 0.0f),
			TVector3(0.0f, 1.0f, 0.0f),
			TVector3(0.0f, -1.0f, 0.0f),
			TVector3(0.0f, 0.0f, 1.0f),
			TVector3(0.0f, 0.0f, -1.0f)
		};

		return Transpose(Mul(PerspectiveProj(90.0f * CMathConstants::Deg2Rad, 1.0f, 0.001f, pPointLight->GetData().mRange, ndcInfo.min.z, ndcInfo.max.z, handedness),
			LookAt(lightPos, lightUpVectors[i], lightPos + lightPosOffsets[i], handedness)));
	}


	static void ProcessPointLights(IGraphicsContext* pGraphicsContext, TLightingShaderData& lightingData, Vector<TLightData>& lightsData,
		CLightingSystem::TPointLightsContext& pointLightsContext)
	{
		TDE2_PROFILER_SCOPE("CLightingSystem::ProcessPointLights");

		const auto& transforms = std::get<Vector<CTransform*>>(pointLightsContext.mComponentsSlice);
		const auto& lights = std::get<Vector<CPointLight*>>(pointLightsContext.mComponentsSlice);

		for (USIZE i = 0; i < transforms.size(); ++i)
		{
			CTransform* pLightTransform = transforms[i];
			CPointLight* pLight = lights[i];

			const TPointLightComponentData& pointLightData = pLight->GetData();

			TLightData currPointLight;
			currPointLight.mLightType = static_cast<I32>(E_LIGHT_SOURCE_TYPE::POINT);
			currPointLight.mPosition  = TVector4(pLightTransform->GetPosition(), 1.0f);
			currPointLight.mColor     = pointLightData.mColor;
			currPointLight.mIntensity = pointLightData.mIntensity;
			currPointLight.mRange     = pointLightData.mRange;

			for (USIZE sideIndex = 0; sideIndex < 6; sideIndex++)
			{
				currPointLight.mLightMatrix[sideIndex] = ConstructPointLightMatrix(pGraphicsContext, pLight, pLightTransform->GetPosition(), sideIndex);
			}

			lightsData.emplace_back(currPointLight);
		}

		lightingData.mActiveLightSourcesCount = std::min<U32>(MaxLightsCount, static_cast<U32>(lightsData.size()));
	}


	static void ProcessSpotLights(IGraphicsContext* pGraphicsContext, TLightingShaderData& lightingData, Vector<TLightData>& lightsData,
		CLightingSystem::TSpotLightsContext& SpotLightsContext)
	{
		TDE2_PROFILER_SCOPE("CLightingSystem::ProcessSpotLights");

		const auto& transforms = std::get<Vector<CTransform*>>(SpotLightsContext.mComponentsSlice);
		const auto& lights = std::get<Vector<CSpotLight*>>(SpotLightsContext.mComponentsSlice);

		for (USIZE i = 0; i < transforms.size(); ++i)
		{
			CTransform* pLightTransform = transforms[i];
			CSpotLight* pLight = lights[i];

			const TSpotLightComponentData& spotLightData = pLight->GetData();

			TLightData currSpotLight;
			currSpotLight.mLightType = static_cast<I32>(E_LIGHT_SOURCE_TYPE::SPOT);
			currSpotLight.mPosition  = TVector4(pLightTransform->GetPosition(), 1.0f);
			currSpotLight.mDirection = Normalize(TVector4(pLightTransform->GetForwardVector(), 0.0f));
			currSpotLight.mColor     = spotLightData.mColor;
			currSpotLight.mIntensity = spotLightData.mIntensity;
			currSpotLight.mAngle     = spotLightData.mConeAngle;
			currSpotLight.mRange     = spotLightData.mRange;

			lightsData.emplace_back(currSpotLight);
		}

		lightingData.mActiveLightSourcesCount = std::min<U32>(MaxLightsCount, static_cast<U32>(lightsData.size()));
	}


	void CLightingSystem::Update(IWorld* pWorld, F32 dt)
	{
		TDE2_PROFILER_SCOPE("CLightingSystem::Update");
		TDE2_ASSERT(mpRenderer);

		mLocalDeltaTime = dt;

		mpJobManager->SubmitJob(&mMainSystemJobCounter, [dt, pWorld, this](auto)
			{
				mpJobManager->SubmitJob(nullptr, [this, pWorld, dt](auto)
					{
						TLightingShaderData lightingData;

						ProcessDirectionalLights(mpGraphicsContext, GetCurrentActiveCamera(pWorld), lightingData, mDirectionalLightsContext);
						ProcessPointLights(mpGraphicsContext, lightingData, mActiveLightsData, mPointLightsContext);
						ProcessSpotLights(mpGraphicsContext, lightingData, mActiveLightsData, mSpotLightsContext);

						///set up global shader properties for TPerFrameShaderData buffer
						mPerFrameShaderData.mLightingData = lightingData;

						ICamera* pMainCamera = GetCurrentActiveCamera(pWorld);
						if (pMainCamera)
						{
							mPerFrameShaderData.mProjMatrix             = Transpose(pMainCamera->GetProjMatrix());
							mPerFrameShaderData.mViewMatrix             = Transpose(pMainCamera->GetViewMatrix());
							mPerFrameShaderData.mInvProjMatrix          = Transpose(Inverse(pMainCamera->GetProjMatrix()));
							mPerFrameShaderData.mInvViewMatrix          = Transpose(Inverse(pMainCamera->GetViewMatrix()));
							mPerFrameShaderData.mInvViewProjMatrix      = Transpose(pMainCamera->GetInverseViewProjMatrix());
							mPerFrameShaderData.mCameraPosition         = TVector4(pMainCamera->GetPosition(), 1.0f);
							mPerFrameShaderData.mCameraProjectionParams = TVector4(pMainCamera->GetNearPlane(), pMainCamera->GetFarPlane(), 0.0f, 0.0f);
						}

						mPerFrameShaderData.mTime = TVector4(mpTimer->GetCurrTime(), dt, 0.0f, 0.0f);
					});

				mpJobManager->SubmitJob(nullptr, [this](auto)
					{
						TDE2_PROFILER_SCOPE("CLightingSystem::ProcessStaticShadowCasters");

						auto&& staticMeshContainers = std::get<Vector<CStaticMeshContainer*>>(mStaticShadowCastersContext.mComponentsSlice);
						auto&& staticMeshesTransforms = std::get<Vector<CTransform*>>(mStaticShadowCastersContext.mComponentsSlice);

						for (USIZE i = 0; i < mStaticShadowCastersContext.mComponentsCount; ++i)
						{
							mShadowCastersData.push_back({ staticMeshesTransforms[i], staticMeshContainers[i] });
						}
					});

				mpJobManager->SubmitJob(nullptr, [this](auto)
					{
						TDE2_PROFILER_SCOPE("CLightingSystem::ProcessSkinnedShadowCasters");

						auto&& skinnedMeshContainers = std::get<Vector<CSkinnedMeshContainer*>>(mSkinnedShadowCastersContext.mComponentsSlice);
						auto&& skinnedMeshesTransforms = std::get<Vector<CTransform*>>(mSkinnedShadowCastersContext.mComponentsSlice);

						for (USIZE i = 0; i < mSkinnedShadowCastersContext.mComponentsCount; ++i)
						{
							mShadowCastersData.push_back({ skinnedMeshesTransforms[i], skinnedMeshContainers[i] });
						}
					});
			});
	}

	E_RESULT_CODE CLightingSystem::FillFramePacket(TFramePacket& framePacket)
	{
		TDE2_PROFILER_SCOPE("CLightingSystem::FillFramePacket");

		framePacket.mFrameIndex         = TFrameCounter::mGlobalFrameNumber;
		framePacket.mPerFrameData       = mPerFrameShaderData;
		framePacket.mActiveLightSources = mActiveLightsData;

		CRenderQueue* pShadowPassRenderQueue = framePacket.mpRenderQueues[static_cast<U32>(E_RENDER_QUEUE_GROUP::RQG_SHADOW_PASS)].Get();

		TPtr<IMaterial> pStaticMeshShadowPassMaterial = mpResourceManager->GetResource<IMaterial>(mShadowPassMaterialHandle);
		if (!pStaticMeshShadowPassMaterial)
		{
			TDE2_ASSERT_MSG(false, "[CLightingSystem] Shadow pass material for static meshes not found");
			return RC_FAIL;
		}

		TPtr<IMaterial> pSkinnedMeshShadowPassMaterial = mpResourceManager->GetResource<IMaterial>(mShadowPassSkinnedMaterialHandle);
		if (!pSkinnedMeshShadowPassMaterial)
		{
			TDE2_ASSERT_MSG(false, "[CLightingSystem] Shadow pass material for skinned meshes not found");
			return RC_FAIL;
		}

		const TMaterialProxyId staticMeshesShadowPassMaterialProxyHandle = framePacket.GetOrCreateProxy(pStaticMeshShadowPassMaterial->GetRenderProxyForInstance(DefaultMaterialInstanceId));
		TDE2_ASSERT(staticMeshesShadowPassMaterialProxyHandle != TMaterialProxyId::Invalid);

		for (USIZE drawIndex = 0; drawIndex < mShadowCastersData.size(); ++drawIndex)
		{
			const TShadowCasterEntry& currShadowCasterEntry = mShadowCastersData[drawIndex];

			std::visit([drawIndex, &currShadowCasterEntry, &framePacket, pShadowPassRenderQueue, staticMeshesShadowPassMaterialProxyHandle, this](auto* pMeshContainer)
				{
					using T = decltype(pMeshContainer);

					if constexpr (std::is_same_v<T, CStaticMeshContainer*>)
					{
						ProcessStaticMeshCasterEntity({ mpResourceManager.Get(), staticMeshesShadowPassMaterialProxyHandle, static_cast<U32>(drawIndex), pShadowPassRenderQueue }, currShadowCasterEntry.mpTransform, pMeshContainer);
					}
					else if constexpr (std::is_same_v<T, CSkinnedMeshContainer*>)
					{
						const auto& currAnimationPose = pMeshContainer->GetCurrentAnimationPose();
						const U32 jointsCount = static_cast<U32>(currAnimationPose.size());

						TPtr<IMaterial> pMaterial = mpResourceManager->GetResource<IMaterial>(mShadowPassSkinnedMaterialHandle);
						if (!pMaterial)
						{
							return;
						}

						if (E_RESOURCE_STATE_TYPE::RST_LOADED != DynamicPtrCast<IResource>(pMaterial)->GetState())
						{
							return;
						}

						TMaterialRenderProxy skinnedMeshShadowPassMaterialProxy = pMaterial->GetRenderProxyForInstance(DefaultMaterialInstanceId);
						pMaterial->SetVariableForProxy(skinnedMeshShadowPassMaterialProxy, CSkinnedMeshContainer::mJointsArrayUniformVariableId, &currAnimationPose.front(), static_cast<U32>(sizeof(TMatrix4) * currAnimationPose.size()));
						pMaterial->SetVariableForProxy(skinnedMeshShadowPassMaterialProxy, CSkinnedMeshContainer::mJointsCountUniformVariableId, &jointsCount, sizeof(U32));
						
						ProcessSkinnedMeshCasterEntity({ mpResourceManager.Get(), framePacket.GetOrCreateProxy(std::move(skinnedMeshShadowPassMaterialProxy)), static_cast<U32>(drawIndex), pShadowPassRenderQueue }, currShadowCasterEntry.mpTransform, pMeshContainer);
					}
				}, currShadowCasterEntry.mpMeshContainer);
		}

		mActiveLightsData.clear();
		mShadowCastersData.clear();

		return RC_OK;
	}


	static TMaterialParameters CreateShadowPassMaterialParams(const std::string& shaderId)
	{
		const TMaterialParameters shadowPassMaterialParams
		{
			shaderId, false,
			TDepthStencilStateDesc { true, true, E_COMPARISON_FUNC::LESS_EQUAL},
			TRasterizerStateDesc { E_CULL_MODE::NONE, false, false, 0.0f, 1.0f, false }
		};

		return shadowPassMaterialParams;
	}


	E_RESULT_CODE CLightingSystem::_prepareResources()
	{
		const static TMaterialParameters shadowPassMaterialParams = CreateShadowPassMaterialParams("Shaders/Default/ShadowPass.shader");
		const static TMaterialParameters shadowPassSkinnedMaterialParams = CreateShadowPassMaterialParams("Shaders/Default/SkinnedShadowPass.shader");

		mShadowPassMaterialHandle        = mpResourceManager->Create<IMaterial>("ShadowPassMaterial.material", shadowPassMaterialParams);
		mShadowPassSkinnedMaterialHandle = mpResourceManager->Create<IMaterial>("ShadowPassSkinnedMaterial.material", shadowPassSkinnedMaterialParams);

		return (mShadowPassMaterialHandle != TResourceId::Invalid) ? RC_OK : RC_FAIL;
	}


	TDE2_API ISystem* CreateLightingSystem(IRenderer* pRenderer, IGraphicsObjectManager* pGraphicsObjectManager, TPtr<ITimer> pTimer, E_RESULT_CODE& result)
	{
		return CREATE_IMPL(ISystem, CLightingSystem, result, pRenderer, pGraphicsObjectManager, pTimer);
	}


	struct TLightingSystemAutoInitializer : TSystemAutoInitializer
	{
		virtual ~TLightingSystemAutoInitializer() = default;

		E_RESULT_CODE ManageDependencies(IWorld* pWorld) override
		{
			std::array<TSystemId, 4> dependenciesHandles
			{
				pWorld->FindSystem<CCameraSystem>(),
				pWorld->FindSystem<CStaticMeshRendererSystem>(),
				pWorld->FindSystem<CSkinnedMeshRendererSystem>(),
				pWorld->FindSystem<CSpriteRendererSystem>()
			};

			E_RESULT_CODE result = RC_OK;

			for (const TSystemId& currDependencyHandle : dependenciesHandles)
			{
				result = result | (currDependencyHandle == TSystemId::Invalid ? RC_FAIL : RC_OK);
				result = result | pSystemInstance->AddDependency(pWorld->GetSystem(currDependencyHandle));
			}

			return result;
		}

		ISystem* GetSystem(IWorld* pWorld, const TRequestSubsystemCallback& subsystemsProviderCallback)
		{
			E_RESULT_CODE result = RC_OK;
			pSystemInstance = CreateLightingSystem(
				PolymorphicCast<IRenderer*>(subsystemsProviderCallback(E_ENGINE_SUBSYSTEM_TYPE::EST_RENDERER)),
				PolymorphicCast<IGraphicsContext*>(subsystemsProviderCallback(E_ENGINE_SUBSYSTEM_TYPE::EST_GRAPHICS_CONTEXT))->GetGraphicsObjectManager(),
				PolymorphicCast<IWindowSystem*>(subsystemsProviderCallback(E_ENGINE_SUBSYSTEM_TYPE::EST_WINDOW))->GetTimer(), result);

			return pSystemInstance;
		}

		ISystem* pSystemInstance = nullptr;
	};


	TDE2_REGISTER_SYSTEM(TLightingSystemAutoInitializer);
}