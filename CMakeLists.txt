cmake_minimum_required(VERSION 3.11)
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
project(terminulator VERSION 0.1)


if (NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

find_package(X11 REQUIRED)

message(STATUS "X11_FOUND = ${X11_FOUND}")
message(STATUS "X11_INCLUDE_DIR = ${X11_INCLUDE_DIR}")
message(STATUS "X11_LIBRARIES = ${X11_LIBRARIES}")

include_directories(${X11_INCLUDE_DIR})

link_directories(${X11_LIBRARIES})

file(GLOB_RECURSE SRC_FILES src/*.c)
file(GLOB_RECURSE HEADER_FILES src/*.h)
add_executable(terminulator ${SRC_FILES} ${HEADER_FILES})

target_compile_options(terminulator PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Werror
    )

target_link_libraries(terminulator ${X11_LIBRARIES})

include(FetchContent)

# Declare our target. We want the lastest stable version, not the master.
# Also specify GIT_SHALLOW to avoid cloning branch we don't care about
FetchContent_Declare(
  cmocka
  GIT_REPOSITORY https://git.cryptomilk.org/projects/cmocka.git
  GIT_TAG        cmocka-1.1.5
  GIT_SHALLOW    1
)

# We want to link to cmocka-static, so we need to set this option before calling the FetchContent_MakeAvailable
# We also don't care about example and tests
set(WITH_STATIC_LIB ON CACHE BOOL "CMocka: Build with a static library" FORCE)
set(WITH_CMOCKERY_SUPPORT OFF CACHE BOOL "CMocka: Install a cmockery header" FORCE)
set(WITH_EXAMPLES OFF CACHE BOOL "CMocka: Build examples" FORCE)
set(UNIT_TESTING OFF CACHE BOOL "CMocka: Build with unit testing" FORCE)
set(PICKY_DEVELOPER OFF CACHE BOOL "CMocka: Build with picky developer flags" FORCE)

# Download cmocka, and execute its cmakelists.txt
FetchContent_MakeAvailable(cmocka)

include(CTest)

if(BUILD_TESTING)
    file(GLOB_RECURSE TEST_FILES tests/*.c)
    file(GLOB_RECURSE SRC_FILES src/*.c)

    set(LIB_FILES ${SRC_FILES})
    list(FILTER LIB_FILES EXCLUDE REGEX ".*/main\\.c$")

    add_executable(terminulator_tests
      ${TEST_FILES}
      ${LIB_FILES}
    )

    target_link_libraries(terminulator_tests
        PRIVATE
        cmocka-static
        ${X11_LIBRARIES}
    )

    target_compile_options(terminulator_tests PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Werror
    )

    add_test(
        NAME terminulator_tests
        COMMAND terminulator_tests
    )
endif()

target_link_libraries(terminulator_tests PRIVATE cmocka-static)
