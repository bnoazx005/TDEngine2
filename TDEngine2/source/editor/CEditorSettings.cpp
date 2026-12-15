#include "../../include/editor/CEditorSettings.h"
#include "../../include/core/IFile.h"
#define META_EXPORT_GRAPHICS_SECTION
#include "../../include/metadata.h"


#if TDE2_EDITORS_ENABLED

namespace TDEngine2
{
	struct TEditorSettingsArchiveKeys
	{
		static const std::string mMetaGroupId;
		static const std::string mLevelEditorSettingsGroupId;
		static const std::string mProfilerSettingsGroupId;
		static const std::string mCameraSettingsGroupId;
		
		struct TLevelEditorSettingsKeys
		{
			static const std::string mIsGridSnapEnabledKeyId;			
			static const std::string mSnapGridCellSizeKeyId;			
			static const std::string mIsGuidelinesSnapEnabledKeyId;			
			static const std::string mGuidelinesDisplayThresholdKeyId;			
			static const std::string mSnapDistanceKeyId;			
		};

		struct TProfilerSettingsKeys
		{
			static const std::string mIsCollectStartupProfileDataEnabledKeyId;
		};

		struct TCameraSettingsKeys
		{
			static const std::string mTypeKeyId;
			static const std::string mFieldOfViewKeyId;
			static const std::string mOrthoWidthKeyId;
			static const std::string mOrthoHeightKeyId;
		};
	};


	const std::string TEditorSettingsArchiveKeys::mLevelEditorSettingsGroupId = "level-editor-settings";
	const std::string TEditorSettingsArchiveKeys::mProfilerSettingsGroupId = "profiler-settings";
	const std::string TEditorSettingsArchiveKeys::mCameraSettingsGroupId = "camera-settings";
	const std::string TEditorSettingsArchiveKeys::mMetaGroupId = "meta";

	const std::string TEditorSettingsArchiveKeys::TLevelEditorSettingsKeys::mIsGridSnapEnabledKeyId = "is-grid-snap-enabled";
	const std::string TEditorSettingsArchiveKeys::TLevelEditorSettingsKeys::mSnapGridCellSizeKeyId = "snap-grid-cell-size";
	const std::string TEditorSettingsArchiveKeys::TLevelEditorSettingsKeys::mIsGuidelinesSnapEnabledKeyId = "is_guidelines-snap-enabled";
	const std::string TEditorSettingsArchiveKeys::TLevelEditorSettingsKeys::mGuidelinesDisplayThresholdKeyId = "guidelines-display-threshold";
	const std::string TEditorSettingsArchiveKeys::TLevelEditorSettingsKeys::mSnapDistanceKeyId = "snap-distance";

	const std::string TEditorSettingsArchiveKeys::TProfilerSettingsKeys::mIsCollectStartupProfileDataEnabledKeyId = "collect-startup-profiler-data";

	const std::string TEditorSettingsArchiveKeys::TCameraSettingsKeys::mTypeKeyId = "projection-type";
	const std::string TEditorSettingsArchiveKeys::TCameraSettingsKeys::mFieldOfViewKeyId = "fov";
	const std::string TEditorSettingsArchiveKeys::TCameraSettingsKeys::mOrthoWidthKeyId = "ortho-width";
	const std::string TEditorSettingsArchiveKeys::TCameraSettingsKeys::mOrthoHeightKeyId = "ortho-height";

	CEditorSettings::CEditorSettings():
		CBaseObject()
	{
	}


