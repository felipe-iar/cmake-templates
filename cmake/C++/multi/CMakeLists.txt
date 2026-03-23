# This IDE supports CMake 3.31 or later
cmake_minimum_required(VERSION 3.31)

# Declare a CMake C++ project (top-level)
project(MultiTarget LANGUAGES CXX)

add_subdirectory(library)
add_subdirectory(executable)

## Uncomment this section to generate a clangd-compatible compile_commands file when building.
## This is useful for configuring code completion in editors like Visual Studio Code.
#cmake_path(GET CMAKE_C_COMPILER PARENT_PATH BIN_DIR)
#cmake_path(GET BIN_DIR PARENT_PATH TOOLKIT_DIR)
#add_custom_target(clangd_compile_commands ALL
#  COMMAND ${TOOLKIT_DIR}/../common/bin/iarbuild${CMAKE_HOST_EXECUTABLE_SUFFIX}
#    -E clangd_compile_commands
#    --output $<TARGET_FILE_DIR:${PROJECT_NAME}>/compile_commands.json
#    --build-dir ${CMAKE_CURRENT_BINARY_DIR}
#    --configuration $<CONFIG>
#    --parallel 4
#  COMMENT "Generating $<TARGET_FILE_DIR:${PROJECT_NAME}>/compile_commands.json"
#)
