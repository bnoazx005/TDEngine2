#include <TDEngine2.h>
#include "deferOperation.hpp"


using namespace TDEngine2;


#if TDE2_EDITORS_ENABLED

namespace
{
	CEntity* GetActiveCameraEntity(IWorld* pWorld)
	{
		if (CEntity* pCamerasContextEntity = pWorld->FindEntity(pWorld->FindEntityWithUniqueComponent<CCamerasContextComponent>()))
		{
			if (auto pCamerasContext = pCamerasContextEntity->GetComponent<CCamerasContextComponent>())
			{
				return pWorld->FindEntity(pCamerasContext->GetActiveCameraEntityId());
			}
		}

		return nullptr;
	}

	F32 MaxAbsMatrixDiff(const TMatrix4& lmat, const TMatrix4& rmat)
	{
		F32 maxDiff = 0.0f;

		for (I32 i = 0; i < 4; ++i)
		{
			for (I32 j = 0; j < 4; ++j)
			{
				const F32 diff = CMathUtils::Abs(lmat.m[i][j] - rmat.m[i][j]);
				if (diff > maxDiff)
				{
					maxDiff = diff;
				}
			}
		}

		return maxDiff;
	}

	F32 MaxAbsColorDiff(const TColor32F& lcolor, const TColor32F& rcolor)
	{
		return (std::max)((std::max)(CMathUtils::Abs(lcolor.r - rcolor.r), CMathUtils::Abs(lcolor.g - rcolor.g)),
			CMathUtils::Abs(lcolor.b - rcolor.b));
	}
}

