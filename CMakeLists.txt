cmake_minimum_required(VERSION 4.0)
project(1945 LANGUAGES C)

# --------------------------------
# GAME
# --------------------------------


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

add_custom_command(
    TARGET 1945 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    ${CMAKE_SOURCE_DIR}/lib/raylib.dll $<TARGET_FILE_DIR:1945>
)

# --------------------------------
# TESTING
# --------------------------------

enable_testing()

# Collect source files, excluding main.c
file(GLOB_RECURSE TEST_GAME_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.c"
)

list(FILTER TEST_GAME_SOURCES EXCLUDE REGEX ".*/main\\.c$")

# Collect test files
file(GLOB TEST_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/Testing/*.c"
)

add_executable(1945_tests
    ${TEST_GAME_SOURCES}
    ${TEST_SOURCES}
)

target_include_directories(1945_tests PRIVATE
    "${CMAKE_SOURCE_DIR}/include"
    "${CMAKE_SOURCE_DIR}/Testing"
)

target_link_directories(1945_tests PRIVATE lib)
target_link_libraries(1945_tests PRIVATE raylibdll)

# Copy raylib DLL for tests
add_custom_command(
    TARGET 1945_tests POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    ${CMAKE_SOURCE_DIR}/lib/raylib.dll $<TARGET_FILE_DIR:1945_tests>
)

add_test(NAME unit COMMAND 1945_tests)


