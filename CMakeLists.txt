cmake_minimum_required(VERSION 3.40 FATAL_ERROR)


set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


project(lexer
    VERSION 0.1.0
    DESCRIPTION "Standalone C++ Console Text Ui and support Framework."
    LANGUAGES CXX
)

set(SRC_PREFIX "${PROJECT_NAME}")

set(HEADERS
    ${SRC_PREFIX}/exports.h
    #${SRC_PREFIX}/components.h
    ${SRC_PREFIX}/default_tokens_table.h
    ${SRC_PREFIX}/token.h
    ${SRC_PREFIX}/lexer.h
    ${SRC_PREFIX}/lexical_colors.h

)


add_library(${PROJECT_NAME}

    #STATIC
    SHARED
    ${HEADERS}
    #${SRC_PREFIX}/components.cxx
    ${SRC_PREFIX}/token.cxx
    ${SRC_PREFIX}/lexer.cxx
    ${SRC_PREFIX}/lexical_colors.cxx
)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)

target_include_directories(${PROJECT_NAME} PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:include/${SRC_PREFIX}>
)

get_target_property(MY_INCLUDES ${PROJECT_NAME} INCLUDE_DIRECTORIES)
message(STATUS "Include directories for ${PROJECT_NAME}: ${MY_INCLUDES}")
message(STATUS "source dir: ${CMAKE_CURRENT_SOURCE_DIR}")

set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME ${PROJECT_NAME}
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
    PUBLIC_HEADER "${HEADERS}"
)



target_compile_definitions(${PROJECT_NAME} PUBLIC "${PROJECT_NAME}_DEBUG=$<CONFIG:Debug>")
include(GenerateExportHeader)
generate_export_header(${PROJECT_NAME} EXPORT_FILE_NAME "${PROJECT_NAME}_export")

IF (EXISTS "${CMAKE_CURRENT_BINARY_DIR}/compile_commands.json")
    EXECUTE_PROCESS(COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_CURRENT_BINARY_DIR}/compile_commands.json
    )
ENDIF ()


target_link_libraries(${PROJECT_NAME} ${CMAKE_DL_LIBS} sqlite3 sl) # and other system dependencies...

add_dependencies(${PROJECT_NAME} sl)

install(TARGETS ${PROJECT_NAME}
    EXPORT ${PROJECT_NAME}
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
    PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_PREFIX}/include/${PROJECT_NAME}
)




add_custom_target("uninstall_${PROJECT_NAME}" COMMENT "Uninstall installed files")
add_custom_command(
    TARGET "uninstall_${PROJECT_NAME}"
    POST_BUILD
    COMMENT "Uninstall ${PROJECT_NAME} files under include and lib"
    COMMAND rm -vrf ${CMAKE_INSTALL_PREFIX}/include/${PROJECT_NAME} ${CMAKE_INSTALL_PREFIX}/lib/lib${PROJECT_NAME}++* || echo "Nothing in install_manifest.txt to be uninstalled!"
)

add_subdirectory(libs/libsl)
add_subdirectory (playground)
