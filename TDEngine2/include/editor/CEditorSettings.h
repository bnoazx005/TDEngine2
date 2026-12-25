/*!
	\file CEditorSettings.h
	\date 12.09.2023
	\author Kasimov Ildar
*/

#pragma once


#include "../core/CBaseObject.h"
#include "../core/Serialization.h"
#include "../graphics/ICamera.h"


#if TDE2_EDITORS_ENABLED


namespace TDEngine2
{
	/*!
		struct TLevelEditorSettings

		\brief The structure contains settings of the level editor
	*/

	CLASS_META(SECTION = editor, flags = SERIALIZE_MARKED_ONLY_FIELDS)
	struct TLevelEditorSettings
	{
		FIELD_META(name = is_grid_snap_enabled)         bool mIsGridSnapEnabled = false;
		FIELD_META(name = is_guidelines_snap_enabled)   bool mIsGuidelinesSnapEnabled = true;

		FIELD_META(name = snap_grid_cell_size)          F32  mSnapGridCellSize = 20.0f;
		FIELD_META(name = guidelines_display_threshold) F32  mGuidelinesDisplayThreshold = 20.0f;
		FIELD_META(name = snap_distance)                F32  mSnapDistance = 5.0f;

		TDE2_DECLARE_SERIALIZABLE_TYPE(TLevelEditorSettings);
	};

	/*!
		struct TProfilerSettings

		\brief The structure contains settings of the built_in profiler
	*/

	CLASS_META(SECTION = editor, flags = SERIALIZE_MARKED_ONLY_FIELDS)
	struct TProfilerSettings
	{
		FIELD_META(name = collect_startup_profiler_data) bool mIsCollectStartupProfileDataEnabled = false;

		TDE2_DECLARE_SERIALIZABLE_TYPE(TProfilerSettings);
	};

	/*!
		struct TEditorCameraSettings

		\brief The structure contains settings of the editor's camera
	*/

	CLASS_META(SECTION = editor, flags = SERIALIZE_MARKED_ONLY_FIELDS)
	struct TEditorCameraSettings
	{
		FIELD_META(name = projection_type) E_CAMERA_PROJECTION_TYPE mType = E_CAMERA_PROJECTION_TYPE::PERSPECTIVE;
		FIELD_META(name = fov) F32                                  mFov = CMathConstants::Pi * 0.5f;
		FIELD_META(name = ortho_size) F32                           mOrthoSize = 3.0f;
		FIELD_META(name = znear) F32                                mZNear = 0.01f;
		FIELD_META(name = zfar)  F32                                mZFar = 1000.0f;

		TDE2_DECLARE_SERIALIZABLE_TYPE(TEditorCameraSettings);
	};


	/*!
		class CEditorSettings

		\brief The class is a singleton which contains settings that're related to different editors
	*/

	class CEditorSettings : public CBaseObject, public ISerializable
	{
		public:
			TDE2_API E_RESULT_CODE Init(IArchiveReader* pFileReader);

			/*!
				\brief The method deserializes object's state from given reader

				\param[in, out] pReader An input stream of data that contains information about the object

				\return RC_OK if everything went ok, or some other code, which describes an error
			*/

			TDE2_API E_RESULT_CODE Load(IArchiveReader* pReader) override;

			/*!
				\brief The method serializes object's state into given stream

				\param[in, out] pWriter An output stream of data that writes information about the object

				\return RC_OK if everything went ok, or some other code, which describes an error
			*/

			TDE2_API E_RESULT_CODE Save(IArchiveWriter* pWriter) override;

			/*!
				\brief The function is replacement of factory method for instances of this type.
				The only instance will be created per program's lifetime.

				\return A pointer to an instance of CEditorSettings type
			*/

			TDE2_API static TPtr<CEditorSettings> Get();
		private:
			DECLARE_INTERFACE_IMPL_PROTECTED_MEMBERS(CEditorSettings)

		public:
			TLevelEditorSettings   mLevelEditorSettings{};
			TProfilerSettings      mProfilerSettings{};
			TEditorCameraSettings  mCameraSettings{};
	};
}


#endif
