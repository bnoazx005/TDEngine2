#include "../../include/editor/CEditorSettings.h"
#include "../../include/core/IFile.h"
#define META_EXPORT_GRAPHICS_SECTION
#define META_EXPORT_EDITOR_SECTION
#include "../../include/metadata.h"


#if TDE2_EDITORS_ENABLED

namespace TDEngine2
{
	TDE2_DEFINE_SERIALIZABLE_TYPE(TLevelEditorSettings);
	TDE2_DEFINE_SERIALIZABLE_TYPE(TProfilerSettings);
	TDE2_DEFINE_SERIALIZABLE_TYPE(TEditorCameraSettings);


	struct TEditorSettingsArchiveKeys
	{
		static const std::string mMetaGroupId;
		static const std::string mLevelEditorSettingsGroupId;
		static const std::string mProfilerSettingsGroupId;
		static const std::string mCameraSettingsGroupId;
	};


	const std::string TEditorSettingsArchiveKeys::mLevelEditorSettingsGroupId = "level-editor-settings";
	const std::string TEditorSettingsArchiveKeys::mProfilerSettingsGroupId = "profiler-settings";
	const std::string TEditorSettingsArchiveKeys::mCameraSettingsGroupId = "camera-settings";
	const std::string TEditorSettingsArchiveKeys::mMetaGroupId = "meta";


	CEditorSettings::CEditorSettings():
		CBaseObject()
	{
	}


	E_RESULT_CODE CEditorSettings::Init(IArchiveReader* pFileReader)
	{
		if (!pFileReader)
		{
			return RC_INVALID_ARGS;
		}

		E_RESULT_CODE result = Load(pFileReader);
		if (RC_OK != result)
		{
			return result;
		}
		
		mIsInitialized = true;

		return RC_OK;
	}


	template <typename TSettings>
	E_RESULT_CODE LoadSettingsGroup(IArchiveReader* pReader, const std::string& groupId, TSettings& settings)
	{
		E_RESULT_CODE result = pReader->BeginGroup(groupId);
		if (result != RC_OK)
		{
			return result;
		}

		auto&& loadedSettingsResult = TSettings::Load(pReader);
		result = result | pReader->EndGroup();

		if (loadedSettingsResult.HasError())
		{
			return loadedSettingsResult.GetError();
		}

		settings = loadedSettingsResult.Get();

		return result;
	}


	template <typename TSettings>
	E_RESULT_CODE SaveSettingsGroup(IArchiveWriter* pWriter, const std::string& groupId, const TSettings& settings)
	{
		E_RESULT_CODE result = pWriter->BeginGroup(groupId);
		if (result != RC_OK)
		{
			return result;
		}

		result = result | TSettings::Save(pWriter, settings);
		result = result | pWriter->EndGroup();

		return result;
	}


	E_RESULT_CODE CEditorSettings::Load(IArchiveReader* pReader)
	{
		if (!pReader)
		{
			return RC_INVALID_ARGS;
		}

		E_RESULT_CODE result = pReader->BeginGroup(TEditorSettingsArchiveKeys::mMetaGroupId);
		if (result != RC_OK)
		{
			return result;
		}

		const std::string resourceType = pReader->GetString("resource-type");
		result = result | pReader->EndGroup();

		if (resourceType != "editor-settings")
		{
			return RC_INVALID_FILE;
		}

		result = result | LoadSettingsGroup(pReader, TEditorSettingsArchiveKeys::mLevelEditorSettingsGroupId, mLevelEditorSettings);
		result = result | LoadSettingsGroup(pReader, TEditorSettingsArchiveKeys::mProfilerSettingsGroupId, mProfilerSettings);
		result = result | LoadSettingsGroup(pReader, TEditorSettingsArchiveKeys::mCameraSettingsGroupId, mCameraSettings);

		return result;
	}

	E_RESULT_CODE CEditorSettings::Save(IArchiveWriter* pWriter)
	{
		if (!pWriter)
		{
			return RC_INVALID_ARGS;
		}

		E_RESULT_CODE result = pWriter->BeginGroup(TEditorSettingsArchiveKeys::mMetaGroupId);
		if (result != RC_OK)
		{
			return result;
		}

		result = result | pWriter->SetString("resource-type", "editor-settings");
		result = result | pWriter->EndGroup();

		result = result | SaveSettingsGroup(pWriter, TEditorSettingsArchiveKeys::mLevelEditorSettingsGroupId, mLevelEditorSettings);
		result = result | SaveSettingsGroup(pWriter, TEditorSettingsArchiveKeys::mProfilerSettingsGroupId, mProfilerSettings);
		result = result | SaveSettingsGroup(pWriter, TEditorSettingsArchiveKeys::mCameraSettingsGroupId, mCameraSettings);

		return result;
	}


	TDE2_API TPtr<CEditorSettings> CEditorSettings::Get()
	{
		static TPtr<CEditorSettings> pInstance = TPtr<CEditorSettings>(new (std::nothrow) CEditorSettings());
		return pInstance;
	}
}

#endif