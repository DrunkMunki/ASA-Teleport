cmake_minimum_required(VERSION 3.22)
project(AsaTeleport LANGUAGES CXX)

if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "AsaTeleport requires MSVC x64.")
endif()

set(CMAKE_CXX_STANDARD 20)
set(ASA_PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/.deps/AsaApi/AsaApi/Core/Public")
# UnrealString.h includes fmt/format.h after loading spdlog's bundled fmt.
# Use that same header for both paths to avoid mixing fmt versions.
file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/include/fmt/format.h"
    CONTENT "#include <Logger/spdlog/fmt/bundled/format.h>\n")
add_library(AsaTeleport SHARED src/AsaTeleport.cpp)
target_include_directories(AsaTeleport SYSTEM PRIVATE
    "${CMAKE_CURRENT_BINARY_DIR}/include"
    "${ASA_PUBLIC}" "${ASA_PUBLIC}/API" "${ASA_PUBLIC}/API/ARK"
    "${ASA_PUBLIC}/API/UE" "${ASA_PUBLIC}/Logger")
target_compile_options(AsaTeleport PRIVATE /bigobj /utf-8 /permissive- /external:W0)
target_compile_definitions(AsaTeleport PRIVATE _DISABLE_CONSTEXPR_MUTEX_CONSTRUCTOR NOMINMAX UNICODE _UNICODE)
target_link_libraries(AsaTeleport PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/.deps/Lib/AsaApi.lib")

enable_testing()
add_executable(ConfigTests tests/ConfigTests.cpp)
target_include_directories(ConfigTests PRIVATE src "${ASA_PUBLIC}")
add_test(NAME ConfigTests COMMAND ConfigTests "${CMAKE_CURRENT_SOURCE_DIR}/AsaTeleport/config.json")

install(TARGETS AsaTeleport RUNTIME DESTINATION AsaTeleport)
install(FILES AsaTeleport/config.json AsaTeleport/PluginInfo.json DESTINATION AsaTeleport)
