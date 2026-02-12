# IDS UI-1220SE-C-HQ
# https://en.ids-imaging.com/ids-peak.html
# https://en.ids-imaging.com/download-peak.html
# https://en.ids-imaging.com/manuals/ids-peak/ids-peak-user-manual/2.19/en/program-procedure.html

# https://www.1stvision.com/cameras/IDS/IDS-manuals/en/program-set-roi.html
# Расскажи про "Быстрое перемещение ROI" на C++
# https://www.1stvision.com/cameras/IDS/IDS-manuals/en/sequencer-control.html

cmake_minimum_required(VERSION 3.2...3.12 FATAL_ERROR)

set(CMAKE_PREFIX_PATH /opt/ids-peak-with-ueyetl_2.19.0.0-260_amd64)

if(POLICY CMP0076)
    cmake_policy(SET CMP0076 NEW)
endif()

# project("veneer_sorting" VERSION 0.1 LANGUAGES CXX)
project ("veneer_sorting")

option(USE_QT6_VERSION OFF)
# option(USE_QTQUICK_COMPILER ON)

message (STATUS "[${PROJECT_NAME}] Processing ${CMAKE_CURRENT_LIST_FILE}")

if(USE_QT6_VERSION)
    set(QT_VERSION 6)
else()
    set(QT_VERSION 5)
endif()

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

if (MSVC)
    set (SAMPLE_TARGET_DEFINITION_ADDENDUM WIN32)
endif ()

set(TS_FILES
    lang/${PROJECT_NAME}_be_BY.ts
    lang/${PROJECT_NAME}_en_US.ts
    lang/${PROJECT_NAME}_ja_JP.ts
    lang/${PROJECT_NAME}_pt_PT.ts
    lang/${PROJECT_NAME}_ru_RU.ts
    lang/${PROJECT_NAME}_zh_CN.ts)

set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    settingswindow.cpp
    settingswindow.h
    settingswindow.ui
    ids/acquisitionworker.cpp
    ids/acquisitionworker.h
    # ids/backend.cpp
    # ids/backend.h
    ids/camera.cpp
    ids/camera.h
    ids/imageconverterworker.cpp
    ids/imageconverterworker.h

    cher/camerascene.cpp
    cher/camerascene.h
    cher/cameraview.cpp
    cher/cameraview.h

    cher/global.cpp
    cher/global.h
    cher/inifile.cpp
    cher/inifile.h
    cher/language.cpp
    cher/language.h

    ${TS_FILES}
)
# Setup target executable with the same name as our project
add_executable (${PROJECT_NAME} ${SAMPLE_TARGET_DEFINITION_ADDENDUM}
    ${PROJECT_SOURCES}
)

# target_sources(${PROJECT_NAME} PUBLIC
#     ${TS_FILES}
# )

# Find packages
find_package (Qt${QT_VERSION} COMPONENTS Widgets LinguistTools REQUIRED)

set_source_files_properties(${TS_FILES} PROPERTIES OUTPUT_LOCATION "${CMAKE_CURRENT_BINARY_DIR}/lang")
qt5_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})
target_sources(${PROJECT_NAME} PUBLIC ${QM_FILES})

if (NOT TARGET ids_peak)
    find_package (ids_peak REQUIRED)
endif ()

if (NOT TARGET ids_peak_icv)
    find_package (ids_peak_icv REQUIRED)
endif()

find_package (Threads REQUIRED)

find_package (Qt${QT_VERSION} COMPONENTS Widgets Core Gui REQUIRED)
set(QT_INSTALL_PREFIX "${_qt${QT_VERSION}Core_install_prefix}")

# Set include directories
target_include_directories (${PROJECT_NAME}
    PRIVATE ${CMAKE_CURRENT_LIST_DIR}
    # PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}
)

# Link against libraries
target_link_libraries (${PROJECT_NAME} PRIVATE
    ids_peak::ids_peak
    ids_peak_icv::ids_peak_icv
    ${CMAKE_THREAD_LIBS_INIT}
    Qt${QT_VERSION}::Widgets
    Qt${QT_VERSION}::Core
    Qt${QT_VERSION}::Gui
)

# Call deploy functions
# These functions will add a post-build steps to your target in order to copy all needed files (e.g. DLL's) to the output directory.
ids_peak_deploy(${PROJECT_NAME})
ids_peak_icv_deploy(${PROJECT_NAME})

if ((CMAKE_CXX_COMPILER_ID MATCHES GNU) OR (CMAKE_CXX_COMPILER_ID MATCHES Clang))
    # ignore errors in headers from qt widgets include directories
    foreach (INCLUDE_DIR ${Qt5Widgets_INCLUDE_DIRS})
        if (NOT "${INCLUDE_DIR}" STREQUAL "/usr/include")
            set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -isystem ${INCLUDE_DIR}")
        endif ()
    endforeach ()
endif ()

# Set C++ standard to 14 (required for ids_peak)
set_target_properties(${PROJECT_NAME} PROPERTIES
    CXX_STANDARD 14
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS NO
)

# Enable multiprocessing for MSVC
if (MSVC)
    target_compile_options (${PROJECT_NAME}
        PRIVATE "/MP"
    )
endif ()

if (WIN32)
    if(NOT WINDEPLOYQT_EXECUTABLE)
        get_target_property(_qmake_executable Qt${QT_VERSION}::qmake IMPORTED_LOCATION)
        get_filename_component(_qt_bin_dir "${_qmake_executable}" DIRECTORY)
        find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${_qt_bin_dir}")
    endif()

    # Copy Qt files to the output folder
    message (STATUS "[${PROJECT_NAME}] Add PostBuildStep for copy of the Qt libs.")
    add_custom_command (TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND "${WINDEPLOYQT_EXECUTABLE}"
            --no-quick-import
            --no-translations
            --no-system-d3d-compiler
            --no-opengl-sw
            --no-svg
            --dir $<TARGET_FILE_DIR:${PROJECT_NAME}>
            $<TARGET_FILE:${PROJECT_NAME}>
            )
endif ()

# For unix Build we need the environment variable GENICAM_GENTL32_PATH respectivily GENICAM_GENTL64_PATH to find the GenTL producer libraries.
# To set these environment variables a shell script is used. This script can be automatically generated via ids_peak_generate_starter_script.
# The shell script will be saved at ${CMAKE_CURRENT_BINARY_DIR}/${targetName}.sh and automatically copied to the output directory during post-build.

# To run the samples run this script, not the binary.
if(UNIX)
    ids_peak_generate_starter_script(${PROJECT_NAME})
endif()
