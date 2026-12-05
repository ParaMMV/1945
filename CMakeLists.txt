cmake_minimum_required(VERSION 4.0)
project(1945 LANGUAGES C)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.c"
)
add_executable(1945 ${SOURCES})

file(GLOB_RECURSE INCLUDE_DIRS
    "${CMAKE_SOURCE_DIR}/include/*"
)

target_include_directories(1945 PRIVATE
    "${CMAKE_SOURCE_DIR}/include"
    ${INCLUDE_DIRS}
)

target_link_directories(1945 PRIVATE lib)
target_link_libraries(1945 PRIVATE raylibdll)

add_custom_command(
    TARGET 1945 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    ${CMAKE_SOURCE_DIR}/lib/raylib.dll $<TARGET_FILE_DIR:1945>
    )

add_custom_command(
    TARGET 1945 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/resources $<TARGET_FILE_DIR:1945>/resources
    )

#WIN32, APPLE, UNIX

if(WIN32)
    message(STATUS "I'm on Windows!")
elseif(APPLE)
    message(STATUS "I'm on apple!")
endif()