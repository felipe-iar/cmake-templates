# This IDE supports CMake 3.31 or later
cmake_minimum_required(VERSION 3.31)

# This project only works with Ninja Multi-Config
if(NOT "${CMAKE_GENERATOR}" STREQUAL "Ninja Multi-Config")
  message(FATAL_ERROR "This project only works with the Ninja Multiconfig generator")
endif()

# Set CMake for cross-compiling
set(CMAKE_SYSTEM_NAME Generic)

# Enable all CMake configuration types
set(CMAKE_CONFIGURATION_TYPES Debug Release RelWithDebInfo MinSizeRel)

# Declare a CMake C++ project
project(SingleTarget LANGUAGES CXX)

# Get the TOOLKIT_DIR path
if(DEFINED ENV{CXX})
  get_filename_component(BIN_DIR $ENV{CXX} DIRECTORY)
else()
  get_filename_component(BIN_DIR ${CMAKE_CXX_COMPILER} DIRECTORY)
endif()
get_filename_component(TOOLKIT_DIR ${BIN_DIR} PATH)
unset(BIN_DIR)

# Add an executable target
add_executable(${PROJECT_NAME} main.cpp)

# Set the target's compiler options
target_compile_options(${PROJECT_NAME} PRIVATE
  $<$<COMPILE_LANGUAGE:CXX>:--libc++ --no_exceptions --no_rtti -e>
)

# Set the linker options
target_link_options(${PROJECT_NAME} PRIVATE
  --map ${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/$<TARGET_PROPERTY:NAME>.map
  --vfe
)

# Generate the binaries
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
  COMMAND ${CMAKE_IAR_ELFTOOL} --silent
    --srec $<CONFIG>/$<TARGET_PROPERTY:NAME>.elf
    $<CONFIG>/$<TARGET_PROPERTY:NAME>.srec
  COMMAND ${CMAKE_IAR_ELFTOOL} --silent
    --ihex $<CONFIG>/$<TARGET_PROPERTY:NAME>.elf
    $<CONFIG>/$<TARGET_PROPERTY:NAME>.hex
)

if("${CMAKE_C_COMPILER_ARCHITECTURE_ID}" MATCHES "ARM|RISCV|RISC-V")
  # Generate the binaries
  add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
  COMMAND ${CMAKE_IAR_ELFTOOL} --silent
    --bin $<CONFIG>/$<TARGET_PROPERTY:NAME>.elf
    $<CONFIG>/$<TARGET_PROPERTY:NAME>.bin
  )
endif()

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