cmake_minimum_required(VERSION 3.30)

project(RestLink
    DESCRIPTION "Powerfull Rest Client for Qt"
    VERSION     2.2.3
    LANGUAGES   CXX C
)

option(RESTLINK_BUILD_CLI           ON  "Build CLI tool")
option(RESTLINK_BUILD_QML           ON  "Build QML Plugin")
option(RESTLINK_BUILD_TRANSLATIONS  ON  "Build RestLink translations")
option(RESTLINK_BUILD_DOCS          ON  "Build RestLink documentation")
option(RESTLINK_BUILD_TESTS         OFF "Build RestLink tests")
option(RESTLINK_BUILD_EXAMPLES      OFF "Build RestLink Examples")

option(RESTLINK_SUPPORT_COMPRESSION ON  "Build RestLink with compression support")

set(RESTLINK_LOCALES en fr)

# CXX Standard
set(CXX_STANDARD 17)
set(CXX_STANDARD_REQUIRED TRUE)

# C Standard
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED TRUE)

# Output directories
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Dependencies
include(cmake/CoreDependencies.cmake)
if (RESTLINK_SUPPORT_COMPRESSION)
    include(cmake/CompressionDependencies.cmake)
endif()

# Utilities
include(cmake/Utils.cmake)

add_subdirectory(src)

if (RESTLINK_BUILD_DOCS)
    add_subdirectory(docs)
endif()

if (RESTLINK_BUILD_TESTS)
    add_subdirectory(tests)
endif()

if (RESTLINK_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

install(FILES share/* DESTINATION share)