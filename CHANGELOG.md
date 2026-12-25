# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

## [0.6.37] 2026-12-24

### Added

- Now runtime manifest of resources supports storage of width, height and format for textures

- A new virtual path for editor resources "DefaultEditorResources/" was provided.

- The API of **IScene** was extended with new CreateEditorCamera overloading.

- The API of **ICamera** was extended with a new public method GetProjectionType() const.

- An initial orthographic camera projection support for an editor camera was provided. 

- A directory .agents was included into the project root with a new skill to use Renderdoc to analyze graphics.

- **CEditorSettings** now implements **ISerializable** and supports reflection-based serialization/deserialization of editor settings through Load/Save methods.

### Changed

- The editor camera's inspector now exposes only the height for orthographic projection, the width is derived from the viewport's aspect ratio.

### Fixed

- **CComponentsManager::FindEntitiesWithAny** behaviour for entities with partial set of components was fixed.

- **CPhysics3DSystem** work was fixed.

- Incorrect UI elements rendering was fixed.

- Loading of the **ortho-width** editor setting was fixed, previously **ortho-height** was read twice.

- **OrthographicProj** with the `isDepthless` flag now projects vertices onto a constant Z value instead of scaling the input depth.

- Orthographic cameras now derive their horizontal extent from the height and the viewport's aspect ratio, which fixes image stretching after window resizing.

- Skybox and skydome shaders now build clip-space positions with a fixed projection independent of the camera's projection type and scale, which fixes a black sky with orthographic cameras.

- Skydome clipping artifacts that appeared when the camera was positioned on the mesh symmetry planes were fixed for DX and GL shaders.

## [0.6.36] 2026-11-12

### Added

- A new value **READBACK** for **E_BUFFER_USAGE_TYPE** was added to distinguish a new buffer type that is used for CPU readback operations.

- The API of **IGraphicsContext** was extended with new methods SetBackBufferCaptureEnabled(bool)/IsBackBufferCaptureEnabled().

- CBaseTexture3DLoader::LoadResource was implemented.

### Changed

- CVulkanGraphicsContext's work with descriptor sets was refactored to allow to disable VK_KHR_push_descriptor extension.

### Fixed

- Renderdoc's debugging under Vulkan graphics context was fixed.

- The implementation of **CD3D12TextureImpl::ReadBytes** was fixed.

- The implementation of **CD3D11GraphicsContext::UpdateTexture3D** was fixed to provide correct update of 3d textures.

- **CD3D12GraphicsContext::UpdateTexture3D** and **CVulkanGraphicsContext::UpdateTexture3D** got their implementations.

## [0.6.35] 2026-10-26

### Added

- The API of **IWindowSystem** was extended with a new getter IsRunning().

- The APIs of **IWorld**, **ISystemManager** were extended with new public methods FillFramePacket. A new interface **IRenderSystem** was added to
mark up systems that require send their data into the renderer's thread.

- A new templated STL compatible allocator was defined which is **CSTLAllocatorWrapper<T>**.

- A new special performance counter for render data synchronization timing was added.

- A new proxy type was introduced **TMaterialRenderProxy** to represent material's data on render thread side.

- The API of **CBaseMaterial** was extended with new public methods SetVariableForProxy<T> and SetVariableForProxy.

- A new per-pass constant buffer was introduced into shaders. All user constant buffer indices should begin from 4th index. 

- A new game user setting for debug mode was added "show_engine_statistics".

- A new property graphics_settings.is_gpu_validation_enabled was added into **CProjectSettings**.

- A new 3rd party library **concurrentqueue** was integrated.

- New debug trigger was added "graphics.dump_vma_stats" to dump Vulkan mem allocator's statistics 

- Add ASAN_ENABLED option to provide support of ASAN builds.

### Changed

- The implementation of **CComponentManager::FindEntitiesWithAll** and **CComponentManager::FindEntitiesWithAny** was optimized using bitmasks. 

- The API of **CFramePacketsStorage** class was extended to provide consumer - producer logic for game and render threads.

- All math types are marked as constexpr and now trivially copyable.

- The part of API of **CFramePacketsStorage** was removed.

- The API of **IDebugUtility** was changeed PreRender/PostRender group of methods was replaced with FillFramePacket.

- tracy profiler was migrated up to 0.14.1

### Fixed

- Incorrect CPU/GPU synchronization under D3D12 graphics context was fixed.

- Incorrect work with missing sampler descriptors was fixed for Vulkan graphics context.

- VUID-VkPipelineRasterizationStateCreateInfo-polygonMode-01507 issue when the dev menu is open under Vulkan graphics context was fixed.

- Proper approach of destruction Vulkan related objects was implemented.

- Enormous memory consumption that caused with Tracy was fixed.

## [0.6.34] 2026-08-01

### Added

- Comparison operators were added for **TAABB** and **TColor<T>**.
	
- A new implementation of **IPropertyWrapper** was added which is **CRawPropertyWrapper<T>**.

### Changed

- **ITransform** interface was removed. Now all data of **CTransform** should be changed via GetData() method.

- Now **CTransform** children entities array is serialized with "item": {}, ..., "item" : {} instead of "child_id" : {}, ..., "child_id" : {}

- Most part of components were migrated to new parent type which is **CBaseComponentT<TComponentType, TComponentDataType>** that simplifies declarations and provides
automated serialization/deserialization of components.

- **TVector2(F32)** constructor was marked as explicit.

- Incorrect work of **CBaseComponentT<T>::GetPropertyFactoriesTable()** was fixed.

- Now only one type of a component for a camera is used which is **CCamera** that can be configured for both types of projection. **COrthoCamera** and **CPerspectiveCamera** components were removed.

- 2D/3D physics systems and its components were refactored. Now separate components **CPhysicsBody2D, CPhysicsBody3D** are used to specify collision type and mass of an object. Part of interfaces were removed from the code.

### Fixed

- Incorrect serialization/deserialization of **TTransformComponentData** was fixed.

- A null pointer of **IDebugUtility** that's passed into CWorld::DebugOutput() call was fixed.

## [0.6.33] 2026-05-22

### Added

- The API of **IGraphicsObjectsManager** was extended with new methods to work with shaders objects.

- **CD3D12GraphicsContext::GenerateMipMaps** method was implemented using a compute shader.

- The API of **ISystem** was extended with new methods AddDependency and GetContinuations to define order of systems execution.

- The API of **IWorld** was extended with a new method RegisterPendingSystems(). The API of **ISystemManager** was extended with new methods RegisterPendinSystems(IWorld*).

- A new container type **CFixedEventQueue<T, USIZE>** was defined.

- The core API of **IEventManager** was changed, not it supports buffering events into queues.

- A new approach to change ECS world's state was partially integrated which is **IECSCommandBuffer**.

### Changed

- The signatures of factory methods of **IGraphicsContext** and **IGraphicsObjectsManager** were changed. Now it requires an instance of **IFileSystem**.

- The API of **IGraphicsObjectsManager** was refactored to provide internal shaders loading instead of using **IResourceManager**'s interface.

- The signature of **IGraphicsContext::SetTexture** was extended to allow specify particular subresource index of a texture.

- Now D3D12 textures create subresources views in case a main resource contains more than 1 mip level.

- Now selection map pass uses a depth buffer target to use early z-test rejection.

- TDEngine2::SafeFree<T> was removed due to it has no usages in the project.

- The signature of TDE2_MULTI_THREAD_ACCESS_CHECK macro was simplified. Now it requires the only argument which is a name of debug MT lock object.

- The internal implementation of CSystemManager::Update was changed to support ordered execution of systems with interdependencies.

- The API of **ISystemManager** was simplified. XXXImmediately() group of methods were removed from the interface and its implementations.

- The API of **CCameraSystem** was changed. CCameraSystem::SetDebugUtility was removed and replaced with basic CBaseSystem::DebugOutput() invocation.

- Now all systems that process entities can have dependencies on each other and be parallelized based on this call graph.

- The signatures of IEventHandler::OnEvent and IEventManager::Notify methods were changed.

- tde2_introspector utility was updated.

- The signatures of Serialize helper function and its overloads were changed. New version Serialize<T>(IArchiveWriter*, const std::string&, const T&) was introduced.

### Fixed

