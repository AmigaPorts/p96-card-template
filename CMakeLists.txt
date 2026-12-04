# SPDX-License-Identifier: MPL-2.0
cmake_minimum_required(VERSION 3.14.0)
project(example.card LANGUAGES C VERSION 0.1)

set(CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")

include(CPM-init)
get_verstring(VERSTRING)

if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set(CMAKE_INSTALL_PREFIX "${CMAKE_SOURCE_DIR}/install" CACHE PATH "Install path" FORCE)
endif()

sfdc(sfd/rtg3d_lib.sfd)
target_include_directories(rtg3d INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")

add_executable(example.card
    src/main.c
    src/render.c
)
target_include_directories(example.card PRIVATE include/internal)
target_compile_definitions(example.card PRIVATE
    VERSION_STRING="${VERSTRING}"
    LIBRARY_VERSION=${PROJECT_VERSION_MAJOR}
    LIBRARY_REVISION=${PROJECT_VERSION_MINOR}
    LIBRARY_NAME="${PROJECT_NAME}"
)
target_compile_options(example.card PRIVATE -Os -m68040 -fomit-frame-pointer
    -ffreestanding -fno-builtin -fno-common -Wall -Wextra -Werror)
set_property(TARGET example.card APPEND PROPERTY LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/ldscript.lds")
target_link_options(example.card PRIVATE -m68020 -nostdlib -nostartfiles -s
    "-Wl,-T${CMAKE_CURRENT_SOURCE_DIR}/ldscript.lds"
    "-Wl,-Map,${CMAKE_CURRENT_BINARY_DIR}/example.card.map")
target_link_libraries(example.card PRIVATE rtg3d gcc)

check_rom(example.card example.card)

enable_testing()
add_test(NAME rtg3d_abi COMMAND "${CMAKE_COMMAND}"
    "-DRTG3D_PRAGMAS=${CMAKE_CURRENT_BINARY_DIR}/include/pragmas/rtg3d_pragmas.h"
    -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_abi.cmake")

install(FILES include/rtg3d/driver.h DESTINATION include/rtg3d)
install(DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/include/" DESTINATION include)
install(FILES sfd/rtg3d_lib.sfd DESTINATION sfd)
install(FILES README.md LICENSE DESTINATION .)
install(FILES docs/driver-interface.md DESTINATION docs)
