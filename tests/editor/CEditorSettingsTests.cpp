#include <catch2/catch_test_macros.hpp>
#include <TDEngine2.h>
#include <functional>


using namespace TDEngine2;


#if TDE2_EDITORS_ENABLED

namespace
{
	E_RESULT_CODE InitEditorSettingsFromArchive(const std::function<void(IYAMLFileWriter*)>& setupArchive)
	{
		E_RESULT_CODE result = RC_OK;

		auto pStream = TPtr<TDEngine2::IStream>(CreateMemoryIOStream(Wrench::StringUtils::GetEmptyStr(), {}, result));
		if (!pStream)
		{
			return result;
		}

		IYAMLFileWriter* pWriter = dynamic_cast<IYAMLFileWriter*>(CreateYAMLFileWriter(nullptr, pStream, result));
		if (!pWriter)
		{
			return result;
		}

		pWriter->BeginGroup("meta");
		pWriter->SetString("resource-type", "editor-settings");
		pWriter->EndGroup();

		setupArchive(pWriter);

		if (RC_OK != pWriter->Close())
		{
			return RC_FAIL;
		}

		IYAMLFileReader* pReader = dynamic_cast<IYAMLFileReader*>(CreateYAMLFileReader(nullptr, pStream, result));
		if (!pReader)
		{
			return result;
		}

		return CEditorSettings::Get()->Init(pReader);
	}
}


TEST_CASE("CEditorSettings Tests")
{
	SECTION("TestInit_LoadOrthographicWidthAndHeight_ValuesAreTakenFromDistinctKeys")
	{
		E_RESULT_CODE result = RC_OK;

		result = InitEditorSettingsFromArchive([](IYAMLFileWriter* pWriter)
		{
			pWriter->BeginGroup("camera-settings");
			{
				pWriter->SetString("projection-type", "ORTHOGRAPHIC");
				pWriter->SetFloat("ortho-width", 16.0f);
				pWriter->SetFloat("ortho-height", 9.0f);
			}
			pWriter->EndGroup();
		});

		REQUIRE(RC_OK == result);

		const auto& cameraSettings = CEditorSettings::Get()->mCameraSettings;

		REQUIRE(cameraSettings.mType == E_CAMERA_PROJECTION_TYPE::ORTHOGRAPHIC);
		REQUIRE(CMathUtils::Abs(cameraSettings.mParams.x - 16.0f) < 1e-4f);
		REQUIRE(CMathUtils::Abs(cameraSettings.mParams.y - 9.0f) < 1e-4f);
	}

	SECTION("TestInit_LoadOrthographicSettingsWithMissingKeys_DefaultValuesAreUsed")
	{
		E_RESULT_CODE result = RC_OK;

		result = InitEditorSettingsFromArchive([](IYAMLFileWriter* pWriter)
		{
			pWriter->BeginGroup("camera-settings");
			{
				pWriter->SetString("projection-type", "ORTHOGRAPHIC");
				pWriter->SetFloat("ortho-width", 12.0f);
			}
			pWriter->EndGroup();
		});

		REQUIRE(RC_OK == result);

		const auto& cameraSettings = CEditorSettings::Get()->mCameraSettings;

		REQUIRE(cameraSettings.mType == E_CAMERA_PROJECTION_TYPE::ORTHOGRAPHIC);
		REQUIRE(CMathUtils::Abs(cameraSettings.mParams.x - 12.0f) < 1e-4f);
		REQUIRE(CMathUtils::Abs(cameraSettings.mParams.y - 10.0f) < 1e-4f);
	}

	SECTION("TestInit_LoadCameraSettingsWithInvalidResourceType_ReturnsError")
	{
		E_RESULT_CODE result = RC_OK;

		auto pStream = TPtr<TDEngine2::IStream>(CreateMemoryIOStream(Wrench::StringUtils::GetEmptyStr(), {}, result));
		REQUIRE(pStream);

		IYAMLFileWriter* pWriter = dynamic_cast<IYAMLFileWriter*>(CreateYAMLFileWriter(nullptr, pStream, result));
		REQUIRE(pWriter);

		pWriter->BeginGroup("meta");
		pWriter->SetString("resource-type", "material");
		pWriter->EndGroup();

		REQUIRE(RC_OK == pWriter->Close());

		IYAMLFileReader* pReader = dynamic_cast<IYAMLFileReader*>(CreateYAMLFileReader(nullptr, pStream, result));
		REQUIRE(pReader);

		REQUIRE(RC_INVALID_FILE == CEditorSettings::Get()->Init(pReader));
	}
}

#endif
