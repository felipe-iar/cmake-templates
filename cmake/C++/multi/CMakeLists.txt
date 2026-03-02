# This IDE supports CMake 3.31 or later
cmake_minimum_required(VERSION 3.31)


# This project only works with Ninja Multi-Config
if(NOT "${CMAKE_GENERATOR}" STREQUAL "Ninja Multi-Config")
  message(FATAL_ERROR "This project only works with the Ninja Multiconfig generator")
endif()

# Set CMake for cross-compiling
set(CMAKE_SYSTEM_NAME Generic)

# Enable just the Debug configuration as this project uses printf
set(CMAKE_CONFIGURATION_TYPES Debug)

# Declare a CMake top project
project(MultiTarget)

# Get the TOOLKIT_DIR path
if(DEFINED ENV{CXX})
  get_filename_component(BIN_DIR $ENV{CXX} DIRECTORY)
else()
  get_filename_component(BIN_DIR ${CMAKE_CXX_COMPILER} DIRECTORY)
endif()
get_filename_component(TOOLKIT_DIR ${BIN_DIR} PATH)
unset(BIN_DIR)

add_subdirectory(executable)
add_subdirectory(library)

# Uncomment this section to generate a clangd-compatible compile_commands file when building.
# This is useful to configure code completion for editors like Visual Studio Code.
# add_custom_target(clangd_compile_commands ALL COMMAND
#   ${TOOLKIT_DIR}/../common/bin/iarbuild${CMAKE_HOST_EXECUTABLE_SUFFIX}
#     -E clangd_compile_commands
#     --output ${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/compile_commands.json
#     --build-dir ${CMAKE_CURRENT_BINARY_DIR}
#     --configuration $<CONFIG>
#     --parallel 4
#     COMMENT "Generating ${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/compile_commands.json")