# Declare a CMake C++ project
project(executable LANGUAGES CXX)

add_executable(${PROJECT_NAME} main.cpp)

target_compile_options(${PROJECT_NAME} PRIVATE
  $<$<COMPILE_LANGUAGE:CXX>:--libc++ --no_exceptions --no_rtti -e>
)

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

if("${CMAKE_C_COMPILER_ARCHITECTURE_ID}" MATCHES "RISCV|RISC-V")
  # Override the default heap size.
  target_link_options(${PROJECT_NAME} PRIVATE
    --config_def HEAP_SIZE=8192)
endif()

if("${CMAKE_C_COMPILER_ARCHITECTURE_ID}" MATCHES "ARM|RISCV|RISC-V")
   target_link_options(${PROJECT_NAME} PRIVATE
   "$<$<CONFIG:Debug>:--semihosting>"
   )

 # Add bin format
 add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
 COMMAND ${CMAKE_IAR_ELFTOOL} --silent
   --bin $<CONFIG>/$<TARGET_PROPERTY:NAME>.elf
   $<CONFIG>/$<TARGET_PROPERTY:NAME>.bin
  )

elseif("${CMAKE_C_COMPILER_ARCHITECTURE_ID}" MATCHES "RX|RL78|RH850")
 target_link_options(${PROJECT_NAME} PRIVATE
   "$<$<CONFIG:Debug>:--debug_lib>"
 )
endif()

target_link_libraries(${PROJECT_NAME} library)