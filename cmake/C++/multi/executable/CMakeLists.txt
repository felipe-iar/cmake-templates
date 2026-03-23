# Declare a CMake project
project(Executable)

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

# Link Executable against Library
target_link_libraries(${PROJECT_NAME} Library)
