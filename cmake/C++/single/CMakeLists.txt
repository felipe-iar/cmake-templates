# This IDE supports CMake 3.31 or later
cmake_minimum_required(VERSION 3.31)

# Declare a CMake C++ project
project(SingleTarget LANGUAGES CXX)

# Enable IAR Compiler extensions (-e)
set(CMAKE_CXX_EXTENSIONS ON)

# Add an executable target
add_executable(${PROJECT_NAME})

# Specify target's sources
target_sources(${PROJECT_NAME} PRIVATE
  main.cpp
)

# Set target-specific compiler options
target_compile_options(${PROJECT_NAME} PRIVATE
  $<$<COMPILE_LANGUAGE:CXX>:--libc++ --no_exceptions --no_rtti>
)

# Set linker options for the executable target
target_link_options(${PROJECT_NAME} PRIVATE
  $<$<COMPILE_LANGUAGE:CXX>:--vfe>
  $<$<CONFIG:Debug>:${IAR_RT_LLIO_${CMAKE_CXX_COMPILER_ARCHITECTURE_ID}}>
  --map $<TARGET_FILE_DIR:${PROJECT_NAME}>
)

# Use IAR ELF Tool to generate outputs in additional formats
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
  COMMAND ${CMAKE_IAR_ELFTOOL} --silent
    --ihex $<TARGET_FILE:${PROJECT_NAME}>
    $<TARGET_FILE_DIR:${PROJECT_NAME}>/${PROJECT_NAME}.hex
)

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
