# This IDE supports CMake 3.31 or later
cmake_minimum_required(VERSION 3.31)

# This project only works with Ninja Multi-Config
if(NOT "${CMAKE_GENERATOR}" STREQUAL "Ninja Multi-Config")
  message(FATAL_ERROR "This project only works with the Ninja Multi-Config generator")
endif()

# Set CMake for cross-compiling
set(CMAKE_SYSTEM_NAME Generic)

# Enable all CMake configuration types
set(CMAKE_CONFIGURATION_TYPES Debug)

# Declare a CMake Assembly project
project(SingleTarget LANGUAGES ASM)

# Get the TOOLKIT_DIR path
if(DEFINED ENV{ASM})
  get_filename_component(BIN_DIR $ENV{ASM} DIRECTORY)
else()
  get_filename_component(BIN_DIR ${CMAKE_ASM_COMPILER} DIRECTORY)
endif()
get_filename_component(TOOLKIT_DIR ${BIN_DIR} PATH)
unset(BIN_DIR)

if("${CMAKE_ASM${ASM_DIALECT}_COMPILER_ARCHITECTURE_ID}" STREQUAL "ARM")
  add_executable(${PROJECT_NAME} asm-cm.s)
elseif("${CMAKE_ASM${ASM_DIALECT}_COMPILER_ARCHITECTURE_ID}" MATCHES "RISCV|RISC-V")
  add_executable(${PROJECT_NAME} asm-rv32.s)
  target_link_options(${PROJECT_NAME} PRIVATE
    --core RV32I
  )
elseif("${CMAKE_ASM${ASM_DIALECT}_COMPILER_ARCHITECTURE_ID}" STREQUAL "RL78")
  add_executable(${PROJECT_NAME} asm-rl.s)
elseif("${CMAKE_ASM${ASM_DIALECT}_COMPILER_ARCHITECTURE_ID}" STREQUAL "RX")
  add_executable(${PROJECT_NAME} asm-rx.s)
elseif("${CMAKE_ASM${ASM_DIALECT}_COMPILER_ARCHITECTURE_ID}" STREQUAL "RH850")
  add_executable(${PROJECT_NAME} asm-rh850.s)
endif()

target_link_options(${PROJECT_NAME} PRIVATE
  --map ${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/$<TARGET_PROPERTY:NAME>.map
  --no_library_search
  --no_entry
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

if("${CMAKE_ASM${ASM_DIALECT}_COMPILER_ARCHITECTURE_ID}" MATCHES "ARM|RISCV|RISC-V")
  add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_IAR_ELFTOOL} --silent
    --bin $<CONFIG>/$<TARGET_PROPERTY:NAME>.elf
    $<CONFIG>/$<TARGET_PROPERTY:NAME>.bin
  )
endif()
