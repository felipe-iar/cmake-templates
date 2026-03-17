# Declare a CMake C project
project(Library VERSION 10)

# Enable IAR Compiler extensions
set(CMAKE_C_EXTENSIONS ON)

# Declare the "Library" static library
add_library(${PROJECT_NAME} STATIC)

target_include_directories(${PROJECT_NAME}
  PUBLIC
    # library/include is public for any targets linking against it
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  PRIVATE
    # version.h can only be consumed by Library itself
    ${CMAKE_CURRENT_BINARY_DIR}
)

# Specify target's sources
target_sources(${PROJECT_NAME} PRIVATE
  lib.c
  # Only used in the debug configuration
  $<$<CONFIG:Debug>:version-debug.c>
)

# Set target-specific compiler options
target_compile_options(${PROJECT_NAME} PUBLIC
  --dlib_config=full
)

# Configure `version.h` using `version.h.in`
configure_file(version.h.in version.h)