TDE2_TEST_FIXTURE("CameraFrustumTests")
{
	TDE2_TEST_CASE("TestCheckBounds_CheckSkyboxVisibility_SkyboxShouldBeVisibleAtAnyCameraTransformState")
	{
		static CEntity* pSkyboxEntity = nullptr;
		static CEntity* pCameraEntity = nullptr;

		pTestCase->ExecuteAction([&]
		{
			IEngineCore* pEngineCore = CTestContext::Get()->GetEngineCore();

			auto pSceneManager = pEngineCore->GetSubsystem<ISceneManager>();
			auto pWorld = pSceneManager->GetWorld();

			auto pMainScene = pSceneManager->GetScene(MainScene).Get();
			TDE2_TEST_IS_TRUE(pMainScene);

			pSkyboxEntity = pMainScene->CreateSkybox(pEngineCore->GetSubsystem<IResourceManager>().Get(), "DefaultResources/Textures/DefaultSkybox");

			if (CEntity* pCamerasContextEntity = pWorld->FindEntity(pWorld->FindEntityWithUniqueComponent<CCamerasContextComponent>()))
			{
				if (auto pCamerasContext = pCamerasContextEntity->GetComponent<CCamerasContextComponent>())
				{
					pCameraEntity = pWorld->FindEntity(pCamerasContext->GetActiveCameraEntityId());
				}
			}

			TDE2_TEST_IS_TRUE(pCameraEntity);
		});

		pTestCase->Wait(5.0f);

		std::vector<std::tuple<TVector3, TQuaternion>> cameraOrientations
		{
			{ ZeroVector3, UnitQuaternion },
			{ TVector3(0.0f, 10000.0f, 0.0f), TQuaternion(TVector3(CMathConstants::Pi * 0.5f, 0.0f, 0.0f)) },
			{ TVector3(0.0f, 10000.0f, 100000.0f), UnitQuaternion },
		};

		for (auto&& currTestValues : cameraOrientations)
		{
			pTestCase->ExecuteAction([currTestValues]
				{
					IEngineCore* pEngineCore = CTestContext::Get()->GetEngineCore();

					auto pSceneManager = pEngineCore->GetSubsystem<ISceneManager>();
					auto pWorld = pSceneManager->GetWorld();

					CTransform* pCameraTransform = pCameraEntity->GetComponent<CTransform>();

					pCameraTransform->SetPosition(std::get<TVector3>(currTestValues));
					pCameraTransform->SetRotation(std::get<TQuaternion>(currTestValues));
				});

			pTestCase->WaitForNextFrame();

			// \note Check whether the skybox is visible or not
			pTestCase->ExecuteAction([currTestValues]
				{
					IEngineCore* pEngineCore = CTestContext::Get()->GetEngineCore();

					auto pSceneManager = pEngineCore->GetSubsystem<ISceneManager>();
					auto pWorld = pSceneManager->GetWorld();

					TDE2_TEST_IS_TRUE(PackColor32F(CTestContext::Get()->GetFrameBufferPixel(35, 35)) != 0x000000ff);
				});

		}

		pTestCase->ExecuteAction([&]
		{
			IEngineCore* pEngineCore = CTestContext::Get()->GetEngineCore();
			auto pSceneManager = pEngineCore->GetSubsystem<ISceneManager>();

			auto pMainScene = pSceneManager->GetScene(MainScene).Get();
			TDE2_TEST_IS_TRUE(pMainScene);

			TDE2_TEST_IS_TRUE(RC_OK == pMainScene->RemoveEntity(pSkyboxEntity->GetId()));
		});
	}

	TDE2_TEST_CASE("TestProjectionTypeSwitch_SwitchEditorCameraBetweenOrthographicAndPerspective_MatricesAreUpdated")
	{
		static CCamera* pCamera = nullptr;
		static TCameraComponentData originalCameraData{};
		static TMatrix4 orthoProjMatrix;
		static TMatrix4 perspProjMatrix;
		static F32 orthoWidth = 0.0f;
		static F32 orthoHeight = 0.0f;

		pTestCase->ExecuteAction([&]
		{
			IEngineCore* pEngineCore = CTestContext::Get()->GetEngineCore();
			auto pWindowSystem = pEngineCore->GetSubsystem<IWindowSystem>();
			auto pWorld = pEngineCore->GetSubsystem<ISceneManager>()->GetWorld();

			CEntity* pCameraEntity = GetActiveCameraEntity(pWorld.Get());
			TDE2_TEST_IS_TRUE(pCameraEntity);

			pCamera = pCameraEntity ? pCameraEntity->GetComponent<CCamera>() : nullptr;
			TDE2_TEST_IS_TRUE(pCamera);

			if (!pCamera)
			{
				return;
			}

			originalCameraData = pCamera->GetData();

			const F32 aspect = pWindowSystem->GetWidth() / static_cast<F32>(pWindowSystem->GetHeight());

			orthoHeight = 6.0f;
			orthoWidth = orthoHeight * aspect;

			pCamera->GetData().mType   = E_CAMERA_PROJECTION_TYPE::ORTHOGRAPHIC;
			pCamera->GetData().mParams = TVector2(orthoWidth, orthoHeight);
		});

		pTestCase->WaitForNextFrame();

		pTestCase->ExecuteAction([&]
		{
			if (!pCamera)
			{
				return;
			}

			TDE2_TEST_IS_TRUE(pCamera->GetProjectionType() == E_CAMERA_PROJECTION_TYPE::ORTHOGRAPHIC);
			TDE2_TEST_IS_TRUE(CMathUtils::Abs(pCamera->GetWidth() - orthoWidth) < 1e-3f);
			TDE2_TEST_IS_TRUE(CMathUtils::Abs(pCamera->GetHeight() - orthoHeight) < 1e-3f);

			orthoProjMatrix = pCamera->GetProjMatrix();

			pCamera->GetData().mType   = E_CAMERA_PROJECTION_TYPE::PERSPECTIVE;
			pCamera->GetData().mParams = TVector2(CMathConstants::Pi * 0.5f, 1.0f);
		});

		pTestCase->WaitForNextFrame();

		pTestCase->ExecuteAction([&]
		{
			if (!pCamera)
			{
				return;
			}

			IEngineCore* pEngineCore = CTestContext::Get()->GetEngineCore();
			auto pWindowSystem = pEngineCore->GetSubsystem<IWindowSystem>();

			const F32 aspect = pWindowSystem->GetWidth() / static_cast<F32>(pWindowSystem->GetHeight());

			TDE2_TEST_IS_TRUE(pCamera->GetProjectionType() == E_CAMERA_PROJECTION_TYPE::PERSPECTIVE);
			TDE2_TEST_IS_TRUE(CMathUtils::Abs(pCamera->GetFOV() - CMathConstants::Pi * 0.5f) < 1e-3f);
			TDE2_TEST_IS_TRUE(CMathUtils::Abs(pCamera->GetAspect() - aspect) < 1e-3f);

			perspProjMatrix = pCamera->GetProjMatrix();
			TDE2_TEST_IS_TRUE(MaxAbsMatrixDiff(orthoProjMatrix, perspProjMatrix) > 1e-3f);

			pCamera->GetData().mType   = E_CAMERA_PROJECTION_TYPE::ORTHOGRAPHIC;
			pCamera->GetData().mParams = TVector2(orthoWidth, orthoHeight);
		});

		pTestCase->WaitForNextFrame();

		pTestCase->ExecuteAction([&]
		{
			if (!pCamera)
			{
				return;
			}

			TDE2_TEST_IS_TRUE(pCamera->GetProjectionType() == E_CAMERA_PROJECTION_TYPE::ORTHOGRAPHIC);
			TDE2_TEST_IS_TRUE(MaxAbsMatrixDiff(orthoProjMatrix, pCamera->GetProjMatrix()) < 1e-4f);
			TDE2_TEST_IS_TRUE(MaxAbsMatrixDiff(perspProjMatrix, pCamera->GetProjMatrix()) > 1e-3f);

			pCamera->GetData() = originalCameraData;
		});
	}

	TDE2_TEST_CASE("TestOrthoParamsChange_ChangeExtents_ProjectionBoundsAndNormalizedScreenMappingAreUpdated")
	{
		static CCamera* pCamera = nullptr;
		static CTransform* pCameraTransform = nullptr;
		static TCameraComponentData originalCameraData{};
		static TVector3 originalPosition;
		static TQuaternion originalRotation;
		static F32 currWidth = 0.0f;
		static F32 currHeight = 0.0f;

		pTestCase->ExecuteAction([&]
		{
			IEngineCore* pEngineCore = CTestContext::Get()->GetEngineCore();
			auto pWindowSystem = pEngineCore->GetSubsystem<IWindowSystem>();
			auto pWorld = pEngineCore->GetSubsystem<ISceneManager>()->GetWorld();

			CEntity* pCameraEntity = GetActiveCameraEntity(pWorld.Get());
			TDE2_TEST_IS_TRUE(pCameraEntity);

			pCamera = pCameraEntity ? pCameraEntity->GetComponent<CCamera>() : nullptr;
			pCameraTransform = pCameraEntity ? pCameraEntity->GetComponent<CTransform>() : nullptr;
			TDE2_TEST_IS_TRUE(pCamera && pCameraTransform);

			if (!pCamera || !pCameraTransform)
			{
				return;
			}

			originalCameraData = pCamera->GetData();
			originalPosition   = pCameraTransform->GetPosition();
			originalRotation   = pCameraTransform->GetRotation();

			pCameraTransform->SetPosition(ZeroVector3);
			pCameraTransform->SetRotation(UnitQuaternion);

			const F32 aspect = pWindowSystem->GetWidth() / static_cast<F32>(pWindowSystem->GetHeight());

			currHeight = 5.0f;
			currWidth  = currHeight * aspect;

			pCamera->GetData().mType   = E_CAMERA_PROJECTION_TYPE::ORTHOGRAPHIC;
			pCamera->GetData().mParams = TVector2(currWidth, currHeight);
		});

		pTestCase->WaitForNextFrame();
		pTestCase->WaitForNextFrame();

		pTestCase->ExecuteAction([&]
		{
			if (!pCamera)
			{
				return;
			}

			TDE2_TEST_IS_TRUE(CMathUtils::Abs(pCamera->GetWidth() - currWidth) < 1e-3f);
			TDE2_TEST_IS_TRUE(CMathUtils::Abs(pCamera->GetHeight() - currHeight) < 1e-3f);

			const TVector3 rightTopPoint = WorldToNormalizedScreenPoint(*pCamera, TVector3(0.5f * currWidth, 0.5f * currHeight, 1.0f));
			const TVector3 leftBottomPoint = WorldToNormalizedScreenPoint(*pCamera, TVector3(-0.5f * currWidth, -0.5f * currHeight, 1.0f));

			TDE2_TEST_IS_TRUE(CMathUtils::Abs(rightTopPoint.x - 1.0f) < 1e-3f);
			TDE2_TEST_IS_TRUE(CMathUtils::Abs(rightTopPoint.y - 1.0f) < 1e-3f);
			TDE2_TEST_IS_TRUE(CMathUtils::Abs(leftBottomPoint.x - (-1.0f)) < 1e-3f);
			TDE2_TEST_IS_TRUE(CMathUtils::Abs(leftBottomPoint.y - (-1.0f)) < 1e-3f);

			IEngineCore* pEngineCore = CTestContext::Get()->GetEngineCore();
			auto pWindowSystem = pEngineCore->GetSubsystem<IWindowSystem>();

			const F32 aspect = pWindowSystem->GetWidth() / static_cast<F32>(pWindowSystem->GetHeight());

			currHeight = 10.0f;
			currWidth  = currHeight * aspect;

			pCamera->GetData().mParams = TVector2(currWidth, currHeight);
		});

		pTestCase->WaitForNextFrame();

		pTestCase->ExecuteAction([&]
		{
			if (!pCamera)
			{
				return;
			}

			TDE2_TEST_IS_TRUE(CMathUtils::Abs(pCamera->GetWidth() - currWidth) < 1e-3f);
			TDE2_TEST_IS_TRUE(CMathUtils::Abs(pCamera->GetHeight() - currHeight) < 1e-3f);

			const TVector3 rightTopPoint = WorldToNormalizedScreenPoint(*pCamera, TVector3(0.5f * currWidth, 0.5f * currHeight, 1.0f));

			TDE2_TEST_IS_TRUE(CMathUtils::Abs(rightTopPoint.x - 1.0f) < 1e-3f);
			TDE2_TEST_IS_TRUE(CMathUtils::Abs(rightTopPoint.y - 1.0f) < 1e-3f);

			pCamera->GetData() = originalCameraData;

			pCameraTransform->SetPosition(originalPosition);
			pCameraTransform->SetRotation(originalRotation);
		});

		pTestCase->WaitForNextFrame();
	}

	TDE2_TEST_CASE("TestWindowResize_ChangeWindowAspect_OrthographicExtentsShouldMatchViewportAspect")
	{
		static CCamera* pCamera = nullptr;
		static TCameraComponentData originalCameraData{};
		static U32 originalWindowWidth = 0;
		static U32 originalWindowHeight = 0;
		static F32 initialWindowAspect = 0.0f;
		static E_RESULT_CODE resizeResult = RC_OK;

		pTestCase->ExecuteAction([&]
		{
			IEngineCore* pEngineCore = CTestContext::Get()->GetEngineCore();
			auto pWindowSystem = pEngineCore->GetSubsystem<IWindowSystem>();
			auto pWorld = pEngineCore->GetSubsystem<ISceneManager>()->GetWorld();

			originalWindowWidth  = pWindowSystem->GetWidth();
			originalWindowHeight = pWindowSystem->GetHeight();
			initialWindowAspect  = originalWindowWidth / static_cast<F32>(originalWindowHeight);

			CEntity* pCameraEntity = GetActiveCameraEntity(pWorld.Get());
			TDE2_TEST_IS_TRUE(pCameraEntity);

			pCamera = pCameraEntity ? pCameraEntity->GetComponent<CCamera>() : nullptr;
			TDE2_TEST_IS_TRUE(pCamera);

			if (!pCamera)
			{
				return;
			}

			originalCameraData = pCamera->GetData();

			const F32 orthoHeight = 6.0f;

			pCamera->GetData().mType   = E_CAMERA_PROJECTION_TYPE::ORTHOGRAPHIC;
			pCamera->GetData().mParams = TVector2(orthoHeight * initialWindowAspect, orthoHeight);
		});

		pTestCase->WaitForNextFrame();

		pTestCase->ExecuteAction([&]
		{
			IEngineCore* pEngineCore = CTestContext::Get()->GetEngineCore();
			auto pWindowSystem = pEngineCore->GetSubsystem<IWindowSystem>();

			/// \note Choose a target aspect that is guaranteed to differ from the initial one
			const F32 targetAspect = CMathUtils::Abs(initialWindowAspect - 2.0f) > 0.1f ? 2.0f : 1.0f;

			const U32 newHeight = originalWindowHeight;
			const U32 newWidth  = static_cast<U32>(newHeight * targetAspect);

			resizeResult = pWindowSystem->SetScreenResolution(newWidth, newHeight);
		});

		pTestCase->WaitForNextFrame();
		pTestCase->WaitForNextFrame();

		pTestCase->ExecuteAction([&]
		{
			if (RC_OK != resizeResult)
			{
				return;
			}

			IEngineCore* pEngineCore = CTestContext::Get()->GetEngineCore();
			auto pWindowSystem = pEngineCore->GetSubsystem<IWindowSystem>();

			if (!pCamera)
			{
				return;
			}

			const F32 actualWindowAspect = pWindowSystem->GetWidth() / static_cast<F32>(pWindowSystem->GetHeight());

			TDE2_TEST_IS_TRUE(CMathUtils::Abs(actualWindowAspect - initialWindowAspect) > 0.05f);
			TDE2_TEST_IS_TRUE(pCamera->GetProjectionType() == E_CAMERA_PROJECTION_TYPE::ORTHOGRAPHIC);

			const F32 orthoAspect = pCamera->GetWidth() / pCamera->GetHeight();

			TDE2_TEST_IS_TRUE(CMathUtils::Abs(orthoAspect - actualWindowAspect) < 1e-3f);
		});

		pTestCase->ExecuteAction([&]
		{
			IEngineCore* pEngineCore = CTestContext::Get()->GetEngineCore();
			auto pWindowSystem = pEngineCore->GetSubsystem<IWindowSystem>();

			pWindowSystem->SetScreenResolution(originalWindowWidth, originalWindowHeight);

			if (pCamera)
			{
				pCamera->GetData() = originalCameraData;
			}
		});

		pTestCase->WaitForNextFrame();
	}

	TDE2_TEST_CASE("TestRenderSmoke_OrthographicCameraWithChangedExtents_SkyboxIsStillRendered")
	{
		static CEntity* pSkyboxEntity = nullptr;
		static CCamera* pCamera = nullptr;
		static TCameraComponentData originalCameraData{};

		pTestCase->ExecuteAction([&]
		{
			IEngineCore* pEngineCore = CTestContext::Get()->GetEngineCore();
			auto pWindowSystem = pEngineCore->GetSubsystem<IWindowSystem>();
			auto pSceneManager = pEngineCore->GetSubsystem<ISceneManager>();
			auto pWorld = pSceneManager->GetWorld();
			auto pMainScene = pSceneManager->GetScene(MainScene).Get();

			TDE2_TEST_IS_TRUE(pMainScene);

			pSkyboxEntity = pMainScene->CreateSkybox(pEngineCore->GetSubsystem<IResourceManager>().Get(), "DefaultResources/Textures/DefaultSkybox");
			TDE2_TEST_IS_TRUE(pSkyboxEntity);

			CEntity* pCameraEntity = GetActiveCameraEntity(pWorld.Get());
			TDE2_TEST_IS_TRUE(pCameraEntity);

			pCamera = pCameraEntity ? pCameraEntity->GetComponent<CCamera>() : nullptr;
			TDE2_TEST_IS_TRUE(pCamera);

			if (!pCamera)
			{
				return;
			}

			originalCameraData = pCamera->GetData();

			const F32 aspect = pWindowSystem->GetWidth() / static_cast<F32>(pWindowSystem->GetHeight());

			pCamera->GetData().mType   = E_CAMERA_PROJECTION_TYPE::ORTHOGRAPHIC;
			pCamera->GetData().mParams = TVector2(8.0f * aspect, 8.0f);
		});

		pTestCase->Wait(5.0f);

		pTestCase->ExecuteAction([&]
		{
			TDE2_TEST_IS_TRUE(PackColor32F(CTestContext::Get()->GetFrameBufferPixel(35, 35)) != 0x000000ff);

			if (!pCamera)
			{
				return;
			}

			IEngineCore* pEngineCore = CTestContext::Get()->GetEngineCore();
			auto pWindowSystem = pEngineCore->GetSubsystem<IWindowSystem>();

			const F32 aspect = pWindowSystem->GetWidth() / static_cast<F32>(pWindowSystem->GetHeight());

			pCamera->GetData().mParams = TVector2(4.0f * aspect, 4.0f);
		});

		pTestCase->WaitForNextFrame();

		pTestCase->ExecuteAction([&]
		{
			TDE2_TEST_IS_TRUE(PackColor32F(CTestContext::Get()->GetFrameBufferPixel(35, 35)) != 0x000000ff);

			IEngineCore* pEngineCore = CTestContext::Get()->GetEngineCore();
			auto pSceneManager = pEngineCore->GetSubsystem<ISceneManager>();
			auto pMainScene = pSceneManager->GetScene(MainScene).Get();

			if (pSkyboxEntity)
			{
				TDE2_TEST_IS_TRUE(RC_OK == pMainScene->RemoveEntity(pSkyboxEntity->GetId()));
			}

			if (pCamera)
			{
				pCamera->GetData() = originalCameraData;
			}
		});
	}

	TDE2_TEST_CASE("TestRenderSmoke_OrthographicCameraWithChangedExtents_SkydomeIsStillRendered")
	{
		static CEntity* pSkydomeEntity = nullptr;
		static CEntity* pLightEntity = nullptr;
		static CCamera* pCamera = nullptr;
		static CTransform* pCameraTransform = nullptr;
		static TCameraComponentData originalCameraData{};
		static TVector3 originalPosition;
		static TQuaternion originalRotation;
		static U32 width = 0;
		static U32 height = 0;
		static TColor32F bottomCenterColor{};
		static TColor32F bottomLeftColor{};

		pTestCase->ExecuteAction([&]
		{
			IEngineCore* pEngineCore = CTestContext::Get()->GetEngineCore();
			auto pWindowSystem = pEngineCore->GetSubsystem<IWindowSystem>();
			auto pSceneManager = pEngineCore->GetSubsystem<ISceneManager>();
			auto pWorld = pSceneManager->GetWorld();
			auto pMainScene = pSceneManager->GetScene(MainScene).Get();

			TDE2_TEST_IS_TRUE(pMainScene);

			pSkydomeEntity = pMainScene->CreateSkydome(pEngineCore->GetSubsystem<IResourceManager>().Get(), "DefaultResources/Materials/DefaultSkydome.material");
			TDE2_TEST_IS_TRUE(pSkydomeEntity);

			// \note The LUT-based skydome needs a sun light to produce non-black output
			pLightEntity = pMainScene->CreateDirectionalLight(TColorUtils::mWhite, 1.0f, TVector3(0.0f, -1.0f, 0.0f));
			TDE2_TEST_IS_TRUE(pLightEntity);

			CEntity* pCameraEntity = GetActiveCameraEntity(pWorld.Get());
			TDE2_TEST_IS_TRUE(pCameraEntity);

			pCamera = pCameraEntity ? pCameraEntity->GetComponent<CCamera>() : nullptr;
			pCameraTransform = pCameraEntity ? pCameraEntity->GetComponent<CTransform>() : nullptr;
			TDE2_TEST_IS_TRUE(pCamera && pCameraTransform);

			if (!pCamera || !pCameraTransform)
			{
				return;
			}

			originalCameraData = pCamera->GetData();
			originalPosition = pCameraTransform->GetPosition();
			originalRotation = pCameraTransform->GetRotation();

			// \note Place the camera at the center of the skydome to cover the degenerate clipping case
			pCameraTransform->SetPosition(ZeroVector3);
			pCameraTransform->SetRotation(UnitQuaternion);

			pCamera->GetData().mType   = E_CAMERA_PROJECTION_TYPE::PERSPECTIVE;
			pCamera->GetData().mParams = TVector2(CMathConstants::Pi * 0.5f, 1.0f);

			width = pWindowSystem->GetWidth();
			height = pWindowSystem->GetHeight();
		});

		pTestCase->Wait(5.0f);

		pTestCase->ExecuteAction([&]
		{
			TDE2_TEST_IS_TRUE(PackColor32F(CTestContext::Get()->GetFrameBufferPixel(35, 35)) != 0x000000ff);

			// \note The skydome color should be invariant to yaw when the sun direction is vertical
			bottomCenterColor = CTestContext::Get()->GetFrameBufferPixel(width / 2, height / 4);
			bottomLeftColor = CTestContext::Get()->GetFrameBufferPixel(width / 8, height / 8);

			pCameraTransform->SetRotation(TQuaternion(TVector3(0.0f, 0.02f, 0.0f)));
		});

		pTestCase->WaitForNextFrame();

		pTestCase->ExecuteAction([&]
		{
			const TColor32F rotatedBottomCenterColor = CTestContext::Get()->GetFrameBufferPixel(width / 2, height / 4);
			const TColor32F rotatedBottomLeftColor = CTestContext::Get()->GetFrameBufferPixel(width / 8, height / 8);

			TDE2_TEST_IS_TRUE(MaxAbsColorDiff(bottomCenterColor, rotatedBottomCenterColor) < 0.05f);
			TDE2_TEST_IS_TRUE(MaxAbsColorDiff(bottomLeftColor, rotatedBottomLeftColor) < 0.05f);

			if (!pCamera)
			{
				return;
			}

			IEngineCore* pEngineCore = CTestContext::Get()->GetEngineCore();
			auto pWindowSystem = pEngineCore->GetSubsystem<IWindowSystem>();

			const F32 aspect = pWindowSystem->GetWidth() / static_cast<F32>(pWindowSystem->GetHeight());

			pCameraTransform->SetRotation(UnitQuaternion);

			pCamera->GetData().mType   = E_CAMERA_PROJECTION_TYPE::ORTHOGRAPHIC;
			pCamera->GetData().mParams = TVector2(8.0f * aspect, 8.0f);
		});

		pTestCase->WaitForNextFrame();

		pTestCase->ExecuteAction([&]
		{
			TDE2_TEST_IS_TRUE(PackColor32F(CTestContext::Get()->GetFrameBufferPixel(35, 35)) != 0x000000ff);

			if (!pCamera)
			{
				return;
			}

			IEngineCore* pEngineCore = CTestContext::Get()->GetEngineCore();
			auto pWindowSystem = pEngineCore->GetSubsystem<IWindowSystem>();

			const F32 aspect = pWindowSystem->GetWidth() / static_cast<F32>(pWindowSystem->GetHeight());

			pCamera->GetData().mParams = TVector2(4.0f * aspect, 4.0f);
		});

		pTestCase->WaitForNextFrame();

		pTestCase->ExecuteAction([&]
		{
			TDE2_TEST_IS_TRUE(PackColor32F(CTestContext::Get()->GetFrameBufferPixel(35, 35)) != 0x000000ff);

			IEngineCore* pEngineCore = CTestContext::Get()->GetEngineCore();
			auto pSceneManager = pEngineCore->GetSubsystem<ISceneManager>();
			auto pMainScene = pSceneManager->GetScene(MainScene).Get();

			if (pSkydomeEntity)
			{
				TDE2_TEST_IS_TRUE(RC_OK == pMainScene->RemoveEntity(pSkydomeEntity->GetId()));
			}

			if (pLightEntity)
			{
				TDE2_TEST_IS_TRUE(RC_OK == pMainScene->RemoveEntity(pLightEntity->GetId()));
			}

			if (pCamera)
			{
				pCamera->GetData() = originalCameraData;
			}

			if (pCameraTransform)
			{
				pCameraTransform->SetPosition(originalPosition);
				pCameraTransform->SetRotation(originalRotation);
			}
		});
	}
}

#endif