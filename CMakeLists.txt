# Structure based on cmake-examples/02-sub-projects
# used under The MIT License (MIT)
# Copyright (c) 2015 Thom Troy <https://hopstorawpointers.blogspot.com/>
# (https://github.com/ttroy50/cmake-examples)

project(librelog VERSION 0.0.4)
set(PROJECT_VERSION_TAG "dev")


### Library: 'librelog'

add_library(${PROJECT_NAME} STATIC)

# Disable prefix so that artifact is not "liblibrelog.a"
set_target_properties(${PROJECT_NAME} PROPERTIES PREFIX "")

target_include_directories(${PROJECT_NAME}
	PUBLIC
		${PROJECT_SOURCE_DIR}/include
)

target_compile_options(${PROJECT_NAME}
	PRIVATE
		-Wall
		-Wcast-align
		-Wextra
		-Wfloat-equal
		-Wformat-nonliteral
		-Wformat-security
		-Wformat=2
		-Winit-self
		-Wmissing-declarations
		-Wmissing-format-attribute
		-Wmissing-include-dirs
		-Wmissing-noreturn
		-Wpointer-arith
		-Wshadow
		-Wswitch-default
		-Wwrite-strings
		-Werror
		-pedantic
		-fPIC
		-Wno-error=unknown-pragmas
)

target_sources(${PROJECT_NAME}
	PRIVATE
		src/ast/ast.cpp
		src/ast/visitor/ast_link_visitor.cpp
		src/ast/visitor/ast_name_resolution_visitor.cpp
		src/ast/visitor/ast_print_visitor.cpp
		src/ast/visitor/ast_scope_identification_visitor.cpp
		src/ast/visitor/ast_scope_propagation_visitor.cpp
		src/scope/scope.cpp
		src/scope/visitor/scope_link_visitor.cpp
		src/scope/visitor/scope_print_visitor.cpp
		src/scope/visitor/scope_table_link_visitor.cpp
		src/symbol/symbol.cpp
		src/location_reference.cpp
)

target_link_libraries(${PROJECT_NAME}
	PUBLIC
		m # Math lib
)


### Versioning

set(PROJECT_VERSION_STRING "${PROJECT_VERSION}")
if(PROJECT_VERSION_TAG)
	set(PROJECT_VERSION_STRING "${PROJECT_VERSION_STRING}-${PROJECT_VERSION_TAG}")
endif()

set(PROJECT_GIT_HASH "unknown")
set(PROJECT_GIT_BRANCH "unknown")
find_package(Git QUIET)
if(GIT_FOUND)
    execute_process(
        COMMAND "${GIT_EXECUTABLE}" rev-parse --short HEAD
        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
        OUTPUT_VARIABLE PROJECT_GIT_HASH
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
    )

    execute_process(
        COMMAND "${GIT_EXECUTABLE}" rev-parse --abbrev-ref HEAD
        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
        OUTPUT_VARIABLE PROJECT_GIT_BRANCH
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
    )
endif()

configure_file(
	${PROJECT_SOURCE_DIR}/include/librelog/version.h.in
	${PROJECT_SOURCE_DIR}/include/librelog/version.h
	@ONLY
)
