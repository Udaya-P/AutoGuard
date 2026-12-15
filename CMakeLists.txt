cmake_minimum_required(VERSION 3.16)

project(AutoGuard
    VERSION 0.1.0
    DESCRIPTION "Real-Time Automotive ECU Network & Safety Simulator"
    LANGUAGES C
)

# ---------------------------------------------------------------------------
# Language standard: strict C11 (no GNU extensions)
# ---------------------------------------------------------------------------
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Default to a Debug build so warnings and debug symbols are available.
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# ---------------------------------------------------------------------------
# Sources: add new .c files to this list as modules are introduced.
# ---------------------------------------------------------------------------
set(AUTOGUARD_SOURCES
    src/main.c
)

add_executable(autoguard ${AUTOGUARD_SOURCES})

# Headers are included as "common/config.h", "ecu/...", etc.
target_include_directories(autoguard PRIVATE ${PROJECT_SOURCE_DIR}/include)

# ---------------------------------------------------------------------------
# Compiler warnings (GCC and Clang, including Apple Clang)
# ---------------------------------------------------------------------------
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(autoguard PRIVATE -Wall -Wextra -Wpedantic)
endif()
