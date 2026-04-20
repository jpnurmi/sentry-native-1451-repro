cmake_minimum_required(VERSION 3.20)
project(sentry-native-1451-repro LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

option(BUILD_SHARED_LIBS "Build SDL, PhysFS, and Sentry as shared libraries" OFF)

add_executable(${PROJECT_NAME} main.cpp)

# SDL
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
if(BUILD_SHARED_LIBS)
    set(SDL_SHARED ON  CACHE BOOL "" FORCE)
    set(SDL_STATIC OFF CACHE BOOL "" FORCE)
    add_subdirectory(SDL EXCLUDE_FROM_ALL)
    target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3-shared)
else()
    set(SDL_SHARED OFF CACHE BOOL "" FORCE)
    set(SDL_STATIC ON  CACHE BOOL "" FORCE)
    add_subdirectory(SDL EXCLUDE_FROM_ALL)
    target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3-static)
endif()

# PhysFS
set(PHYSFS_BUILD_TEST OFF CACHE BOOL "" FORCE)
set(PHYSFS_BUILD_DOCS OFF CACHE BOOL "" FORCE)
if(BUILD_SHARED_LIBS)
    set(PHYSFS_BUILD_SHARED ON  CACHE BOOL "" FORCE)
    set(PHYSFS_BUILD_STATIC OFF CACHE BOOL "" FORCE)
    add_subdirectory(physfs EXCLUDE_FROM_ALL)
    target_link_libraries(${PROJECT_NAME} PRIVATE physfs)
else()
    set(PHYSFS_BUILD_SHARED OFF CACHE BOOL "" FORCE)
    set(PHYSFS_BUILD_STATIC ON  CACHE BOOL "" FORCE)
    add_subdirectory(physfs EXCLUDE_FROM_ALL)
    target_link_libraries(${PROJECT_NAME} PRIVATE physfs-static)
endif()

# Sentry
set(SENTRY_BACKEND        "crashpad" CACHE STRING "" FORCE)
set(SENTRY_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(SENTRY_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
if(BUILD_SHARED_LIBS)
    set(SENTRY_BUILD_SHARED_LIBS ON  CACHE BOOL "" FORCE)
else()
    set(SENTRY_BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
endif()
add_subdirectory(sentry-native EXCLUDE_FROM_ALL)
target_link_libraries(${PROJECT_NAME} PRIVATE sentry)