	static E_RESULT_CODE LoadLevelEditorSettings(IArchiveReader* pFileReader, CEditorSettings& editorSettings)
	{
		E_RESULT_CODE result = RC_OK;

		auto& levelEditorSettings = editorSettings.mLevelEditorSettings;

		result = result | pFileReader->BeginGroup(TEditorSettingsArchiveKeys::mLevelEditorSettingsGroupId);
		{
			levelEditorSettings.mIsGridSnapEnabled = pFileReader->GetBool(TEditorSettingsArchiveKeys::TLevelEditorSettingsKeys::mIsGridSnapEnabledKeyId, false);			
			levelEditorSettings.mSnapGridCellSize = pFileReader->GetFloat(TEditorSettingsArchiveKeys::TLevelEditorSettingsKeys::mSnapGridCellSizeKeyId, 10.0f);			
			levelEditorSettings.mIsGuidelinesSnapEnabled = pFileReader->GetBool(TEditorSettingsArchiveKeys::TLevelEditorSettingsKeys::mIsGuidelinesSnapEnabledKeyId, false);
			levelEditorSettings.mGuidelinesDisplayThreshold = pFileReader->GetFloat(TEditorSettingsArchiveKeys::TLevelEditorSettingsKeys::mGuidelinesDisplayThresholdKeyId, 20.0f);			
			levelEditorSettings.mSnapDistance = pFileReader->GetFloat(TEditorSettingsArchiveKeys::TLevelEditorSettingsKeys::mSnapDistanceKeyId, 0.5f);			
		}
		result = result | pFileReader->EndGroup();

		return result;
	}


	static E_RESULT_CODE LoadProfilerSettings(IArchiveReader* pFileReader, CEditorSettings& editorSettings)
	{
		E_RESULT_CODE result = RC_OK;

		auto& profilerSettings = editorSettings.mProfilerSettings;

		result = result | pFileReader->BeginGroup(TEditorSettingsArchiveKeys::mProfilerSettingsGroupId);
		{
			profilerSettings.mIsCollectStartupProfileDataEnabled = pFileReader->GetBool(TEditorSettingsArchiveKeys::TProfilerSettingsKeys::mIsCollectStartupProfileDataEnabledKeyId, false);
		}
		result = result | pFileReader->EndGroup();

		return result;
	}


	static E_RESULT_CODE LoadCameraSettings(IArchiveReader* pFileReader, CEditorSettings& editorSettings)
	{
		E_RESULT_CODE result = RC_OK;

		auto& cameraSettings = editorSettings.mCameraSettings;

		result = result | pFileReader->BeginGroup(TEditorSettingsArchiveKeys::mCameraSettingsGroupId);
		{
			cameraSettings.mType = Meta::EnumTrait<E_CAMERA_PROJECTION_TYPE>::FromString(pFileReader->GetString(TEditorSettingsArchiveKeys::TCameraSettingsKeys::mTypeKeyId, TDE2_STRINGIFY(PERSPECTIVE)));

			cameraSettings.mParams = TVector2
			{
				cameraSettings.mType == E_CAMERA_PROJECTION_TYPE::PERSPECTIVE 
					? pFileReader->GetFloat(TEditorSettingsArchiveKeys::TCameraSettingsKeys::mFieldOfViewKeyId, CMathConstants::Pi * 0.5f)
					: pFileReader->GetFloat(TEditorSettingsArchiveKeys::TCameraSettingsKeys::mOrthoHeightKeyId, 10.0f),
				cameraSettings.mType == E_CAMERA_PROJECTION_TYPE::PERSPECTIVE 
					? 1.0f 
					: pFileReader->GetFloat(TEditorSettingsArchiveKeys::TCameraSettingsKeys::mOrthoHeightKeyId, 10.0f),
			};
		}
		result = result | pFileReader->EndGroup();

		return result;
	}


	E_RESULT_CODE CEditorSettings::Init(IArchiveReader* pFileReader)
	{
		if (!pFileReader)
		{
			return RC_INVALID_ARGS;
		}

		E_RESULT_CODE result = RC_OK;

		pFileReader->BeginGroup(TEditorSettingsArchiveKeys::mMetaGroupId);
		{
			if (pFileReader->GetString("resource-type") != "editor-settings")
			{
				return RC_INVALID_FILE;
			}
		}		
		pFileReader->EndGroup();

		result = result | LoadLevelEditorSettings(pFileReader, *this);
		result = result | LoadProfilerSettings(pFileReader, *this);
		result = result | LoadCameraSettings(pFileReader, *this);
		
		return RC_OK;
	}

	TDE2_API TPtr<CEditorSettings> CEditorSettings::Get()
	{
		static TPtr<CEditorSettings> pInstance = TPtr<CEditorSettings>(new (std::nothrow) CEditorSettings());
		return pInstance;
	}
}

#endif