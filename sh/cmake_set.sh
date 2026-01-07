#!/bin/bash

echo '
# Change in CMakeLists.txt:

set(TS_FILES
lang/${PROJECT_NAME}_ru_RU.ts
)

# Setup target executable with the same name as our project
add_executable(${PROJECT_NAME} ${SAMPLE_TARGET_DEFINITION_ADDENDUM}'

2>/dev/null ls -1 {../cher,../ids,..}/*.{h,cpp,ui} | sed 's/\.\.\///'
echo '${TS_FILES}
)

find_package(Qt${QT_VERSION} COMPONENTS Widgets LinguistTools REQUIRED)

set_source_files_properties(${TS_FILES} PROPERTIES OUTPUT_LOCATION "${CMAKE_CURRENT_BINARY_DIR}/lang")
qt5_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})
target_sources(${PROJECT_NAME} PUBLIC ${QM_FILES})'
