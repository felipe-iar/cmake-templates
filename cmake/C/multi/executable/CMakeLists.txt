# Declare a CMake C project
project(Executable)

# Enable IAR Compiler extensions (-e)
set(CMAKE_C_EXTENSIONS ON)

# Add an executable target
add_executable(${PROJECT_NAME})

# Specify target's sources
target_sources(${PROJECT_NAME} PRIVATE
  main.c
)

# Set target-specific compiler options
target_compile_options(${PROJECT_NAME} PRIVATE
  --dlib_config=full
)

# Set linker options for the executable target
target_link_options(${PROJECT_NAME} PRIVATE
  $<$<CONFIG:Debug>:${IAR_RT_LLIO_${CMAKE_C_COMPILER_ARCHITECTURE_ID}}>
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
