cmake_minimum_required(VERSION 3.15)

# MSVCのランタイムライブラリ設定をCMakeで管理する
cmake_policy(SET CMP0091 NEW)

# vcpkgのx64-windows-staticに合わせて静的ランタイムを使用する
set(CMAKE_MSVC_RUNTIME_LIBRARY
    "MultiThreaded$<$<CONFIG:Debug>:Debug>"
)

project(FrameworkCommonTest VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSION ON)

set(FRAMEWORK_HEADER_DIRS
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Include/00_Common"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Include/01_Application"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Include/02_GameLoop"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Include/03_Timer"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Include/04_Scene"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Include/05_Renderer"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Include/05_Renderer/00_Buffer/01_FrameBuffer"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Include/05_Renderer/00_Buffer/02_PixelBuffer"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Include/05_Renderer/01_Color"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Include/05_Renderer/99_BackEnd/01_CMD/01_CmdDisplayInfo"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Include/05_Renderer/99_BackEnd/02_Windows"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Include/05_Renderer/99_BackEnd/03_Android"
)

set(FRAMEWORK_SOURCE
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Source/main.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Source/00_Common/CastDefines.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Source/00_Common/LogSystem.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Source/00_Common/SafeMemory.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Source/01_Application/Application.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Source/02_GameLoop/GameLoop.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Source/03_Timer/Timer.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Source/04_Scene/Scene.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Source/04_Scene/SceneLifecycle.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Source/04_Scene/SceneManager.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Source/05_Renderer/Renderer.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Source/05_Renderer/00_Buffer/01_FrameBuffer/FrameBuffer.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Source/05_Renderer/00_Buffer/02_PixelBuffer/PixelBuffer.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Source/05_Renderer/99_BackEnd/01_CMD/01_CmdDisplayInfo/CmdDisplayInfo.c"
)

set(FRAMEWORK_STARTUP_SCENE "TitleScene")
set(FRAMEWORK_USER_SCENES
    "TitleScene"
    "GameScene"
)

set(SCENE_DECLARATIONS "")
set(SCENE_DEFINITIONS "")

foreach(SCENE IN LISTS FRAMEWORK_USER_SCENES)

    string(APPEND SCENE_DECLARATIONS
        "extern int ${SCENE}_Initialize(void); \n"
        "extern int ${SCENE}_Update(const SceneContext*, double, double); \n"
        "extern int ${SCENE}_Exit(void); \n"
    )

    string(APPEND SCENE_DEFINITIONS
        "{ \"${SCENE}\", ${SCENE}_Initialize, ${SCENE}_Update, ${SCENE}_Exit },\n"
    )
endforeach()

set(GENERATED_DIR
        "${CMAKE_CURRENT_BINARY_DIR}/generated"
)

file(MAKE_DIRECTORY "${GENERATED_DIR}")

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Source/04_Scene/SceneEntry.c.in"
    "${GENERATED_DIR}/SceneEntry.c"
    @ONLY
)

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Include/04_Scene/SceneEntry.h.in"
    "${GENERATED_DIR}/SceneEntry.h"
    @ONLY
)


set(GENERATED_SOURCE "${GENERATED_DIR}/SceneEntry.c")

set(USER_PROGRAMS
    "UserProgrameSource/01_Scene/TitleScene.c"
    "UserProgrameSource/01_Scene/GameScene.c"
)

set(USER_PROGRAME_HEADER_DIR
    "UserProgrameSource/01_Scene"
)

add_library(FrameworkLibrary STATIC
    "${FRAMEWORK_SOURCE}"
    "${GENERATED_SOURCE}"
)

target_include_directories(FrameworkLibrary
    PUBLIC
        ${FRAMEWORK_HEADER_DIRS}
        "${GENERATED_DIR}"
)

add_executable(${PROJECT_NAME}
    ${USER_PROGRAMS}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    FrameworkLibrary
)

target_include_directories(${PROJECT_NAME} PRIVATE
    "${FRAMEWORK_HEADER_DIRS}"
    "${USER_PROGRAME_HEADER_DIR}"
    "${GENERATED_DIR}"
)

include(FetchContent)
include(CTest)
include(GoogleTest)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.17.0
)

FetchContent_MakeAvailable(googletest)

if(BUILD_TESTING)

if(NOT TARGET GTest::gtest_main)
    message(FATAL_ERROR "GoogleTest target GTest:gtest_main was not created.")
endif()

add_executable(SafeMemoryTest
                Tests/Common/test_SafeMemory.cpp
                Framework/Source/00_Common/SafeMemory.c
                Framework/Source/03_Timer/Timer.c)

target_include_directories(SafeMemoryTest PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Include/00_Common")

target_link_libraries(SafeMemoryTest PRIVATE
    GTest::gtest_main
)

gtest_discover_tests(SafeMemoryTest)

# Timerのテスト
add_executable(TimerTest
    Tests/Timer/test_Timer.cpp
    Framework/Source/00_Common/SafeMemory.c
    Framework/Source/00_Common/LogSystem.c
    Framework/Source/03_Timer/Timer.c
)

target_include_directories(TimerTest
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Include/00_Common"
        "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Include/01_Application"
        "${CMAKE_CURRENT_SOURCE_DIR}/Framework/Include/03_Timer"
)

target_compile_definitions(TimerTest
    PRIVATE
        TIMER_TEST
)

target_link_libraries(TimerTest
    PRIVATE
        GTest::gtest_main
)

gtest_discover_tests(TimerTest)

endif()