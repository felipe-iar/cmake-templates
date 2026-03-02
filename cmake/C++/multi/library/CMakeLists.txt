# Prevents CMake from prepending `lib` to libraries
set(CMAKE_STATIC_LIBRARY_PREFIX "")

# Declare a CMake C++ project
project(library LANGUAGES CXX VERSION 8)

# Add static library
add_library(${PROJECT_NAME} STATIC)

target_sources(${PROJECT_NAME} PRIVATE
  # Only for debug configuration types
  $<$<CONFIG:Debug>:version-debug.cpp>
)

target_compile_options(${PROJECT_NAME} PRIVATE
  $<$<COMPILE_LANGUAGE:CXX>:--libc++ --no_exceptions --no_rtti -e>
)

# Expose the library's header directory for any targets
target_include_directories(${PROJECT_NAME} PUBLIC 
  include
  # For `version.h.in`
  ${CMAKE_CURRENT_BINARY_DIR}
)

#Configure version
configure_file(version.h.in version.h)

