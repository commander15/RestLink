qt_add_library(RestLink)

set_target_properties(RestLink PROPERTIES
    OUTPUT_NAME RestLink
    VERSION     ${RestLink_VERSION}
)

target_include_directories(RestLink
    PUBLIC
        $<INSTALL_INTERFACE:include>
        $<INSTALL_INTERFACE:include/RestLink>
)

target_compile_definitions(RestLink
    PUBLIC
        RESTLINK_LIB
        $<IF:$<BOOL:${BUILD_SHARED_LIBS}>,RESTLINK_SHARED,RESTLINK_STATIC>
    PRIVATE
        RESTLINK_BUILD
)

target_link_libraries(RestLink
    PUBLIC
        Qt::Core Qt::Network
    PRIVATE
        ZLIB::ZLIB
)

if (ZLIB_FOUND)
    target_link_libraries(RestLink PRIVATE ZLIB::ZLIB)
    target_compile_definitions(RestLink PRIVATE ZLIB_LIB)
endif()

if (zstd_FOUND)
    target_link_libraries(RestLink PRIVATE zstd::libzstd)
    target_compile_definitions(RestLink PRIVATE ZSTD_LIB)
endif()

configure_file(core/config.h.in ${CMAKE_CURRENT_SOURCE_DIR}/core/config.h @ONLY)

target_headers(RestLink
    PUBLIC
        restlink.h
)

add_subdirectory(core)
add_subdirectory(utils)
add_subdirectory(network)
add_subdirectory(plugin)
add_subdirectory(server)

install(TARGETS RestLink
    EXPORT RestLinkTargets
    ARCHIVE        DESTINATION ${QT_DEPLOY_LIB_DIR}
    LIBRARY        DESTINATION ${QT_DEPLOY_LIB_DIR}
    RUNTIME        DESTINATION ${QT_DEPLOY_BIN_DIR}
    PUBLIC_HEADER  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/RestLink
    #PRIVATE_HEADER DESTINATION include/RestLink/private
)

generate_target_headers(RestLink FOLDER RestLink)
