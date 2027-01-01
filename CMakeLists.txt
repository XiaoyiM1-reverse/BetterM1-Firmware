cmake_minimum_required(VERSION 3.21)
project(BetterM1Firmware LANGUAGES C ASM)
if(NOT CMAKE_C_COMPILER MATCHES "arm-none-eabi")
  message(FATAL_ERROR "Use cmake --preset arm-local or arm-release")
endif()
if(DEFINED FW_PROFILE OR DEFINED FW_VERIFY_MODEL)
  message(FATAL_ERROR "Obsolete build tree. Configure the product in a fresh directory.")
endif()

add_library(firmware_core STATIC startup/reset.S app/boot.c app/main.c)
target_compile_options(firmware_core PRIVATE -Wall -Wextra -Werror)

# The board supplies the application and the final physical memory map together.
set(FW_BOARD_DIR "" CACHE PATH "Board integration directory with board.cmake and firmware.ld")
if(FW_BOARD_DIR)
  set(layout "${FW_BOARD_DIR}/firmware.ld")
  if(NOT EXISTS "${layout}" OR NOT EXISTS "${FW_BOARD_DIR}/board.cmake")
    message(FATAL_ERROR "Board integration requires firmware.ld and board.cmake")
  endif()
  add_executable(firmware)
  include("${FW_BOARD_DIR}/board.cmake")
  target_link_libraries(firmware PRIVATE firmware_core)
  target_compile_options(firmware PRIVATE -Wall -Wextra -Werror)
  set(reports "${CMAKE_CURRENT_SOURCE_DIR}/cmake/reports.cmake")
  set_target_properties(firmware PROPERTIES OUTPUT_NAME MAIN SUFFIX .ELF LINK_DEPENDS "${layout};${reports}")
  target_link_options(firmware PRIVATE -nostdlib -Wl,-u,_start,--gc-sections,--build-id=none
    "-Wl,-Map,${CMAKE_CURRENT_BINARY_DIR}/MAIN.map" "-T${layout}")
  add_custom_command(TARGET firmware POST_BUILD
    BYPRODUCTS MAIN.map MAIN.lst MAIN.sym MAIN.readelf.txt
    COMMAND "${CMAKE_COMMAND}" "-DOBJDUMP=${CMAKE_OBJDUMP}" "-DNM=${CMAKE_NM}"
            "-DREADELF=${CMAKE_READELF}" "-DELF=$<TARGET_FILE:firmware>" -P "${reports}"
    VERBATIM)
else()
  message(STATUS "Building firmware_core only; no board selected")
endif()
