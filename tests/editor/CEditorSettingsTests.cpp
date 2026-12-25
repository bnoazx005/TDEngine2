#include <catch2/catch_test_macros.hpp>
#include <TDEngine2.h>
#define META_EXPORT_GRAPHICS_SECTION
#include <metadata.h>
#include <functional>


using namespace TDEngine2;


#if TDE2_EDITORS_ENABLED

namespace
{
	constexpr F32 FloatEpsilon = 1e-4f;


	void RequireFloatEquals(F32 actual, F32 expected)
	{
		REQUIRE(CMathUtils::Abs(actual - expected) < FloatEpsilon);
	}


	void RequireSettingsEqual(const TLevelEditorSettings& actual, const TLevelEditorSettings& expected)
	{
		REQUIRE(actual.mIsGridSnapEnabled == expected.mIsGridSnapEnabled);
		REQUIRE(actual.mIsGuidelinesSnapEnabled == expected.mIsGuidelinesSnapEnabled);
		RequireFloatEquals(actual.mSnapGridCellSize, expected.mSnapGridCellSize);
		RequireFloatEquals(actual.mGuidelinesDisplayThreshold, expected.mGuidelinesDisplayThreshold);
		RequireFloatEquals(actual.mSnapDistance, expected.mSnapDistance);
	}


	void RequireSettingsEqual(const TProfilerSettings& actual, const TProfilerSettings& expected)
	{
		REQUIRE(actual.mIsCollectStartupProfileDataEnabled == expected.mIsCollectStartupProfileDataEnabled);
	}


	void RequireSettingsEqual(const TEditorCameraSettings& actual, const TEditorCameraSettings& expected)
	{
		REQUIRE(actual.mType == expected.mType);
		RequireFloatEquals(actual.mFov, expected.mFov);
		RequireFloatEquals(actual.mOrthoSize, expected.mOrthoSize);
		RequireFloatEquals(actual.mZNear, expected.mZNear);
		RequireFloatEquals(actual.mZFar, expected.mZFar);
	}


	void WriteEditorSettingsMetaGroup(IYAMLFileWriter* pWriter)
	{
		pWriter->BeginGroup("meta");
		pWriter->SetString("resource-type", "editor-settings");
		pWriter->EndGroup();
	}


	TPtr<TDEngine2::IStream> CreateArchiveStream(const std::function<void(IYAMLFileWriter*)>& setupArchive, E_RESULT_CODE& result)
	{
		result = RC_OK;

		auto pStream = TPtr<TDEngine2::IStream>(CreateMemoryIOStream(Wrench::StringUtils::GetEmptyStr(), {}, result));
		if (!pStream)
		{
			return nullptr;
		}

		IYAMLFileWriter* pWriter = dynamic_cast<IYAMLFileWriter*>(CreateYAMLFileWriter(nullptr, pStream, result));
		if (!pWriter)
		{
			return nullptr;
		}

		setupArchive(pWriter);

		result = pWriter->Close();
		if (RC_OK != result)
		{
			return nullptr;
		}

		return pStream;
	}


	E_RESULT_CODE InitEditorSettingsFromArchive(const std::function<void(IYAMLFileWriter*)>& setupArchive)
	{
		E_RESULT_CODE result = RC_OK;

		auto pStream = CreateArchiveStream(setupArchive, result);
		if (!pStream)
		{
			return result;
		}

		IYAMLFileReader* pReader = dynamic_cast<IYAMLFileReader*>(CreateYAMLFileReader(nullptr, pStream, result));
		if (!pReader)
		{
			return result;
		}

		return CEditorSettings::Get()->Init(pReader);
	}


	E_RESULT_CODE LoadEditorSettingsFromArchive(const std::function<void(IYAMLFileWriter*)>& setupArchive)
	{
		E_RESULT_CODE result = RC_OK;

		auto pStream = CreateArchiveStream(setupArchive, result);
		if (!pStream)
		{
			return result;
		}

		IYAMLFileReader* pReader = dynamic_cast<IYAMLFileReader*>(CreateYAMLFileReader(nullptr, pStream, result));
		if (!pReader)
		{
			return result;
		}

		return CEditorSettings::Get()->Load(pReader);
	}