- (Issue #98) Now all DLL dependencies of D3D12GraphicsContext are automatically copied into engine's binaries directory.

- The issue that all render targets were created with CPU access flags under D3D11 grapics context was fixed.

- Remaining instances of a few Vulkan internal types at engine's termination stage was fixed.

- Incorrect destruction of elements of CFixedVector<T> was fixed.

## [0.6.32] 2025-11-15

### Added

- The API of **IMemoryProfiler** was extended with new methods RegisterCustomAllocation/UnregisterCustomAllocation.

- All allocations of DearImGUI are now tracked via **CMemoryProfiler**.

- A new type **CTrackingAllocator<T>** was introduced to track memory when STL containers are used.

- A new type **CFixedVector<T, USIZE>** was added to replace std::vector<T> when maximal size is known at build-time but push_back functionality is required.

- A new subproject **benchmark** was declared in tests/ directory for benchmarking engine's functionality.

- Add WinPixEventRuntime library as a dependency for D3D12GraphicsContext plugin.

- A new graphics context implementation was integrated which provides Direct3D 12 GAPI support.

### Changed

- std::vector<T> usages are replaced with TDEngine2::Vector<T> which is a wrapper for internal memory tracking. 

- Update dxc libraries

### Fixed

- The issue with low framerate caused with GPU particles simulation was fixed.

## [0.6.31] 2025-02-28

### Added

- A new library xatlas was added to support lightmaps generation for tde2_mesh_converter utility. tde2_mesh_converter now 
supports lightmaps generation.

- The API of **IGraphicsContext** was extended with new methods to describe resource barriers including a special type (DebugBarrier).

- The API of **ITextureImpl** was extended with new methods SetHandle, Transition and GetLayout.

- A new type of pipelines which is a compute pipeline based on type **IComputePipeline**.

- Serialization/deserialization of primitive topology's type within pipeline's code was added.

- Add utility function **WaitForDebugger** to allow interrupt program's execution until a debugger is attached to its process.

- A new field **mIsReadbackSupporteed** was declared in **TTexture2DParameters** type. Now all instances of **CBaseTexture2D** should use that flag to allow readback operations.

- A new graphics context implementation was integrated which provides Vulkan GAPI support.

### Changed

- All Vulkan's graphics types implementations were moved into CVulkanResources.h and CVulkanResources.cpp.

- The signature of IGraphicsObjectManager::CreateGraphicsPipelineState was changed.

- RareUpdatedData and Constants uniform buffers were merged both in shaders and engine code.

- Method **CGlobalShaderProperties::SetInternalShaderBuffer** was removed.

- Now **TShaderResourceDesc::mSlot** uses U16 type instead of U8.

- Now verbose file system's logging can be disabled.

- Default formats of Dear imgui's **ImDrawVert** and **CSpriteRendererSystem::TSpriteVertex** were changed to fix alignments for **TUiVertexFormat**, **TSpriteVertexFormat** in shaders.

- The API of **IGraphicsContext** was refactored two new methods BeginRenderPass/EndRenderPass were added, BindRenderTarget, BindDepthBufferTarget and SetDepthBufferEnabled were removed.
The implementation of **CForwardRenderer** was rewritten due to the changes.

- Now the engine uses C++17 as minimal required standard.

- "UploadLights" render pass was moved before shadow mapping passes because the latter one depends on its output.

- The signature of BeforeReadOp/BeforeWriteOp methods of **CFrameGraphResource** was changed.

- GPU particles simulation/rendering was moved into CForwardRenderer.cpp unit. Now the system only updates emitters and all computations executed during rendering phase.

### Fixed

- The issues with parsing Texture2D<type> resources in HLSL were fixed for CVulkanShaderCompiler and CD3D11ShaderCompiler.

- The incorrect omni-lights matrices calculation was fixed.

- The incorrect reading of shader cache's binaries was fixed.

- Computation of projection matrices for Vulkan graphics environment was fixed from GL's NDC to D3D's one.

- Window's resize logic was changed, now resize events occur single time only after the action is finished.

- Incorrect loading of dynamic libraries in **CWin32DLLManager** was fixed.

- The issue with black edge on right side of a screen when a skydome is visible and volumetric clouds rendering is enabled was fixed.

## [0.6.30] 2024-10-24

### Added

- A new plugin which is supposed to provide a support of D3D12 graphics was introduced into the project.

- A new global variable **TFrameCounter::mGlobalFrameNumber** was added to specify current processed frame's index.

- A new type **CFramePacketsStorage** was added to support multithreading processing of different frames.

- A new proxy system type was added CAsyncSystemsGroup that allows to run a bunch of systems on some worker thread.

- A new subtype for **TRenderCommand** was integrated which is **TUpdateBufferCommand**.

- The APIs of **IWorld**, **ISystemManager** were extended with a new public method SyncSystemsExecution.

- The API of **ISystem** was extended with a new method OnSyncRequested.

- A new special profiler event was declared which is **E_SPECIAL_PROFILE_EVENT::WORLD_SYSTEMS_SYNC**.

- The rendering of CImGUIContext's elements is now based on programmable vertex pulling technique.

- In-game UI is renderer via programmable vertex pulling technique. 

- All rendering systems' work is based on programmable vertex pulling technique now.

- The API of **IMesh** was refactored. A new method GetVertexBufferForStream was added instead of GetPositionOnlyVertexBuffer. Separate HasXX group of methods was replaced with HasVertexStream one.
GetSharedVertexBuffer method was removed from the interface. 

- **CStaticMeshRendererSystem**, **CSkinnedMeshRendererSystem** and **CObjectSelectionSystem** now render objects via programmable vertex pulling.

### Changed

- The syncronization mechanism within **CResourceManager**'s implementation was changed to reentrant one using std::recursive_mutex. 

- The API of **IResourceManager** was refactored now loading policies are considered as deprecated. And loading is splitted into Load which is blocking call and LoadAsync which is non-blocking one.

- The source code of D3D11GraphicsContext plugin was cleaned up and refactored. All redundant TDE2_API attributes were removed from the types that are not actually used outside of the library.

- The structure of D3D11GraphicsPlugin's directory was changed. CD3D11Buffer.h/cpp, CD3D11Texture.h/cpp, CD3D11Shader.h/cpp files were replaced with CD3D11Resources.h/cpp.
- The structure of GLGraphicsContext's directory was changed. COGLBuffer.h/cpp, COGLTexture.h/cpp, COGLShader.h/cpp files were replaced with COGLResources.h/cpp.

- The API of **IGraphicsObjectManager** was refactored and CreateBlendState/CreateRasterizerState/CreateDepthStencilState methods were removed from that.

- **CBaseRenderTarget** and **CDepthBufferTarget** types were removed from the engine.

- Some minor changes were introduced into **CBaseJobManager** to improve its performance.

- The enumeration **E_BUFFER_MAP_TYPE** is strongly typed now.

- marl task scheduling library was updated to newest version which corresponds to https://github.com/google/marl/commit/690889fbb816a409b4fcd4bdf60e32a4deebeb08

- Now ImGUIContext uses 32 bits indices.

- The support of **IVertexDeclaration** was removed from all implementations of **TDrawBaseRenderCommand**. Now a programmable vertex pulling technique is used to provide vertex format.

### Fixed

- CBaseMaterial::Save's behaviour was fixed.

- Fix naming typos in ISystem's interface (AddDefferedCommand replaced with AddDeferredCommand and ExecuteDefferedCommand with ExecuteDeferredCommand).

## [0.6.29] 2024-09-03

### Added

- The API of **CFrameGraph** was extended with a new method GetResourceDesc.

- The API of **IGraphicsPipeline** was extended with a new method GetConfig.

- A new function **ContainsSphere** that allows to test AABB - sphere intersection was added. 

- Two new project settings to store paths to GPU particles simulation shaders.

- The API of **IGraphicsContext** was extended with new methods CopyCount, DisptachIndirectCompute, DrawIndirectInstanced and DrawIndirectIndexedInstanced.

- Now AppendStructuredBuffer/ConsumeStructuredBuffer types are supported in the HLSL parser.

- A new global uniform variable **CameraProjectionParams** was introduced.

- Now shader compiler supports Buffer/RWBuffer HLSL types for use in shaders.

- A new type of structured buffer which is INDIRECT_DRAW_BUFFER was added.

- A new global uniform IsGPUParticlesEnabled was added into constants CB/UBO which equals to 1 when GPU particles simulation is enabled in the project.

- GPU particle systems now support forces and all particles are sorted on GPU using bitonic algorithm.

- Add implementation of GPU particles compute shaders under GL graphics context.

### Changed

- The internal implementation of **CProgramOptions** was replaced with own solution instead of argparse library.

- **CBaseMaterial**'s implementation was refactored to integrate support of graphics pipeline objects. Now every change of some material's state causes invalidation
and derives a new graphics pipeline object. 

- Now Volumetric clouds pass is moved before main geometry passes.

- The loading of cubemaps was speeded up due to fix of loading tasks scheduling.

### Fixed

- Incorrect test between AABBs and camera's frustum was fixed.

- Entities boundaries incomplete initialization issue was fixed.

- Locked position of ImGUI windows was fixed.

- Cone and Sphere particle emitter's types were fixed.

- LOCAL simulation mode's behaviour for particle systems was fixed.

- Incorrect initialization of append/consume buffers under D3D11 graphics context was fixed.

## [0.6.28] 2024-06-07

### Added

- Now **CD3D11GraphicsObjectManager** and **COGLGraphicsObjectManager** support transient resources via pools.

- New overloadings of BindDepthBufferTarget and BindRenderTarget were added for **IGraphicsContext** implementations.

- The API of **IGraphicsObjectManager** was extended with new public methods GetDefaultTextureSampler, GetDefaultPositionOnlyVertexDeclaration.

- The API of **IShader** was extended with a new method GetResourceBindingSlot.

- A new setting 'max_omni_light_shadow_maps_count' was added into quality settings group of CProjectSettings type.

- A concept of a single graphics pipeline state instead of separate states configurations was implemented via IGraphicsObjectManager::CreateGraphicsPipelineState. 

- The API of **IGraphicsContext** was extended with a new method GenerateMipMaps.

- Now the renderer is working via frame graph.

- A new cfg-var was added 'dump_frame_graph' which triggers graphviz dump generation for current state of the frame graph.

### Changed

- The predefined slots for internal lighting shader data were changed.

- Now COGLVertexDeclaration::Bind can accept TBufferHandle::Invalid handle as a vertex buffer. That will produce an empty VAO object.

- Now GL graphics context also uses bufferless rendering to draw full-screen triangle for screen-space shaders.

### Fixed

- Depth buffers' creation via **CD3D11TextureImpl** was fixed.

- The behaviour of **CD3D11GraphicsContext::CopyResource(TTextureHandleId, TTextureHandleId)** was fixed. The copy operation was executed in incorrect order (from dest to source).

- Fix memory leaks caused with **CD3D11GraphicsObjectManager**.

## [0.6.27] 2024-05-09

### Added

- Extend API of **ISpotLight** with new public methods SetRange/GetRange.

- Depth pre-pass was implemented for the forward renderer.

- A new global uniform ScreenResolution was added into RareUpdates uniform buffer.

- Now the forward renderer uses tile based lighting optimization.

- The API of **IGraphicsContext** was extended with CopyResource overloading.

### Changed

- Now render hardware interface is set up through 'graphics_plugin' field instead of 'renderer_plugin'. 'renderer_plugin' now is reserved for using with renderers plugins.

- The shaders that are related with volumetric clouds were moved into Volumetrics/ subdirectory.

- The signature of TDrawCommand::Submit was changed. All the arguments were grouped into the single structure.

- Now GLGraphicsContext requires 'GL_ARB_shading_language_420pack' extension support for shaders. It could be disabled manually in TDEngine2Utils.inc shader include file but
in that case lights culling should be disabled too.

### Fixed

- Incorrect initialization of structured buffers under D3D11 graphics context was fixed.

- Incorrect hashing of blend states was fixed.

- Now COGLMappings::GetPixelDataFormat method returns correct tags for FT_UBYTE2, FT_USHORT2 types.

- The issue with binding a writable texture to different than 0th slot was fixed.

- Hard edges on small ranged point lights were fixed.

## [0.6.26] 2024-04-07

### Added

- An experimental implementation of a frame graph was added. But it's not integrated yet.

- **tracy** profiling library was integrated into the runtime.

- A new type of a light source was integrated which is a spotlight.

- The API of **IGraphicsContext** was extended with a new public method SetStructuredBuffer.

- The API of **IGlobalShaderProperties** was extended to support system typed shader buffers updates.

### Changed

- **IFramePostProcessor** and its derived type were hidden within CForwardRenderer.cpp translation unit.

- Provide support of compute shaders caching via **tde2_shaders_compiler** utility.

- Lights information storage moved from PerFrame constant buffer into separate shader typed buffer **Lights**.

### Fixed

- GL_INVALID_OPERATION caused with incorrect glObjectLabel's calls was fixed.

- Fix initialization of 3D texture under GLGraphicsContext.

- The display output was unified for both graphics contexts.

- Shader resources system was refactored to fix ambiguities between used slots and declared binding points within shaders.

## [0.6.25] 2024-03-03

### Added

- Draft version of eye adaptation effect was implemented.

- New global uniform variables InvViewProjMat, InvViewMat, InvProjMat were added for usage in shaders.

- A new plugin that adds video player was added.

- A new component **UIVideoContainerComponent** and a system **CVideoProcessingSystem** were added. 

- A new component **CSplashScreenItemComponent** was introduced to configure logos parade on application start up.

- Utility script **tde2CsvToLocalizationConverter.py** was added for preparing localization packages from CSV spreadsheets.

- The first iteration of volumetric clouds rendering was added.

### Changed

- Now immediate UI (debug) is drawn after all other passes and without any gamma corection.

- All UI elements are rendered into separate LDR render target by default now.

- **TGraphicsContextDebugRegion** and **TDE_RENDER_SECTION** macro were moved into Utils.h.

### Fixed

- The opening animation of developer's console was fixed.

- (Issue #97) Too long line with compiler flags due to recursion was fixed.

- Typo in name of TDE2_MAJOR_VERSION was fixed.

## [0.6.24] 2024-01-31

### Added

- Now **CGameUserSettings** supports so called console variables. A console variable is an option (integer, float or string) that could be defined through two main approaches:
using in-game console or defined in settings.cfg file.

- A new method GetDisplaySize was added into API of **IImGUIContext** interface. Also ImGUI windows now can define font scale.

- A new command for in-game console was added which is 'set' that allows to declare console variables and change their values.

- The API of **IConfigFileReader** was extended with a new method ForEachParameter.

- Extend API of **ITexture** with pair of methods SetWriteable/IsWriteable.

- Extend API of **ITexture2D** with pair of methods Resize.

- The API of **IRenderTarget** was extended with a new method GenerateMipMaps().

### Fixed

- Parsing of RWTextureXD reflection data from compute shaders was fixed.

- Incorrect initialization of mpTextures array in **CBaseShader** was fixed.

## [0.6.23] 2023-12-30

### Added

- The API of **IGraphicsObjectManager** was extended with new methods CreateBuffer/DestroyBuffer/GetBufferPtr and CreateTexture/DestroyTexture/GetTexturePtr.

- The API of **IBuffer** was extended with new method Resize. Also GetUsedSize method was removed and the signature of Map method was changed.

- The API of **IPluginManager** was extended with a new method GetDLLManager.

- A new type of texture which is volumetric one was supported for resource manager.

- The API of **IGraphicsContext** was extended with a new method UpdateTexture3D.

- Support of .exr textures was added via **tinyexr** library.

- New functions Fractional, Floor were implemented for **TVector3** type which is fract from GLSL/HLSL languages.

- Two noise generators were implemented which are Perlin 2D/3D noise and Worley noise.

### Changed

- IGraphicsContext::BindTextureSampler was renamed into IGraphicsContext::SetSampler.

- **CD3D11Texture2D, CD3D11CubemapTexture**, **COGLTexture2D, COGLCubemapTexture** were removed from corresponding plugins.

- shaderc was replaced with DXC compiler for VulkanGraphicsContext.

### Fixed

- Incorrect behaviour of **CProgramOptions::GetValueOrDefault** for retrieving value of missing argument was fixed.

## [0.6.22] 2023-11-12

### Added

- Now editor settings have an option that allows to enable profiling engine's start up and save it into Optick specific report.

- A new type **CShaderCache** was added to provide support of caching shaders.

- Add support of precompiled shaders for both D3D11/GL3.x (with SPIR-V extensions).

- A new utility **tde2_shaders_compilation** for shaders compilation was created.

- glslang library was added as a dependency for GLGraphicsContext.

- Extend API of **IBinaryFileReader** with a new method ReadString. And its writer interface **IBinaryFileWriter** got new method WriteString.

- Add a new GAPI support which is Vulkan through VulkanGraphicsContext.

- Add support of marking up renderer's region to improve debug experience via graphics debuggers.

- The API of **IGraphicsContext** was extended with a new public method BeginFrame() which is invoked before any graphics are passed into commands buffers.
New methods for binding buffers were added: SetVertexBuffer, SetIndexBuffer and SetConstantBuffer.

### Changed

- The signature of method IShaderCompiler::Compile was changed from (const std::string&) to (const std::string&, const std::string&) to provide
passing shader's identifier along with its source code.

- The big refactoring was done for **IBuffer** interface and its children. Now all graphics buffers are unified and should be used through the main interface.
Alk its derivation were removed from the engine.

- The interfaces **IVertexBuffer**, **IIndexBuffer**, **IConstantBuffer**, **IStructuredBuffer** and their implementations were deleted.

- The API of **IDebugUtility** was reduced now DrawTransformGizmos is deprecated.

### Fixed

- An incorrect work of **CProgramOptions::AddArgument** when two arguments were defined with same single-character command was fixed.

- An incorrect deserialization of material's uniforms was fixed.

## [0.6.21] 2023-10-13

### Added

- The API of **IWindowSystem** was extended with new public methods SetScreenResolution, SetIsFullscreenEnabled.

- Support of fullscreen mode's configuration from settings.cfg file was added.

- A new public method GetSystem was added into **ISystemManager** and **IWorld**.

- A new way of automated components registration was introduced.

- A casting operator to **TVector2** for **TVector3** type was added.

- Extend API of **ILocalizationManager** with new public method GetAvailableLanguages().

- Extend API of **IArchiveWriter** with two methods that allow to store temporary user data during existance of a writer.

- Now graphics context plugin can be specified through command line argument 'graphics'.

### Changed

- ImGUIContext: Now debug UI is always drawn on top of all in-game UI elements.

- Now current language setting is stored inside user settings .cfg file instead of project settings one.

### Fixed

- (Issue #93) The screen is stretched when fullscreen mode is enabled via Alt+Enter hotkey issue was fixed.

- (Issue #94) Ingame UI updates when screen size is changed was fixed.

- (Issue #95) Color data of **C9SliceImage** component wasn't copied during cloning.

- Now prefabs paths are corrected to include .prefab extension if that one wasn't specified in the dialog.

- The issue that context menus are opened only on folded hierarchies roots was fixed.

- (Issue #96) Processing of input within canvases was fixed.

- Correct remapping stage of **CEntityRef** was implemented.

## [0.6.20] 2023-09-27

### Added

- Utility scripts for git hooks configuration were added.

- Two new properties scale and a rotation angle were added for **CLayoutElement**. Now **CTransform** component isn't used for UI elements (but still attached to them).  

- Extend API of **ITestCase** with a new method ExecuteEachFrameForPeriod.

- The editor settings through **CEditorSettings** were introduced for the engine.

- Now the level editor supports "snap to grid" functionality.

- Now **CTransform** can define pivot's position.

- A new helper function SetActiveCamera was added to change cameras in runtime.

- Debug display of cameras frustums was implemented.

- Fix gizmos manipulations for game cameras.

- A new type of a file writer and its implementation were added which are **IConfigFileWriter** and **CConfigFileWriter** respectively.

- The API of **IWindowSystem** was extended with a new public method GetAvailableScreenResolutions.

### Changed

### Fixed

- Memory leaks and crashes at app's exit were fixed.

- Broken UI elements drag tool was fixed.

- The incorrect draw order of sibling UI elemnents was fixed.

- The crash caused with CPhysics3DSystem when some 3d physics object was deleted was fixed.

## [0.6.19] 2023-08-31

### Added

- **stb_image_resize** library was integrated into the engine for **CTestContext** purposes.

- Now **CTestContext** supports images comparison based on their perceptual hashes.

- **CGridGroupLayout**'s elements alignment now works correctly.

- Now ImGUI windows can specify their default positions.

- Now input receivers can bypass their input events to child elements.

### Changed

- Add new version of macro **TDE2_ASSERT** which is **TDE2_ASSERT_MSG** that allows message as an input argument.

- Now launch.vs.json configuration is included into the repository.

- Now UI masks also can handle UI events if they contains some renderable component.

### Fixed

- UI masks usage was fixed.

- Serialization/deserialization of stencil ref/write mask was fixed for **CBaseMaterial**.

- Now all editor UI input is filtered to prevent in-game UI reactions when a user clicks over IMGUI elements.

- The behaviour of **CGridGroupLayout** component was fixed. Now it doesn't assert when container's size is less than specified cell size.

- Crashes caused with TDE2_ASSERT for empty message/file arguments were fixed. 

- Deadlock caused with CLocalizationManager that tries to load package that doesn't exist was fixed.

- Drop down's implementation was fixed.

- The implementation of CScrollableUIArea component was refactored and now supports both vertical/horizontal scrolls.

- The incorrect behaviour of **CConfigFileReader** was fixed for the case when a user tries to read existing value after all configs group was already loaded.

## [0.6.18] 2023-07-17

### Added

- A new directive **#color_property** for shaders files was added to mark uniforms as storing color data.

- A new functionality for TDE2MaterialEd utility was added. Now blending parameters and depth/stencil can be configured via the editor.

### Changed

- The logic of loading project's config file was refactored.

- A new version of **tcpp** library was integrated.

### Fixed

## [0.6.17] 2023-06-30

### Added

- Add color marks for prefab links in the scene's hierarchy widget

- Add support of breaking prefab links in scene's hierarchy widget

- The basic functionality for saving changes in scenes was introduced.

### Changed

- **CPrefabLinkInfoComponent** type was moved from editor's section. Now it's a runtime component which is used to store prefab's changes

- A new version of **tde2_introspector** utility was integrated to provide constexprs for the metadata.

- Definition of **IPropertyWrapper** was moved into Serialization.h header.

### Fixed

- (#90 issue) The problem with saving empty string literals within **IArchiveWriter** was fixed.

- The implementation of TraverseEntityHierarchy was fixed to include root entity into search.

- The incorrect order of UI element's rendering was fixed.

- Invalid behaviour of ResolveBinding when some prefab is loaded second time was fixed.

## [0.6.16] 2023-05-25

### Added

- The API of **IFont** was extended with a new method **GetTextLength**.

- The API of **CU8String** was extended with new methods **InsertAt, EraseAt, Substr**.

- The first iteration of an input field for UI was introduced via **CInputField** component.

- A new component **UIMask** was introduced that provides masking of UI elements based on parent's graphics.

- Add support of color masking for frame buffers for both GAPI D3D11 and GL 3.x

- Experimental basic support of HDR textures was introduced.

- Scroller component **CScrollableUIArea** with basic functionality was added.

- A new component **CDropDown** which is a UI combo box element was added.

- Now **IScene::Spawn** method has overloaded version that allows to clone entities hierarchies in runtime.

- The APIs of **IScene** and **ISceneManager** were extended with new methods ContainsEntity and GetSceneByEntityId respectively.

- Common polymorphic value's implementation which is **CValueWrapper** was added.

### Changed

- Now events of **TOnCharInputEvent** type can be processed in a production builds too.

- The API of **IFramePostProcessor** was refactored due to fix bloom pass artifacts on UI elements.

- The signature of **IGraphicsContext::BindDepthStencilState** was changed to modify the stencil buffer's values.

### Fixed

- Text alignment for **CLabelComponent** was fixed.

- The incorrect order of processing of a few layout elements of same canvas was fixed.

## [0.6.15] 2023-04-07

### Added

- Support of nested prefabs was introduced.

- A reference type for entities which is **CEntityRef** was introduced. That allows to save paths to some specific entities within components.

- Now entities could be found using **IScene::FindEntityByPath**.

- Support of priorities for canvases was added.

- The API of IImGUIContext was extended with a new public method **GetUIElementPosition**.

- An overloaded version of **TVector3**'s constructor was added. Now it can be constructed from **TVector2** type.

- A new UI component **CToggle** was added that implements in-game UI checkboxes.

- Now **9ImageSlice** component can specify its color.

- A new UI component **UISlider** was added that provides implementation of UI in-game element with sliding marker.

- Now **CLabel** components support colorizing of text using respective field in the inspector.

- The API of **IFont** was extended with new methods for retrieving/assigning font's size.

- Add the first iteration of point lights shadow maps.

- Now depth buffers can be used in a 2d textures array mode.

- Now shadow maps for the directional light use CSM algorithm for achieving precise results

### Changed

- Breaking changes: Now entities identifiers are generated randomly instead of the monotonically increased fashion. Entities ids within scenes and prefabs aren't changed
between runtime sessions. 

- Now **CTextureAtlas** objects by default use linear filtering for their underlying textures.

- Now **CProjectSettings** doesn't store graphics settings directly. But it defines quality presets that can be used within an application. All graphics tweaks're now stored in **CGameUserSettings**.

### Fixed

- The stability of CGridLayoutGroup component was increased.

- Behaviour of **CGameModesManager::PopMode** was changed to prevent redundant call of OnEnter for an underlying state.

- **TDE2_ASSERT**'s usage out of TDEngine2's namespace was fixed.

- Reversed order of prefabs links on scene's serialization was fixed.

- Memory corruption caused by **CEventManager::Unsubscribe** was fixed.

- The previously bound texture resources issue in materials with no specified texture slots was fixed. 

- The incorrect UI elements' rendering order was fixed.

## [0.6.14] 2023-02-14

### Added

- Serialization/Deserialization functions were defined for **TRange<T>** type.

- Now the engine support switching between text/binary types of assets. To enable usage of binary versions of assets the project settings' file should be also binary one.

- For editor's stuffs a new library **clip** was added into deps directory.

- The implementation of copy/paste editor utilities for scene's hierarchy was added.

- Add support of blocking calls for **IJobManager** interface.

- Now **TDE2_ASSERT** macro is supported within auto-tests runner's implementation.

- Add support of entity's references fields within editor's code.

### Changed

- The API of **IComponentManager** was changed. RemoveComponentImmediately and RemoveComponentsImmediately were removed from the class.

- Now all instances of **CBaseFile** can be created without specifing a mounting storage. It's useful when you want to create memory mapped files for some reasons.

- Now macro **TDE2_EDITORS_ENABLED** doesn't depend on **TDE2_DEBUG_MODE** one. And all the code that's related with editors can be disabled via corresponding CMake's option.

- The option **IS_TOOLS_BUILDING_ENABLED** was removed.

- **tina** library was excluded **marl** fiber-based scheduler's library is added instead.

- The structure of **CInputReceiverComponent** was changed.

### Fixed

- The logic of **IWorld::CreateLocalComponentsSlice** was fixed to support hierarchies of entities.

- Known dealocks caused with the job manager within its unit tests were fixed.

- The issue of dangling child entities when a user removes parent entity was fixed.

- The incorrect layout presets were fixed for CLayoutElement's inspector.  

## [0.6.13] 2022-12-31

### Added

- New interfaces were defined which are **IBoxCollisionObject3D**, **ISphereCollisionObject3D**, **IConvexHullCollisionObject3D**, **ICapsuleCollisionObject3D**.

- New overloadings of HasComponent method were implemented for **CEntity**, **CEntityManager** and **CComponentManager**.

- A new dependency library which is **Tina** was added.

- Two template classes **CBaseResourceLoader<T>** and **CBaseResourceFactory<T>** were introduced to simplify declaration of a new simple resources types.

- Now game entities have activation/deactivation ability to exclude them from a processing step.

### Changed

- **Wrench** library's version was updated

- The Catch2 was updated to 3rd version.

- The current implementation of the job manager was refactored to support better synchronization mechanisms and tasks' batches.

- The internal implementation of **CSceneManager** was refactored to fix loading issues.

- The APIs of **CEntityManager** and **IWorld** were changed. DestroyAllImediately, DestroyImmediately methods were removed.

- The signature of **IWorld::Destroy** was changed.

### Fixed

- The serialization/deserialization logic for prefabs links was refactored and fixed.

- TDE2_REGISTER_EVENT macro was updated for other namespaces usage.

- The crases caused with CFont's creation with empty font's settings were fixed.

- The incorrect loading/saving of scene's prefabs was fixed. 

- (Fixed issue #92) Duplicates of states that cause asserts were fixed.

## [0.6.12] 2022-11-02

### Added

- Now prefabs can be linked to any entity within scene's hierarchy.

- The functionality for saving hierarchies into prefabs was implemented.

- A new concept of runtime-only components that are not serialized was introduced.

- Now editor windows can be drawn in overlayed mode.

- A new editor window which is a statistics overlay window was added. 

- A new function ContainsAABB for **TAABB** type was defined.

- A new helper function Reflect was added for **TVector2**, **TVector3** math types.

- The API of **ISystem** was extended with two new public methods **AddDefferedCommand**, **ExecuteDefferedCommands** and **DebugOutput**. Now everything that should be executed after all updates
should be wrapped up with a deffered action's call.

- Prefabs linkage now supports overriding of a original position.

- Add 3d physics's settings into the project settings class.

- A new type of 3d physics collider **CCapsuleCollisionObject3D** was added.

### Changed

- 3D physics implementation via Bullet physics engine was moved into a separate plugin.

- The API of **IECSPlugin** was changed OnRegister methods was splitted into OnRegisterComponents and OnRegisterSystems.

- The inspectors for 3d physics components were updated.

### Fixed

- The implementation of transform's manipulators works more robust way.

- The incomplete material's initialization was fixed.

- The incorrect layout for multiple prefab items in "Load prefab window" was fixed.

- The serialization of prefabs collection resources was fixed.

- The implementation of auto-tests' registration system was fixed.

- The prefabs registry's implementation was fixed to support spawning entities with non-built in component types. 

- Intersection of kinematic/static 3d physics objects was fixed.

- Remove duplicated 3d collision events for static/kinematic objects.

- The serialization/deserialization of **CTransform** component was fixed. Now local coordinates are stored instead of global ones.

## [0.6.11] 2022-09-24

### Added

- The implementation of simple auto-testing system was introduced.

- A new project TDE2TestsRunner which is an environment for engine's autotests was added.

- A new type of file's writer was added which is **CTextFileWriter** type.

- A new proxy type for the input context was introduced.

- A new overloaded version of IImageFileWriter::Write was added that allows to write raw array of bytes into the image file.

- A new public method GetBackBufferData() was added into **IGraphicsContext**.

### Changed

- **TComponentTypeNameTrait** meta-function was removed and replaced with BaseComponent::GetClassId() static method which has same functionality.

- The latter statement infers another change which is the macro **TDE2_DECLARE_FLAG_COMPONENT** can be used within any namespace.

- Now the following macros **TDE2_TYPE_ID, TDE2_REGISTER_TYPE, TDE2_REGISTER_COMPONENT_TYPE, TDE2_SYSTEM** can be used within any namespace.

### Fixed

- Memory leaks caused by **IShaderCompiler** and **IStructuredBuffer** instances were fixed.

- The incorrect work of **CTransformSystem** was fixed.

- The incorrect computations of transforms that are changed via inspector was fixed.

- The incorrect work of **CImGUIContext::DrawGizmos** was fixed.

## [0.6.10] 2022-08-17

### Added

- Now the engine provides an implementation of application's entry point which is stay same for most projects

- A helper script for generation of new projects was added.

- A new type of a subsystem which provides a way to switch between game modes was introduced.

- Now Image component supports changing of its color.

- The configuration of the splash screen was added.

- The inspectors for all camera types were implemented.

### Changed

### Fixed

- (Fixed issue #86) Now a new added StaticMeshComponent or SkinnedMeshComponent don't make an application crash.

- (Fixed issue #88) Deserializing of StaticMeshContainer's state was fixed.

- (Fixed issue #87) Now a user can specify and load any scene as persistent without any problem. If the given one isn't exist a new default is created instead.

- A crash caused by ObjectSelectionSystem was fixed when a user tried to enter a material's name for a new created StaticMeshContainer component.

- (Fixed issue #89) Incorrect processing of multiple canvases in a scene was fixed.

## [0.6.9] 2022-07-30

### Added

- The API of **IFileSystem** was extended with a new public method GetParentPath.

- Now textures could be configured during development process and loaded without any code with defined parameters that come from the runtime manifest.

- A new type of a shader was introduced which is a compute shader.

- The API of **IGraphicsContext** was extended with a new public method DispatchCompute.

- Add support of usage of structured buffers as shaders resources.

### Changed

- A base resources path that was a hardcoded value now is stored in project settings file.

- The signatures of CD3D11Buffer::Init and COGLBuffer::Init was changed. Now it takes a structure of parameters of **TBufferInitParams** type.

### Fixed

- Warnings caused with render targets simultaneously used as SRV/RTV in D3D11 mode was fixed.

## [0.6.8] 2022-07-15

### Added

-  The basic draft implementation of a resources build manifest was added.

- A new utility which is **TDE2ResourcesEd** was added.

- A new interface **IResourcesRuntimeManifest** and an implementation **CResourcesRuntimeManifest** were added into the project.

### Changed

- **tde2_mesh_converter** now supports batched conversion based on resources manifest's information.

- **MountDirectories** function in CBaseEngineCoreBuilder.cpp was splitted into two stages.

### Fixed

- Horizontal layout alignment was fixed for images and selectable items.

## [0.6.7] 2022-06-17

### Added

- **IMaterial** now is cloneable entity.

- Add new functions **Serialize**, **Deserialize** with overloadings for mostly used engine types. 

- The serialization/deserialization of basic shader variables was implemented for **CBaseMaterial** type.

- The draft implementation of **TDEMaterialEd** editor was added.

- **IFileSystem::ResolveVirtualPath**'s got third parameter to retrieve absolute path.

- A new utility for materials editing was added which is called **TDE2MaterialEd**.

### Changed 

- Now project settings stores real paths to audio/renderer plugins instead of predefined set of values.

- A new version of **tde2_introspector** was added also a tagged-mode enabled to minimize library size.

### Fixed

- Now **IWindowSystem::OpenFileDialog/SaveFileDialog** don't change current working directory.

- The implementation of **CEntity::RemoveComponents** was fixed due to prevent deletion of CTransform components

- (Fixed issue #84) Now the shadow map is cleared even if there are no shadow casters in a scene.

- An incorrect offsets computation for material variables was fixed. 

## [0.6.6] 2022-06-02

### Added

- Drag & drop functionality was added for scene hierarchy's window.

- The API of **ISelectionManager** was extended with new public methods AddSelectionEntity, ClearSelection, GetSelectedEntities and IsEntityBeingSelected.

- The functionality of multi-selection of nodes in the hierarchy's window was implemented.

- Gizmos manipulations for multiple selected entities was added.

### Changed

- The computation of scene's boundaries was removed from **CBoundsUpdatingSystem**. 

### Fixed

- **CImGUIContext::GetDragAndDropData**'s implementation was fixed to return correct results.

## [0.6.5] 2022-05-28

### Added

- A new plugin **TDE2LevelStreamingUtils** was added to provide utilities (components/system) for basic level streaming based on bounding volumes.

- A new functionality of loading user defined plugins that are defined in project settings was implemented.

- A new system **CSceneChunksLoadingSystem** was added which implements logic of levels streaming.

- A new component which is **CSceneLoadingTriggerComponent** was added.

- The API of **IWorld** was extended with new methods RegisterComponentFactory and UnregisterComponentFactory.

- The API of **IEditorsManager** was extended with a new public method RegisterComponentInspector.

### Fixed

- **ContainsPoint** function was fixed.

- The implementation of **CSceneManager::LoadSceneAsync** was fixed for the case when there is no actual scene's data at given filepath.

## [0.6.4] 2022-05-25

### Added

- Now a list of all registered components identifiers can be retrieved using **IWorld::GetRegisteredComponentsIdentifiers**.

- Functionality of adding new components was implemented.

- "Save scene chunk" context menu item was added for scene hierarchy's window.

### Changed

- The existing implementation of components inspectors was refactored. Now they could be removed from their entities.

### Fixed

- The selection of entities in the hierarchy window was fixed.

- Open/Save file dialog's filters were added for Windows/UNIX platform.

## [0.6.3] 2022-05-22

### Added

- Add support of prefab's links within scene's assets.

- Add a new component **CPrefabLinkInfoComponent** to store in-editor information about instantiated prefabs. 

- A context menu for hierachy's window was added which for now supports deletion of entities.

- Functionality of creating new entities/loading prefabs was added into the hierarchy's window.

- Linkage of prefab's instances into scenes was added.

### Fixed

- Incorrect destruction of **CPrefabsRegistry**'s instance was fixed. 

## [0.6.2] 2022-05-18

### Added

- A new type of a resource was added which is **CPrefabsManifest**.

- Minimalistic implementation of prefabs' instantiation logic was introduced.

- Two new interfaces **ICloneable** and **INonAllocCloneable** were added to support deep copying of objects.

- The API of IScene was extended with a new public method Spawn.

### Changed

- Remove redundant default and project file paths mountings.

### Fixed

## [0.6.1] 2022-05-12

### Added

- Mounting of user's defined directories via **CProjectSettings** was added into the engine.

### Changed

- "Arial" font was replaced with "OpenSans" one.

- Now release builds will be deployed only in the main branch.

## [0.6.0] 2022-05-10

### Added

- The implementation of **CUnixInputContext::GetNormalizedMousePosition** was added.

- Processing of **TOnCharInputEvent** was added for **CUnixWindowSystem**.

- **CUnixFileSystem::GetUserDirectory** and **CUnixFileSystem::GetApplicationDataPath** have got their implementations.

- **CUnixWindowSystem::GetClientRect**'s got implementation.

- Default resources for SandboxGame project.

- The implementation of **CUnixWindowSystem::SaveFileDialog** and **CUnixWindowSystem::OpenFileDialog**.

- **CUnixInputContext::SetOnCharInputCallback**'s got implementation.

- **CParticleEmitter** component now supports a non-looped playback mode.

- The inspector for **CParticleEmitter** was implemented.

- Implementation of **tde2_mesh_converter** utility was extended to support LODs for meshes.

- A new type of component which is **CLODStrategy** was added. Also corresponding system **CLODMeshSwitchSystem** was defined to control LODs.

- The implementation of basic parallax mapping effect was added into **TDEngine2Lighting.inc** shader include file.

- Support of **sub-mesh-id** property was added into **CStaticMeshContainer** component.

- The rendering of sub-meshes for static and skinned meshes was implemented.

- Support of capturing entity's state was added for all existing type of tracks in TDEAnimationEd. 

- Add support of sampling modes' switching for animation tracks via its context menu. 

- Add support of switching between sampling modes in curve's editor.

- An experimental implementation of a cubic interpolation mode was added into animation tracks.

- The API of **TColor<T>** was extended with new operators overloadings.

- Serialization/Deserialization of **GridGroupLayout** component was added.

- Add support of scaling curves in track sheets' editor mode of the animation editor utility.

- A pallete of editing channels for TVector2/3 curves was added for AnimationEd utility

- A new component which is **GridGroupLayout** was added.

- The support of selection of UI elements in the developer mode was added. 

- The API of **IFont** was extended with a new public method GetDataVersionNumber.

- A new component which is **9SliceImage** was added into the engine.

- Load/Save methods of **C9SliceImage**, **CLayoutElement**, **CLabel**, **CCanvas**, **CImage**, **CInputReceiver** got their implementations.
- Load/Save methods of **CAnimationContainerComponent**, **CMeshAnimatorComponent** got their implementations.

- The identifier of a default skybox's material now can be configured from the project settings.

- A new library **stb_rect_pack** was added into the dependencies directory.

- Add **zlib** into dependencies directory. Also build scripts were updated due to the new library.

- Now **IPackageFileWriter** and **IPackageFileReader** supports compressed files within packages. All conversions are done implicitly.

- A new versioning was introduced into engine's CMakeLists.txt and Config.h files.

- A git hook for pre-push was added to automatically update the project version.

- API of **IBinaryFileReader** was extended with a bunch of new methods **ReadX** that's endian independent.

- API of **IBinaryFileWriter** was extended with a bunch of new methods **WriteX** that's endian independent.

- A new type of file readers was introduced which is **ICsvFileReader**.

- **CU8String** now supports construction from **wchar_t**. Also **_U8Str** suffix was introduced for the type.

- Now **default-profile.camera_profile** is a part of common resources and can be loaded via _DefaultConfigs/default-profile.camera_profile_ identifier.

- Also all configuration assets are available using the following _DefaultConfigs/_ virtual path.

- **CreateComponentsLocalSlice** was added into API of **IWorld**.

- The API of **ISystemManager** was extended with new public methods **ForEachSystems** that allows to iterate over systems and **IsSystemActive**.

- The API of **ISystem** was extended with new public methods **IsActive**, **OnActivated** and **OnDeactivated**.

- A new editor window was added for changing project's settings on the fly. For now it supports to enable/disable game systems.

- Now **IWorld** supports unique components which can be assumed as singletons replacement.

- Add implementation of separate editor's camera

- Shadow mapping's configuration was implemented for the forward renderer

- The configuration of texture's filtering type was implemented.

- **Optick** profiler was integrated into the engine's core.

- The API of **IRenderTarget** was extended with a new public method **Resize(U32, U32)**.

- A new proxy type **CProxyGraphicsContext** was introduced to provide a null graphics context for the console mode.

- The growing of vertex/index buffers was added in dear imgui's code

- A new method **IsScissorTestEnabled()** was added for **IMaterial** interface

- A new implementation **CProxyWindowSystem** was added

- Silent mode was added for **CFileLogger**

- Two new types **CGameUserSettings** and **CProjectSettings** were introduced

- A new type to process input program's console arguments was introduced which is **CProgramOptions**

### Fixed 

- (Fixed issue #82) The incorrect mapping of mouse buttons under UNIX was fixed for **CUnixInputContext**.

- The implementation of **CPhysics2DSystem::InjectBindings** was fixed.

- Segmentation fault caused by **IRaycastContext::Raycast2DClosest** was fixed.

- Utilities configurations were fixed.

- Invalid deletion of GL shader program's handle was fixed.

- (Fixed issue #83) Incorrect initialization of textures storage in **COGLShader** class was fixed.

- **FMOD** libraries for UNIX were removed from ~FMODAudioContext~ plugin's directory. **FMODAudioContext** plugin's compilation is disabled now for UNIX platforms.
You should build it manually with installed FMOD libraries earlier.

- An invalid order of timer's tick was fixed for **CUnixTimer**.

- The invalid implementation of **CUnixWindowSystem::GetClientRect** was fixed.

- Incorrect processing of window resizing was fixed for GLGraphicsContext.

- Some fixes were introduced for GLSL built-in shaders.

- Fix issues in CMakeLists.txt of **TDE2ResourcePacker** utility.

- Update **install.sh** file. Add zlib's dependencies installation command.

- Fix compilation under UNIX with gcc toolchain.

- **DefaultShader.shader**'s TBN matrix computation was fixed. 

- A typo in meshConverter.cpp was fixed. Indices count was written instead of faces' amount.

- (Fixed issue #77) The incorrect invocation of memcpy was fixed in **CImGUIContext::TextField**.

- (Fixed issue #74) Initialization of animation tracks was fixed.

- The incorrect restore of CYAMLArchiveWriter's state was fixed when an array is written.

- The GPU memory access failure in CImGUIContext plugin when buffers are reallocated was fixed. 

- (Fixed issue #75) Rendering of animation curves was fixed.

- (Fixed issue #76) Assertion caused by TDEAnimationEd was fixed.

- The issue when no camera isn't marked as active was fixed. Now if there is no an active game camera the editor's one is used for that role.

- Behaviour of **CImGUIContext::VerticalSeparator** method was fixed.

- Animation curve's points modification was refactored to improve UX.

- The editing of **LayoutElement** anchors and points was fixed.

- The implementation of **CU8String::MoveNext** was fixed.

- **CSkinnedMeshContainer::Save** implementation was fixed to support serialization/deserialization of skeleton's identifier.

- Now renderer's output under both D3D and GL graphics context looks the same and consistent.

- Receiving shadows by skinned meshes was fixed.

- The generation of texture atlas for glyphs in CRuntimeFont was fixed. Now it's constrained with lexicographical order.

- The performance of builtin systems was improved due to move to cache friendly code in their code.

- Optick is now available only under MSVC compiler.

- The behaviour within developer's mode was fixed.

- The dereferencing of nullptr within CObjectSelectionSystem was fixed when the developer's menu is invoked too soon after the start up

- The implementation of editor's camera was fixed and refactored

- The input was fixed for ImGUI's interfaces.

- (Fixed issue #72) Processing of window's resize was fixed under **CWin32WindowSystem**.

- (Fixed issue #44) The bad memory access exception was fixed for the case a window was resized under D3D11 graphics context.

- (Fixed issue #65) The work of IDebugUtility::DrawSphere was fixed to correctly position spheres

- **tde2_mesh_converter** utility's logic was fixed to correctly support work in console mode.

- The main loop in **CWin32WindowSystem** was updated.

- **CKeyboard** in **WindowsInputContext** now uses non-exclusive acquiring mode.

- The implementation of getting keyboard's input was fixed and improved in **CImGUIContext**.

- **CImGUIContext::GradientColorPicker**'s implementation was refactored.

- The implemenation of **COGLGraphicsContext::SetScissorRect** was updated to be consistent when GAPI is switched.

- The loading of default instances was fixed for all types of resources when the specified ones cannot be loaded

- CD3D11GraphicsContext now doesn't assert in SafeReleaseCOM invocations.

- A bunch of Unix related classes were fixed due to last refactoring

### Changed

- Now LUT texture for color grading post-effect is loaded into the shader even if it's not used. This was done to fix some graphical issues under GL graphics context.

- A new config macro was introduced which is **TDE2_BUILTIN_PERF_PROFILER_ENABLED**. **CPerfProfiler** is now disabled by default.

- **AssertImpl** was reimplemented to support messages output.

- (Fixed issue #81) Now all applications can use default parameters if there is no configuration file at working directory.

- **DrawGrid** function was moved into common editor utilities which is **EditorUtils.h**.

- A new iteration of binary mesh format was introduced.

- Current implementation of **CBinaryMeshFileReader** was reimplemented to support newer version of meshes.

- Now **CAnimationCurve**'s track uses tangents instead of control points to change its curvature.

- API of **IArchiveReader** was updated to support default values for getters.

- **ResolveBinding** was exposed to be a part of public API.

- **Wrench** extra submodule was removed from dependencies of the engine's toolset. 

- **TexturePacker**'s argparse dependency was replaced with internal **CProgramOptions** implementation.

- The build scrips were updated to support Microsoft Visual Studio 2022.

- **CObjectSelectionSystem**'s implementation was optimized.

- Now **zlib** library is linked statically.

- **ISceneManager::LoadSceneAsync**'s onResultCallback parameter now allows nullptr as an input.

- Now a resource can be unloaded and removed from the registry of the resource manager via **CBaseResource::Unload**.

- Fix creation of texture samples under OpenGL GAPI context.

- The implementation of **CTextureAtlas** was refactored and now it's updated on the fly.

- **CU8String** class is now just a namespace for helper functions to operate with UTF-8 encoded strings. **U8C** alias was
replaced with strongly typed version called **TUtf8CodePoint**.

- Now **CFileInputStream** and **CFileOuptuStream** support UTF-8 paths.

- The implementations of **CPackageFileReader** and **CPackageFileWriter** were refactored.

- Now **CFileLogger** adds date and time information for the log.

- **tde2_resource_packer** utility was updated to support compressed files within packages.

- The functions SwapXBytes were replaced with a template SwapBytes. Now the engine assumes that all numeric data is stored in little endian manner.
If it's run on big endian machines everything will be swapped into a little endian memory layout.

- Now **CBinaryArchiveWriter** and **CBinaryArchiveReader** are endian independent.

- The implementation of **CFramePostProcessor** was refactored and cleaned up

- The common performance of builtin systems was improved.

- The update of bounds for scene's instances was temporary disabled.

- Now all components use their own pool allocators.

- **Optick** library is not linked statically.

- Implementation of memory allocators was highly refactored.

- The common implementation of the memory manager as a subsystem was excluded. Now local usage of allocators and
memory arenas is more preffered way.

- The implementation of component factories was totally refactored to simplify creation of new ones.

- **CFileLogger** was rewritten in asynchronous manner. Now it uses its own thread to write logs.

- **CUIElementsProcessSystem** was optimized. Now elements are updated only if their layout's changed.

- **CTextureAtlas** now uses **CScopedPtr\<T\>** to store references to resources.

- **tde2_introspector** utility was updated to a new version.

- **ImGUIContext** now uses Dear ImGUI of 1.85 version.

- The API of **IGraphicsContext** was changed. The signature of **SetScissorRect** method was changed from (const TRectF32&) onto (const TRectU32&).

- **IDLLManager** moved from **IWindowSystem** into **IPluginManager** ownership

- **CGameUserSettings::mFlags** was moved into **CProjectSettings** class

- All resources are now wrapped with **CScopedPtr** when returned from the resource manager

- **CResourceManager** is migrated onto CScopedPtr usage.

- The storage of depth-stencil and rasterizer states was optimized in CD3D11GraphicsObjectsManager.

- CMemoryProfiler's instance is thread-safe now.

- Breaking changes. Now the engine and its toolset is targeted for x64 platforms. x86 isn't supported from this moment.

- Now settings are splitted into application specific and project ones

- The localization manager now reads its settings from **CProjectSettings**

- The logger now uses the smart pointer to control its lifetime

- **CDeferOperation** class is replaced with **Wrench::TDeferOperation**

- GraphicsContextTypeToString(E_GRAPHICS_CONTEXT_GAPI_TYPE) and StringToGraphicsContextType(const std::string&) were removed

***

## [0.5.40] 2022-05-10

### Fixed

- (Fixed issue #82) The incorrect mapping of mouse buttons under UNIX was fixed for **CUnixInputContext**.

- The implementation of **CPhysics2DSystem::InjectBindings** was fixed.

- Segmentation fault caused by **IRaycastContext::Raycast2DClosest** was fixed.

- Utilities configurations were fixed.

- Invalid deletion of GL shader program's handle was fixed.

- (Fixed issue #83) Incorrect initialization of textures storage in **COGLShader** class was fixed.

### Added

- The implementation of **CUnixInputContext::GetNormalizedMousePosition** was added.

- Processing of **TOnCharInputEvent** was added for **CUnixWindowSystem**.

### Changed

- Now LUT texture for color grading post-effect is loaded into the shader even if it's not used. This was done to fix some graphical issues under GL graphics context.

## [0.5.39] 2022-05-04

### Fixed

- **FMOD** libraries for UNIX were removed from ~FMODAudioContext~ plugin's directory. **FMODAudioContext** plugin's compilation is disabled now for UNIX platforms.
You should build it manually with installed FMOD libraries earlier.

- An invalid order of timer's tick was fixed for **CUnixTimer**.

- The invalid implementation of **CUnixWindowSystem::GetClientRect** was fixed.

- Incorrect processing of window resizing was fixed for GLGraphicsContext.

### Added

- **CUnixFileSystem::GetUserDirectory** and **CUnixFileSystem::GetApplicationDataPath** have got their implementations.

- **CUnixWindowSystem::GetClientRect**'s got implementation.

- Default resources for SandboxGame project.

- The implementation of **CUnixWindowSystem::SaveFileDialog** and **CUnixWindowSystem::OpenFileDialog**.

- **CUnixInputContext::SetOnCharInputCallback**'s got implementation.

## [0.5.38] 2022-04-28

### Fixed

- Some fixes were introduced for GLSL built-in shaders.

- Fix issues in CMakeLists.txt of **TDE2ResourcePacker** utility.

- Update **install.sh** file. Add zlib's dependencies installation command.

- Fix compilation under UNIX with gcc toolchain.

### Changed

- A new config macro was introduced which is **TDE2_BUILTIN_PERF_PROFILER_ENABLED**. **CPerfProfiler** is now disabled by default.

- **AssertImpl** was reimplemented to support messages output.

- (Fixed issue #81) Now all applications can use default parameters if there is no configuration file at working directory.

## [0.5.37] 2022-04-19

### Added

- **CParticleEmitter** component now supports a non-looped playback mode.

- The inspector for **CParticleEmitter** was implemented.

### Changed

- **DrawGrid** function was moved into common editor utilities which is **EditorUtils.h**.

## [0.5.36] 2022-04-13

### Added

- Implementation of **tde2_mesh_converter** utility was extended to support LODs for meshes.

- A new type of component which is **CLODStrategy** was added. Also corresponding system **CLODMeshSwitchSystem** was defined to control LODs.

- The implementation of basic parallax mapping effect was added into **TDEngine2Lighting.inc** shader include file.

### Fixed

- **DefaultShader.shader**'s TBN matrix computation was fixed. 

## [0.5.35] 2022-04-06

### Added

- Support of **sub-mesh-id** property was added into **CStaticMeshContainer** component.

- The rendering of sub-meshes for static and skinned meshes was implemented.

### Changed

- A new iteration of binary mesh format was introduced.

- Current implementation of **CBinaryMeshFileReader** was reimplemented to support newer version of meshes.

### Fixed

- A typo in meshConverter.cpp was fixed. Indices count was written instead of faces' amount.

- (Fixed issue #77) The incorrect invocation of memcpy was fixed in **CImGUIContext::TextField**.

## [0.5.34] 2022-03-31

### Added

- Support of capturing entity's state was added for all existing type of tracks in TDEAnimationEd. 

## [0.5.33] 2022-03-30

### Added

- Add support of sampling modes' switching for animation tracks via its context menu. 

- Add support of switching between sampling modes in curve's editor.

- An experimental implementation of a cubic interpolation mode was added into animation tracks.

- The API of **TColor<T>** was extended with new operators overloadings.

### Fixed

- (Fixed issue #74) Initialization of animation tracks was fixed.

- The incorrect restore of CYAMLArchiveWriter's state was fixed when an array is written.

- The GPU memory access failure in CImGUIContext plugin when buffers are reallocated was fixed. 

- (Fixed issue #75) Rendering of animation curves was fixed.

- (Fixed issue #76) Assertion caused by TDEAnimationEd was fixed.

### Changed

- Now **CAnimationCurve**'s track uses tangents instead of control points to change its curvature.

- API of **IArchiveReader** was updated to support default values for getters.

- **ResolveBinding** was exposed to be a part of public API.

## [0.5.32] 2022-03-16

### Added

- Serialization/Deserialization of **GridGroupLayout** component was added.

- Add support of scaling curves in track sheets' editor mode of the animation editor utility.

- A pallete of editing channels for TVector2/3 curves was added for AnimationEd utility

### Fixed

- The issue when no camera isn't marked as active was fixed. Now if there is no an active game camera the editor's one is used for that role.

- Behaviour of **CImGUIContext::VerticalSeparator** method was fixed.

- Animation curve's points modification was refactored to improve UX.

### Changed

- **Wrench** extra submodule was removed from dependencies of the engine's toolset. 

- **TexturePacker**'s argparse dependency was replaced with internal **CProgramOptions** implementation.

## [0.5.31] 2022-03-08

### Added

- A new component which is **GridGroupLayout** was added.

### Changed

- The build scrips were updated to support Microsoft Visual Studio 2022.

### Fixed

## [0.5.30] 2022-02-21

### Added

- The support of selection of UI elements in the developer mode was added. 

### Changed

- **CObjectSelectionSystem**'s implementation was optimized.

### Fixed

- The editing of **LayoutElement** anchors and points was fixed.

## [0.5.29] 2022-02-20

### Added

- The API of **IFont** was extended with a new public method GetDataVersionNumber.

- A new component which is **9SliceImage** was added into the engine.

- Load/Save methods of **C9SliceImage**, **CLayoutElement**, **CLabel**, **CCanvas**, **CImage**, **CInputReceiver** got their implementations.
- Load/Save methods of **CAnimationContainerComponent**, **CMeshAnimatorComponent** got their implementations.

- The identifier of a default skybox's material now can be configured from the project settings.

### Changed

- Now **zlib** library is linked statically.

- **ISceneManager::LoadSceneAsync**'s onResultCallback parameter now allows nullptr as an input.

### Fixed

- The implementation of **CU8String::MoveNext** was fixed.

- **CSkinnedMeshContainer::Save** implementation was fixed to support serialization/deserialization of skeleton's identifier.

## [0.5.28] 2022-02-06

### Added

- A new library **stb_rect_pack** was added into the dependencies directory.

### Changed

- Now a resource can be unloaded and removed from the registry of the resource manager via **CBaseResource::Unload**.

- Fix creation of texture samples under OpenGL GAPI context.

- The implementation of **CTextureAtlas** was refactored and now it's updated on the fly.

### Fixed

- Now renderer's output under both D3D and GL graphics context looks the same and consistent.

- Receiving shadows by skinned meshes was fixed.

- The generation of texture atlas for glyphs in CRuntimeFont was fixed. Now it's constrained with lexicographical order.

## [0.5.27] 2022-02-01

### Added

- Add **zlib** into dependencies directory. Also build scripts were updated due to the new library.

- Now **IPackageFileWriter** and **IPackageFileReader** supports compressed files within packages. All conversions are done implicitly.

### Changed

- **CU8String** class is now just a namespace for helper functions to operate with UTF-8 encoded strings. **U8C** alias was
replaced with strongly typed version called **TUtf8CodePoint**.

- Now **CFileInputStream** and **CFileOuptuStream** support UTF-8 paths.

- The implementations of **CPackageFileReader** and **CPackageFileWriter** were refactored.

- Now **CFileLogger** adds date and time information for the log.

- **tde2_resource_packer** utility was updated to support compressed files within packages.

## [0.5.26] 2022-01-22

### Added

- A new versioning was introduced into engine's CMakeLists.txt and Config.h files.

- A git hook for pre-push was added to automatically update the project version.

- API of **IBinaryFileReader** was extended with a bunch of new methods **ReadX** that's endian independent.

- API of **IBinaryFileWriter** was extended with a bunch of new methods **WriteX** that's endian independent.

- A new type of file readers was introduced which is **ICsvFileReader**.

- **CU8String** now supports construction from **wchar_t**. Also **_U8Str** suffix was introduced for the type.

### Changed

- The functions SwapXBytes were replaced with a template SwapBytes. Now the engine assumes that all numeric data is stored in little endian manner.
If it's run on big endian machines everything will be swapped into a little endian memory layout.

- Now **CBinaryArchiveWriter** and **CBinaryArchiveReader** are endian independent.

## [0.5.25] 2022-01-16

### Added

- Now **default-profile.camera_profile** is a part of common resources and can be loaded via _DefaultConfigs/default-profile.camera_profile_ identifier.

- Also all configuration assets are available using the following _DefaultConfigs/_ virtual path.

- **CreateComponentsLocalSlice** was added into API of **IWorld**.

### Changed 

- The implementation of **CFramePostProcessor** was refactored and cleaned up

- The common performance of builtin systems was improved.

- The update of bounds for scene's instances was temporary disabled.

### Fixed

- The performance of builtin systems was improved due to move to cache friendly code in their code.

## [0.5.24] 2021-12-31

### Added

- The API of **ISystemManager** was extended with new public methods **ForEachSystems** that allows to iterate over systems and **IsSystemActive**.

- The API of **ISystem** was extended with new public methods **IsActive**, **OnActivated** and **OnDeactivated**.

- A new editor window was added for changing project's settings on the fly. For now it supports to enable/disable game systems.

### Changed

- Now all components use their own pool allocators.

## [0.5.23] 2021-12-18

### Changed

- **Optick** library is not linked statically.

- Implementation of memory allocators was highly refactored.

- The common implementation of the memory manager as a subsystem was excluded. Now local usage of allocators and
memory arenas is more preffered way.

## [0.5.22] 2021-12-01

### Changed

- The implementation of component factories was totally refactored to simplify creation of new ones.

### Fixed

- Optick is now available only under MSVC compiler.

## [0.5.21] 2021-12-08

### Added

- Now **IWorld** supports unique components which can be assumed as singletons replacement.

- Add implementation of separate editor's camera

### Fixed

- The behaviour within developer's mode was fixed.

- The dereferencing of nullptr within CObjectSelectionSystem was fixed when the developer's menu is invoked too soon after the start up

- The implementation of editor's camera was fixed and refactored

## [0.5.20] 2021-11-30

### Added

- Shadow mapping's configuration was implemented for the forward renderer

### Fixed

- The input was fixed for ImGUI's interfaces.

- (Fixed issue #72) Processing of window's resize was fixed under **CWin32WindowSystem**.

## [0.5.19] 2021-11-23

### Added

- The configuration of texture's filtering type was implemented.

- **Optick** profiler was integrated into the engine's core.

### Changed

- **CFileLogger** was rewritten in asynchronous manner. Now it uses its own thread to write logs.

- **CUIElementsProcessSystem** was optimized. Now elements are updated only if their layout's changed.

## [0.5.18] 2021-11-14

### Changed

- **CTextureAtlas** now uses **CScopedPtr\<T\>** to store references to resources.

## [0.5.17] 2021-11-14

### Added

- The API of **IRenderTarget** was extended with a new public method **Resize(U32, U32)**.

### Fixed

- (Fixed issue #44) The bad memory access exception was fixed for the case a window was resized under D3D11 graphics context.

## [0.5.16] 2021-11-13

### Changed

- **tde2_introspector** utility was updated to a new version.

## [0.5.15] 2021-11-13

### Fixed

- (Fixed issue #65) The work of IDebugUtility::DrawSphere was fixed to correctly position spheres

## [0.5.14] 2021-11-12

### Added

- A new proxy type **CProxyGraphicsContext** was introduced to provide a null graphics context for the console mode.

### Fixed 

- **tde2_mesh_converter** utility's logic was fixed to correctly support work in console mode.

## [0.5.13] 2021-11-11

### Fixed

- The main loop in **CWin32WindowSystem** was updated.
- **CKeyboard** in **WindowsInputContext** now uses non-exclusive acquiring mode.
- The implementation of getting keyboard's input was fixed and improved in **CImGUIContext**.

## [0.5.12] 2021-11-07

### Added

- The growing of vertex/index buffers was added in dear imgui's code

### Fixed

- **CImGUIContext::GradientColorPicker**'s implementation was refactored.

## [0.5.11] 2021-11-06

### Added

- A new method **IsScissorTestEnabled()** was added for **IMaterial** interface

### Changed 

- **tde2_introspector** utility was updated.
- **ImGUIContext** now uses Dear ImGUI of 1.85 version.
- The API of **IGraphicsContext** was changed. The signature of **SetScissorRect** method was changed from (const TRectF32&) onto (const TRectU32&).

### Fixed

- The implemenation of **COGLGraphicsContext::SetScissorRect** was updated to be consistent when GAPI is switched.

## [0.5.10] 2021-11-01

### Changed

- **IDLLManager** moved from **IWindowSystem** into **IPluginManager** ownership

### Added

- A new implementation **CProxyWindowSystem** was added
- Silent mode was added for **CFileLogger**

## [0.5.9] 2021-10-31

### Changed

- **CGameUserSettings::mFlags** was moved into **CProjectSettings** class

## [0.5.8] 2021-10-30

### Changed

- All resources are now wrapped with **CScopedPtr** when returned from the resource manager

### Fixed 

- The loading of default instances was fixed for all types of resources when the specified ones cannot be loaded

## [0.5.7] 2021-10-28

### Changed

- **CResourceManager** is migrated onto CScopedPtr usage.

## [0.5.6] 2021-10-26

### Fixed 

- CD3D11GraphicsContext now doesn't assert in SafeReleaseCOM invocations.

### Changed

- The storage of depth-stencil and rasterizer states was optimized in CD3D11GraphicsObjectsManager.
- CMemoryProfiler's instance is thread-safe now.

## [0.5.5] 2021-10-17

### Fixed 

- A bucnh of Unix related classes were fixed due to last refactoring

## [0.5.4] 2021-10-16

### Changed

- Breaking changes. Now the engine and its toolset is targeted for x64 platforms. x86 isn't supported from this moment.

## [0.5.3] 2021-10-09

### Changed

- Now settings are splitted into application specific and project ones
- The localization manager now reads its settings from **CProjectSettings**

### Added

- Two new types **CGameUserSettings** and **CProjectSettings** were introduced

## [0.5.2]  2021-10-06

### Changed

- The logger now uses the smart pointer to control its lifetime

### Added

- A new type to process input program's console arguments was introduced which is **CProgramOptions**

## [0.5.1]  2021-09-29

### Changed

- **CDeferOperation** class is replaced with **Wrench::TDeferOperation**

- GraphicsContextTypeToString(E_GRAPHICS_CONTEXT_GAPI_TYPE) and StringToGraphicsContextType(const std::string&) were removed

## [0.5.0]  2021-08-02

### Changed

### Added

- An implementation of basic material functionality was introduced

- A pack of utilities were added including tde2_mesh_converter, tde2_resource_packer, TDE2FontEd, TDE2AnimationEd

- Scene manager with support of sync/async scene loading was added

- A few types of textures (2D / Cubemap) were supported

- Off-screen rendering support was also provided via RenderBuffer / DepthBuffer resources

- Basic functionality of save manager was added

- Support of UI system with flexible layout was implemented

- Particles with their own editor TDE2ParticlesEd

- 2D/3D physics

- Audio system based on FMOD library

- Post-processing camera stack

- Localization manager with corresponding resource to store locales data

- first iteration of 3D animation system

- Support of skinned meshes

### Fixed

***

## [0.4.22] - 2020-10-08

### Changed

- The internal type CResult<T, E> was replaced with Wrench::Result<T, E>

- CStringUtils API's was partially replaced with Wrench::StringUtils

## [0.4.0] - 2019-12-24

### Added

- An implementation of basic materials system with support

- Support of static 3d meshes

- Integration of box2d as 2D physics engine

- Font rendering system was added into the engine for debug purposes in this build

### Changed

- Implementation of ECS system was updated

- Now user can specify interfaces instead of particular classes for all methods of **IFileSystem**

## [0.3.63] - 2019-10-07

### Added

- Support of cubemaps for both D3D11 and OGL3.x graphics contexts

- Implement blending states for materials

- An asynchronous I/O operations were introduced for text and binary file readers / writers

- Now the engine supports reading and writing from/into YAML files

- Texture atlases support was introduced

- A new debug infrastructure, that's represented with IDebugUtility, was added

### Fixed

- Fixed existed memory leaks (issue #32)

- **CConfigFileReader**'s implementation was fixed (issue #23)

### Changed

- Now instead of concrete classes you should use their interfaces when work with the file system methods

# Template 

## [MAJOR.MINOR.BUILD] - YYYY-MM-DD

### Added
### Fixed
### Changed