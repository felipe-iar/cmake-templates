# This IDE supports CMake 3.31 or later
cmake_minimum_required(VERSION 3.31)

# Declare a CMake Assembly project
project(SingleTarget LANGUAGES ASM)

# Add an executable target
add_executable(${PROJECT_NAME})

# Specify target-specfic sources
target_sources(${PROJECT_NAME} PRIVATE
  asm-${CMAKE_ASM${ASM_DIALECT}_COMPILER_ARCHITECTURE_ID}.s
)

# Set linker options for the executable target
target_link_options(${PROJECT_NAME} PRIVATE
  --map $<TARGET_FILE_DIR:${PROJECT_NAME}>
)

# Use IAR ELF Tool to generate outputs in additional formats
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
  COMMAND ${CMAKE_IAR_ELFTOOL} --silent
    --ihex $<TARGET_FILE:${PROJECT_NAME}>
    $<TARGET_FILE_DIR:${PROJECT_NAME}>/${PROJECT_NAME}.hex
)
