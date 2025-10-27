cmake_minimum_required(VERSION 3.10)
project(OpenGLLearning)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_C_STANDARD 11)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}/Debug/bin")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/Release/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}/Debug/lib")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/Release/lib")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}/Debug/lib")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/Release/lib")

if(WIN32)
else()
    # set(CMAKE_CXX_COMPILER "/opt/homebrew/bin/aarch64-apple-darwin24-g++-14")
    add_compile_options(-fdeclspec)
    # if (APPLE)
    #     set(CMAKE_OSX_ARCHITECTURES "arm64")
    # else()  # UNIX
    # endif()
endif()

if(NOT DEFINED CWD)
    get_filename_component(CWD "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)
    message(STATUS "CWD is not defined, set to parent directory: ${CWD}")
    # message(FATAL_ERROR "CWD is not defined! Please pass -DCWD=...")
endif()

# -------------------- Dependencies -------------------- #

#  glm  #
add_subdirectory(${CWD}/3rd/glm ${CMAKE_BINARY_DIR}/glm-build)

#  QT  #
if(WIN32)
    set(QT_DIR "C:\\Qt\\6.9.0\\mingw_64")
    list(APPEND CMAKE_PREFIX_PATH "${QT_DIR}/lib/cmake/Qt6")
elseif(APPLE)
    set(QT_DIR "/Users/hanshi/Qt/6.9.0/macos")
    list(APPEND CMAKE_PREFIX_PATH "${QT_DIR}/lib/cmake/Qt6")
else()
    message(FATAL_ERROR "Unsupported platform")
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets OpenGL OpenGLWidgets)
link_directories(${QT_DIR}/lib)
add_definitions(-DQT_NO_KEYWORDS)

# Qt Config
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# fmt #
add_subdirectory(${CWD}/3rd/fmt-11.2.0 ${CMAKE_BINARY_DIR}/fmt)

# -------------------- Source -------------------- #

#  glad  #
set(GLAD_SRC "${CWD}/3rd/glad/src/glad.c")

# Generate .qrc
execute_process(
    COMMAND python GenerateQRC.py
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)

# Search source

file(GLOB_RECURSE YAGE_SRC
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/UI/*.h"
    # "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.h"
    # "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp"
)
# list(APPEND YAGE_SRC
#     "${CMAKE_CURRENT_SOURCE_DIR}/Source/UI/MainDialog.h"
# )
message("YAGE_SRC: ${YAGE_SRC}")

file(GLOB_RECURSE YAGE_UI_LIST "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.ui")
message("YAGE_UI_LIST: ${YAGE_UI_LIST}")

file(GLOB YAGE_QRC_LIST "${CMAKE_CURRENT_SOURCE_DIR}/Assets/*.qrc")
message("YAGE_QRC_LIST: ${YAGE_QRC_LIST}")

# -------------------- Target -------------------- #

if(WIN32)
    qt_add_executable(Run
        MANUAL_FINALIZATION
        ${YAGE_SRC} ${YAGE_UI_LIST} ${YAGE_QRC_LIST}
        ${GLAD_SRC}
    )

    target_link_libraries(Run PRIVATE
        glm::glm
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::OpenGL
        Qt6::OpenGLWidgets
        opengl32
        "${CWD}/3rd/assimp/bin/libassimp-6.dll"
        fmt::fmt
    )

    # 把 assimp 库复制到输出目录
    add_custom_command(TARGET Run POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CWD}/3rd/assimp/bin/libassimp-6.dll"
        $<TARGET_FILE_DIR:Run>
        COMMENT "Copying yourlib.dll to output directory"
    )

    # Use windeployqt to deploy all necessary Qt dependencies
    add_custom_command(TARGET Run POST_BUILD
        COMMAND ${QT_DIR}/bin/windeployqt.exe --no-translations --no-svg --no-opengl-sw $<TARGET_FILE:Run>
        WORKING_DIRECTORY $<TARGET_FILE_DIR:Run> # Important: run windeployqt in the target's output directory
        COMMENT "Deploying Qt dependencies for Run target using windeployqt"
        VERBATIM # Ensures arguments are passed correctly
    )
elseif(APPLE)
    qt_add_executable(Run
        MANUAL_FINALIZATION
        ${YAGE_SRC} ${YAGE_UI_LIST} ${YAGE_QRC_LIST}
        ${GLAD_SRC}
    )
    target_link_libraries(Run PRIVATE
        glm::glm
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::OpenGL
        Qt6::OpenGLWidgets
        "${CWD}/3rd/assimp/bin/libassimp.dylib"
        fmt::fmt
    )
    # TODO == hxx mac deploy
endif()

target_include_directories(Run PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/Source
    # ${CMAKE_BINARY_DIR}/Run_autogen/include
    ${CWD}/3rd/glad/include
    ${CWD}/3rd/stb
    ${CWD}/3rd/assimp/include
    ${CWD}/3rd/cereal/include
    ${CWD}/3rd/nlohmann_json/include
    ${CWD}/3rd/fmt-11.2.0/include
)

qt_finalize_executable(Run)
