function(restlink_add_plugin name)
    set(options)
    set(oneValueArgs PLUGIN_CLASS_NAME PLUGIN_FILE WORKER_CLASS_NAME TEMPLATES_DIR)
    set(multiValueArgs)
    cmake_parse_arguments(ARG "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})

    if(NOT ARG_CLASS_NAME)
        set(ARG_CLASS_NAME "${name}")
    endif()

    if(NOT ARG_PLUGIN_FILE)
        set(ARG_PLUGIN_FILE "plugin")
    endif()

    if (NOT ARG_TEMPLATES_DIR)
        set(ARG_TEMPLATES_DIR ${RESTLINK_ROOT}/share/templates)
    endif()

    if (NOT ARG_WORKER_CLASS_NAME)
        set(ARG_WORKER_CLASS_NAME Worker)
    endif()

    # Resolve relative paths against CMAKE_CURRENT_SOURCE_DIR
    if(IS_ABSOLUTE "${ARG_PLUGIN_FILE}")
        set(PLUGIN_FILE "${ARG_PLUGIN_FILE}")
    else()
        set(PLUGIN_FILE "${CMAKE_CURRENT_SOURCE_DIR}/${ARG_PLUGIN_FILE}")
    endif()

    # Append .h only when no file extension is present
    get_filename_component(PLUGIN_EXT "${PLUGIN_FILE}" EXT)
    if(PLUGIN_EXT STREQUAL "")
        string(APPEND PLUGIN_FILE ".cpp")
    endif()

    # Get plugin class name
    set(PLUGIN_CLASS_NAME ${ARG_CLASS_NAME})

    # Extract filename without directory or extension (e.g., plugin or myplugin)
    get_filename_component(PLUGIN_FILENAME_BASE "${PLUGIN_FILE}" NAME_WLE)

    # Get worker class name and header file
    set(WORKER_CLASS_NAME "${ARG_WORKER_CLASS_NAME}")

    # Lowercase and sanitize class name for the file base name (e.g., DownloadWorker -> downloadworker)
    string(TOLOWER "${WORKER_CLASS_NAME}" _worker_lower)
    string(REGEX REPLACE "[^a-z0-9_]" "_" WORKER_FILENAME_BASE "${_worker_lower}")

    set(WORKER_HEADER_FILE "${WORKER_FILENAME_BASE}.h")

    # Build a valid C/C++ header guard from the header file base name (e.g., DOWNLOADWORKER_H)
    string(TOUPPER "${WORKER_FILENAME_BASE}_H" WORKER_FILE_GUARD)

    set(GENERATED_FILES)
    macro(configure_new_file template target)
        if (IS_ABSOLUTE ${target})
            set(file ${target})
        else()
            set(file ${CMAKE_CURRENT_SOURCE_DIR}/${target})
        endif()

        if (NOT EXISTS ${file})
            configure_file(${ARG_TEMPLATES_DIR}/${template} ${file} @ONLY)
        endif()

        list(APPEND GENERATED_FILES ${target})
    endmacro()

    # Writing plugin source and worker header and source
    configure_new_file("plugintemplate.cpp" "${PLUGIN_FILE}")
    configure_new_file("workertemplate.h" "${WORKER_FILENAME_BASE}.h")
    configure_new_file("workertemplate.cpp" "${WORKER_FILENAME_BASE}.cpp")

    qt_add_plugin(
        "${name}"
        CLASS_NAME "${ARG_CLASS_NAME}"
        OUTPUT_TARGETS TARGETS
        ${GENERATED_FILES} ${ARG_UNPARSED_ARGUMENTS}
    )

    target_link_libraries("${name}" PRIVATE RestLink::RestLink)
endfunction()