	TPtr<TDEngine2::IStream> SaveEditorSettingsToStream(E_RESULT_CODE& result)
	{
		result = RC_OK;

		auto pStream = TPtr<TDEngine2::IStream>(CreateMemoryIOStream(Wrench::StringUtils::GetEmptyStr(), {}, result));
		if (!pStream)
		{
			return nullptr;
		}

		IYAMLFileWriter* pWriter = dynamic_cast<IYAMLFileWriter*>(CreateYAMLFileWriter(nullptr, pStream, result));
		if (!pWriter)
		{
			return nullptr;
		}

		result = CEditorSettings::Get()->Save(pWriter);
		if (RC_OK != result)
		{
			return nullptr;
		}

		result = pWriter->Close();
		if (RC_OK != result)
		{
			return nullptr;
		}

		return pStream;
	}
}


TEST_CASE("CEditorSettings Tests")
{
	SECTION("TestDefaultValues_DefaultConstructedSettings_HaveExpectedValues")
	{
		const TLevelEditorSettings levelEditorSettings{};

		REQUIRE_FALSE(levelEditorSettings.mIsGridSnapEnabled);
		REQUIRE(levelEditorSettings.mIsGuidelinesSnapEnabled);
		RequireFloatEquals(levelEditorSettings.mSnapGridCellSize, 20.0f);
		RequireFloatEquals(levelEditorSettings.mGuidelinesDisplayThreshold, 20.0f);
		RequireFloatEquals(levelEditorSettings.mSnapDistance, 5.0f);

		const TProfilerSettings profilerSettings{};

		REQUIRE_FALSE(profilerSettings.mIsCollectStartupProfileDataEnabled);

		const TEditorCameraSettings cameraSettings{};

		REQUIRE(cameraSettings.mType == E_CAMERA_PROJECTION_TYPE::PERSPECTIVE);
		RequireFloatEquals(cameraSettings.mFov, CMathConstants::Pi * 0.5f);
		RequireFloatEquals(cameraSettings.mOrthoSize, 3.0f);
		RequireFloatEquals(cameraSettings.mZNear, 0.01f);
		RequireFloatEquals(cameraSettings.mZFar, 1000.0f);
	}

	SECTION("TestInit_ArchiveWithAllSettings_AllFieldsAreLoaded")
	{
		TLevelEditorSettings expectedLevelEditorSettings;
		expectedLevelEditorSettings.mIsGridSnapEnabled = true;
		expectedLevelEditorSettings.mIsGuidelinesSnapEnabled = false;
		expectedLevelEditorSettings.mSnapGridCellSize = 12.5f;
		expectedLevelEditorSettings.mGuidelinesDisplayThreshold = 7.5f;
		expectedLevelEditorSettings.mSnapDistance = 2.5f;

		TProfilerSettings expectedProfilerSettings;
		expectedProfilerSettings.mIsCollectStartupProfileDataEnabled = true;

		TEditorCameraSettings expectedCameraSettings;
		expectedCameraSettings.mType = E_CAMERA_PROJECTION_TYPE::ORTHOGRAPHIC;
		expectedCameraSettings.mFov = 1.25f;
		expectedCameraSettings.mOrthoSize = 9.5f;
		expectedCameraSettings.mZNear = 0.25f;
		expectedCameraSettings.mZFar = 750.0f;

		E_RESULT_CODE result = InitEditorSettingsFromArchive([&expectedLevelEditorSettings, &expectedProfilerSettings, &expectedCameraSettings](IYAMLFileWriter* pWriter)
		{
			WriteEditorSettingsMetaGroup(pWriter);

			pWriter->BeginGroup("level-editor-settings");
			{
				pWriter->SetBool("is_grid_snap_enabled", expectedLevelEditorSettings.mIsGridSnapEnabled);
				pWriter->SetBool("is_guidelines_snap_enabled", expectedLevelEditorSettings.mIsGuidelinesSnapEnabled);
				pWriter->SetFloat("snap_grid_cell_size", expectedLevelEditorSettings.mSnapGridCellSize);
				pWriter->SetFloat("guidelines_display_threshold", expectedLevelEditorSettings.mGuidelinesDisplayThreshold);
				pWriter->SetFloat("snap_distance", expectedLevelEditorSettings.mSnapDistance);
			}
			pWriter->EndGroup();

			pWriter->BeginGroup("profiler-settings");
			{
				pWriter->SetBool("collect_startup_profiler_data", expectedProfilerSettings.mIsCollectStartupProfileDataEnabled);
			}
			pWriter->EndGroup();

			pWriter->BeginGroup("camera-settings");
			{
				pWriter->SetString("projection_type", "ORTHOGRAPHIC");
				pWriter->SetFloat("fov", expectedCameraSettings.mFov);
				pWriter->SetFloat("ortho_size", expectedCameraSettings.mOrthoSize);
				pWriter->SetFloat("znear", expectedCameraSettings.mZNear);
				pWriter->SetFloat("zfar", expectedCameraSettings.mZFar);
			}
			pWriter->EndGroup();
		});

		REQUIRE(RC_OK == result);

		CEditorSettings* pSettings = CEditorSettings::Get().Get();

		RequireSettingsEqual(pSettings->mLevelEditorSettings, expectedLevelEditorSettings);
		RequireSettingsEqual(pSettings->mProfilerSettings, expectedProfilerSettings);
		RequireSettingsEqual(pSettings->mCameraSettings, expectedCameraSettings);
	}

	SECTION("TestLoad_PerspectiveCameraSettings_AllCameraFieldsAreLoadedIndependently")
	{
		TEditorCameraSettings expectedCameraSettings;
		expectedCameraSettings.mType = E_CAMERA_PROJECTION_TYPE::PERSPECTIVE;
		expectedCameraSettings.mFov = 1.1f;
		expectedCameraSettings.mOrthoSize = 4.5f;
		expectedCameraSettings.mZNear = 0.02f;
		expectedCameraSettings.mZFar = 2000.0f;

		E_RESULT_CODE result = LoadEditorSettingsFromArchive([&expectedCameraSettings](IYAMLFileWriter* pWriter)
		{
			WriteEditorSettingsMetaGroup(pWriter);

			pWriter->BeginGroup("camera-settings");
			{
				pWriter->SetString("projection_type", "PERSPECTIVE");
				pWriter->SetFloat("fov", expectedCameraSettings.mFov);
				pWriter->SetFloat("ortho_size", expectedCameraSettings.mOrthoSize);
				pWriter->SetFloat("znear", expectedCameraSettings.mZNear);
				pWriter->SetFloat("zfar", expectedCameraSettings.mZFar);
			}
			pWriter->EndGroup();
		});

		REQUIRE(RC_OK == result);

		RequireSettingsEqual(CEditorSettings::Get()->mCameraSettings, expectedCameraSettings);
	}

	SECTION("TestSave_AllSettings_ArchiveContainsExpectedGroupsAndKeys")
	{
		CEditorSettings* pSettings = CEditorSettings::Get().Get();

		pSettings->mLevelEditorSettings.mIsGridSnapEnabled = true;
		pSettings->mLevelEditorSettings.mIsGuidelinesSnapEnabled = false;
		pSettings->mLevelEditorSettings.mSnapGridCellSize = 12.5f;
		pSettings->mLevelEditorSettings.mGuidelinesDisplayThreshold = 7.5f;
		pSettings->mLevelEditorSettings.mSnapDistance = 2.5f;

		pSettings->mProfilerSettings.mIsCollectStartupProfileDataEnabled = true;

		pSettings->mCameraSettings.mType = E_CAMERA_PROJECTION_TYPE::ORTHOGRAPHIC;
		pSettings->mCameraSettings.mFov = 1.25f;
		pSettings->mCameraSettings.mOrthoSize = 9.5f;
		pSettings->mCameraSettings.mZNear = 0.25f;
		pSettings->mCameraSettings.mZFar = 750.0f;

		E_RESULT_CODE result = RC_OK;

		auto pStream = SaveEditorSettingsToStream(result);
		REQUIRE(RC_OK == result);
		REQUIRE(pStream);

		IYAMLFileReader* pReader = dynamic_cast<IYAMLFileReader*>(CreateYAMLFileReader(nullptr, pStream, result));
		REQUIRE(pReader);

		REQUIRE(RC_OK == pReader->BeginGroup("meta"));
		REQUIRE(pReader->GetString("resource-type") == "editor-settings");
		REQUIRE(RC_OK == pReader->EndGroup());

		REQUIRE(RC_OK == pReader->BeginGroup("level-editor-settings"));
		REQUIRE(pReader->GetBool("is_grid_snap_enabled", false) == true);
		REQUIRE(pReader->GetBool("is_guidelines_snap_enabled", true) == false);
		RequireFloatEquals(pReader->GetFloat("snap_grid_cell_size"), 12.5f);
		RequireFloatEquals(pReader->GetFloat("guidelines_display_threshold"), 7.5f);
		RequireFloatEquals(pReader->GetFloat("snap_distance"), 2.5f);
		REQUIRE(RC_OK == pReader->EndGroup());

		REQUIRE(RC_OK == pReader->BeginGroup("profiler-settings"));
		REQUIRE(pReader->GetBool("collect_startup_profiler_data", false) == true);
		REQUIRE(RC_OK == pReader->EndGroup());

		REQUIRE(RC_OK == pReader->BeginGroup("camera-settings"));
		REQUIRE(pReader->GetString("projection_type") == "ORTHOGRAPHIC");
		RequireFloatEquals(pReader->GetFloat("fov"), 1.25f);
		RequireFloatEquals(pReader->GetFloat("ortho_size"), 9.5f);
		RequireFloatEquals(pReader->GetFloat("znear"), 0.25f);
		RequireFloatEquals(pReader->GetFloat("zfar"), 750.0f);
		REQUIRE(RC_OK == pReader->EndGroup());
	}

	SECTION("TestSaveAndLoad_RoundTrip_RestoresAllSettings")
	{
		TLevelEditorSettings expectedLevelEditorSettings;
		expectedLevelEditorSettings.mIsGridSnapEnabled = true;
		expectedLevelEditorSettings.mIsGuidelinesSnapEnabled = false;
		expectedLevelEditorSettings.mSnapGridCellSize = 12.5f;
		expectedLevelEditorSettings.mGuidelinesDisplayThreshold = 7.5f;
		expectedLevelEditorSettings.mSnapDistance = 2.5f;

		TProfilerSettings expectedProfilerSettings;
		expectedProfilerSettings.mIsCollectStartupProfileDataEnabled = true;

		TEditorCameraSettings expectedCameraSettings;
		expectedCameraSettings.mType = E_CAMERA_PROJECTION_TYPE::PERSPECTIVE;
		expectedCameraSettings.mFov = 1.25f;
		expectedCameraSettings.mOrthoSize = 4.5f;
		expectedCameraSettings.mZNear = 0.25f;
		expectedCameraSettings.mZFar = 2000.0f;

		CEditorSettings* pSettings = CEditorSettings::Get().Get();
		pSettings->mLevelEditorSettings = expectedLevelEditorSettings;
		pSettings->mProfilerSettings = expectedProfilerSettings;
		pSettings->mCameraSettings = expectedCameraSettings;

		E_RESULT_CODE result = RC_OK;

		auto pStream = SaveEditorSettingsToStream(result);
		REQUIRE(RC_OK == result);
		REQUIRE(pStream);

		pSettings->mLevelEditorSettings.mIsGridSnapEnabled = false;
		pSettings->mLevelEditorSettings.mIsGuidelinesSnapEnabled = true;
		pSettings->mLevelEditorSettings.mSnapGridCellSize = 0.0f;
		pSettings->mLevelEditorSettings.mGuidelinesDisplayThreshold = 0.0f;
		pSettings->mLevelEditorSettings.mSnapDistance = 0.0f;

		pSettings->mProfilerSettings.mIsCollectStartupProfileDataEnabled = false;

		pSettings->mCameraSettings.mType = E_CAMERA_PROJECTION_TYPE::ORTHOGRAPHIC;
		pSettings->mCameraSettings.mFov = 0.0f;
		pSettings->mCameraSettings.mOrthoSize = 0.0f;
		pSettings->mCameraSettings.mZNear = 0.0f;
		pSettings->mCameraSettings.mZFar = 0.0f;

		IYAMLFileReader* pReader = dynamic_cast<IYAMLFileReader*>(CreateYAMLFileReader(nullptr, pStream, result));
		REQUIRE(pReader);

		REQUIRE(RC_OK == pSettings->Load(pReader));

		RequireSettingsEqual(pSettings->mLevelEditorSettings, expectedLevelEditorSettings);
		RequireSettingsEqual(pSettings->mProfilerSettings, expectedProfilerSettings);
		RequireSettingsEqual(pSettings->mCameraSettings, expectedCameraSettings);
	}

	SECTION("TempDebug_CameraEnumLoad")
	{
		E_RESULT_CODE result = RC_OK;
		auto pStream = CreateArchiveStream([](IYAMLFileWriter* pWriter)
		{
			pWriter->BeginGroup("camera-settings");
			pWriter->SetString("projection_type", "ORTHOGRAPHIC");
			pWriter->SetFloat("fov", 1.25f);
			pWriter->EndGroup();
		}, result);
		REQUIRE(pStream);

		IYAMLFileReader* pReader = dynamic_cast<IYAMLFileReader*>(CreateYAMLFileReader(nullptr, pStream, result));
		REQUIRE(pReader);
		REQUIRE(RC_OK == pReader->BeginGroup("camera-settings"));
		WARN("projection_type = '" << pReader->GetString("projection_type") << "'");

		auto direct = Deserialize<E_CAMERA_PROJECTION_TYPE>(pReader, "projection_type");
		WARN("direct ok=" << direct.IsOk() << " value=" << static_cast<int>(direct.Get()));
		auto loaded = TEditorCameraSettings::Load(pReader);
		REQUIRE(loaded.IsOk());
		WARN("fromstring = " << static_cast<int>(Meta::EnumTrait<E_CAMERA_PROJECTION_TYPE>::FromString("ORTHOGRAPHIC")));
		WARN("loaded type = " << static_cast<int>(loaded.Get().mType) << " fov=" << loaded.Get().mFov);
		REQUIRE(loaded.Get().mType == E_CAMERA_PROJECTION_TYPE::ORTHOGRAPHIC);
	}

	SECTION("TestInit_InvalidResourceType_ReturnsInvalidFile")
	{
		E_RESULT_CODE result = InitEditorSettingsFromArchive([](IYAMLFileWriter* pWriter)
		{
			pWriter->BeginGroup("meta");
			pWriter->SetString("resource-type", "material");
			pWriter->EndGroup();
		});

		REQUIRE(RC_INVALID_FILE == result);
	}

	SECTION("TestLoad_MissingResourceType_ReturnsInvalidFile")
	{
		E_RESULT_CODE result = LoadEditorSettingsFromArchive([](IYAMLFileWriter* pWriter)
		{
			pWriter->BeginGroup("meta");
			pWriter->SetString("type", "editor-settings");
			pWriter->EndGroup();
		});

		REQUIRE(RC_INVALID_FILE == result);
	}

	SECTION("TestSerialization_NullArguments_ReturnInvalidArgs")
	{
		CEditorSettings* pSettings = CEditorSettings::Get().Get();
		REQUIRE(pSettings != nullptr);

		ISerializable* pSerializable = dynamic_cast<ISerializable*>(pSettings);
		REQUIRE(pSerializable != nullptr);

		REQUIRE(RC_INVALID_ARGS == pSettings->Init(nullptr));
		REQUIRE(RC_INVALID_ARGS == pSerializable->Load(nullptr));
		REQUIRE(RC_INVALID_ARGS == pSerializable->Save(nullptr));
	}
}

#endif
