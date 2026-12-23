cmake_minimum_required (VERSION 3.20)

project (tests CXX)

option(IS_TESTING_ENABLED "The option turns on/off tests" ON)

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin/$<CONFIGURATION>")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin/$<CONFIGURATION>")

if (NOT DEFINED ${TDENGINE2_LIBRARY_NAME})
	set(TDENGINE2_LIBRARY_NAME "TDEngine2")
endif ()

if (NOT DEFINED ${TDENGINE2_TESTS_NAME})
	set(TDENGINE2_TESTS_NAME "tests")
endif ()

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

if (IS_TESTING_ENABLED)
	enable_testing()
endif ()

# attach TDEngine2
include_directories("${CMAKE_CURRENT_SOURCE_DIR}/../TDEngine2/include")
link_directories("${CMAKE_CURRENT_SOURCE_DIR}/../bin")


add_subdirectory(TDE2TestsRunner)
add_subdirectory(benchmark)


# include Catch2
#set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${CMAKE_CURRENT_SOURCE_DIR}/lib/Catch2/contrib/")
add_subdirectory(lib/Catch2)

set(HEADERS 
	"${CMAKE_CURRENT_SOURCE_DIR}/stubs/CStubEventManager.h")

set(SOURCES
	"${CMAKE_CURRENT_SOURCE_DIR}/core/AllocatorsTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/core/CBaseJobManagerTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/core/SerializationTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/core/CEventManagerTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/graphics/CGraphicsLayersInfoTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/graphics/CFrustumTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/graphics/CAnimationCurveTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/graphics/CFrameGraphTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/ecs/CBaseComponentsTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/ecs/CEntityManagerTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/ecs/CComponentManagerTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/ecs/CWorldTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/utils/UtilsTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/platform/CTimerTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/platform/FileSystemTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/platform/IOStreamsTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/math/TRectTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/math/TQuaternionTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/math/TRayTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/math/TMatrix3Tests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/math/TMatrix4Tests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/math/TPlaneTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/math/TAABBTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/editor/CEditorSettingsTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/scene/CPrefabChangesListTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/utils/CStringUtils.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/utils/CU8StringTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/utils/CResourceContainerTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/utils/CContainersTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/utils/CGradientColorTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/utils/CProgramOptionsTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/utils/MacrosTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/main.cpp")

source_group("includes" FILES ${HEADERS})
source_group("sources" FILES ${SOURCES})

if (MSVC) 	#cl.exe compiler's options

	# _DISABLE_CONSTEXPR_MUTEX_CONSTRUCTOR is set up due to https://github.com/actions/runner-images/issues/10004 issue with Windows builds
	add_definitions(-D_DISABLE_CONSTEXPR_MUTEX_CONSTRUCTOR)

	#Debug compiler's options
	set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /std:c++17 /MDd /W3 /GS /Zc:inline /Od /Zi  /Zc:wchar_t /wd4250")
	set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /RTC1 /Gd /Oy- /EHsc /nologo /diagnostics:classic /errorReport:prompt /sdl /permissive- /analyze-")
	set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /D _DEBUG")

	#Release compiler's options
	set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /std:c++17 /permissive- /GS /GL /analyze- /W3 /Gy /Zc:wchar_t /Zi /O2 /sdl /Zc:inline /wd4250")
	set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /fp:precise /D _WINDLL /D _MBCS /errorReport:prompt /WX- /Zc:forScope /Gd /Oy- /Oi /MD /EHsc /nologo /diagnostics:classic")

endif(MSVC)


if (UNIX)
	message(STATUS "UNIX system has detected...")

	include(CheckCXXCompilerFlag)

	CHECK_CXX_COMPILER_FLAG("-std=c++1z" COMPILER_SUPPORTS_CXX17)

	if(COMPILER_SUPPORTS_CXX17)
		message(STATUS "C++17 is enabled")

		set(CMAKE_CXX_STANDARD 17)
		set(CMAKE_CXX_STANDARD_REQUIRED ON)
	else()
		message(ERROR "The compiler ${CMAKE_CXX_COMPILER} has no C++17 support. Please use a different C++ compiler.")
	endif()
endif (UNIX)

add_executable(${TDENGINE2_TESTS_NAME} ${SOURCES} ${HEADERS})

if (UNIX)
	set_target_properties(${TDENGINE2_TESTS_NAME} PROPERTIES LINK_FLAGS "-Wl,-rpath,./")
endif ()

target_link_libraries(${TDENGINE2_TESTS_NAME} PUBLIC ${TDENGINE2_LIBRARY_NAME} Catch2::Catch2WithMain)

include(CTest)
include(Catch)

catch_discover_tests(${TDENGINE2_TESTS_NAME})