cmake_minimum_required(VERSION 3.21)

project(ProOneCloneVST3 VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(VST3_SDK_PATH "" CACHE PATH "Path to the Steinberg VST3 SDK root")
if (NOT EXISTS "${VST3_SDK_PATH}/CMakeLists.txt")
    message(FATAL_ERROR "VST3_SDK_PATH must point to the Steinberg VST3 SDK root.")
endif ()

# Keep SDK examples disabled, but enable VSTGUI for the custom editor.
set(SMTG_ENABLE_VST3_PLUGIN_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SMTG_ENABLE_VST3_HOSTING_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SMTG_ENABLE_VSTGUI_SUPPORT ON CACHE BOOL "" FORCE)

add_subdirectory("${VST3_SDK_PATH}" "${CMAKE_BINARY_DIR}/vst3sdk")
smtg_enable_vst3_sdk()

smtg_add_vst3plugin(ProOneClone
    source/pluginfactory.cpp
    source/pluginids.h
    source/parameters.h
    source/proonecontroller.h
    source/proonecontroller.cpp
    source/prooneprocessor.h
    source/prooneprocessor.cpp
    source/synthengine.h
    source/synthengine.cpp
    resource/proone.uidesc
)

target_include_directories(ProOneClone PRIVATE source)
target_link_libraries(ProOneClone PRIVATE sdk vstgui_support)
smtg_target_add_plugin_resources(ProOneClone
    RESOURCES
        resource/proone.uidesc
)

smtg_target_configure_version_file(ProOneClone)

if (SMTG_MAC)
    smtg_target_set_bundle(ProOneClone
        BUNDLE_IDENTIFIER com.cursoraudio.prooneclone
        COMPANY_NAME "Cursor Audio"
    )
endif ()
