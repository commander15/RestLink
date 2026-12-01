cmake_minimum_required(VERSION 3.30)

project(RestLink
    DESCRIPTION  "Powerfull Rest Client for Qt"
    VERSION      2.3.1
    LANGUAGES    CXX C
    HOMEPAGE_URL "commander15.github.io/RestLink-Docs"
)

option(RESTLINK_BUILD_CLI          "Build CLI tool"               ON)
option(RESTLINK_BUILD_QML          "Build QML Plugin"             ON)
option(RESTLINK_BUILD_TRANSLATIONS "Build RestLink translations"  ON)
option(RESTLINK_BUILD_DOCS         "Build RestLink documentation" ON)
option(RESTLINK_BUILD_TESTS        "Build RestLink tests"         OFF)
option(RESTLINK_BUILD_EXAMPLES     "Build RestLink Examples"      OFF)

option(RESTLINK_SUPPORT_COMPRESSION "Build RestLink with compression support" ON)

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

if (PROJECT_IS_TOP_LEVEL)

    if (RESTLINK_BUILD_DOC)
        add_subdirectory(doc)
    endif()

    if (RESTLINK_BUILD_TESTS)
        add_subdirectory(tests)
    endif()

    if (RESTLINK_BUILD_EXAMPLES)
        add_subdirectory(examples)
    endif()

    add_subdirectory(plugins)

    # Packaging
    set(CPACK_PACKAGE_VENDOR "Amadou Benjamain")

    set(CPACK_GENERATOR ZIP)
    if (LINUX)
        list(APPEND CPACK_GENERATOR TGZ)

        find_program(DPKG_DEB NAMES dpkg-deb)
        if (DPKG_DEB)
            set(CPACK_DEBIAN_PACKAGE_DEPENDS    "libssl3t64 (>= 3.0.13-0ubuntu3.6)")
            set(CPACK_DEBIAN_PACKAGE_MAINTAINER "Amadou Benjamain")
            list(APPEND CPACK_GENERATOR DEB)
        endif()
    endif()

    include(CPack)

    # CI/CD
    configure_file(
        .github/workflows/ci-cd.yml.in
        ${CMAKE_CURRENT_SOURCE_DIR}/.github/workflows/ci-cd.yml
        @ONLY
    )

endif()

install(FILES share/* DESTINATION share)