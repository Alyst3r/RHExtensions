cmake_minimum_required(VERSION 3.25)

set(CMAKE_GENERATOR_PLATFORM Win32)

cmake_policy(SET CMP0048 NEW)

project(RHExtensions)

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_subdirectory(Patcher)
add_subdirectory(RHExtensions)

set(CLIENT_PATH "" CACHE PATH "Path to your Robin Hood: The Legend of Sherwood folder")

add_custom_target(
    copy_files ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
           "${CMAKE_BINARY_DIR}/bin/$<CONFIG>"
           "${CLIENT_PATH}"
	COMMAND ${CMAKE_COMMAND} -E copy_directory
           "${CMAKE_SOURCE_DIR}/RHExtensions/resources"
           "${CLIENT_PATH}"
)

if(NOT CLIENT_PATH STREQUAL "")
	add_dependencies(
	    copy_files
        Patcher
        Extension
    )
	message("Patcher.exe and Extension.dll will be written to ${CLIENT_PATH} on build.")
endif()
