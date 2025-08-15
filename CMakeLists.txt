cmake_minimum_required(VERSION 3.10)

project(forrest LANGUAGES CXX ASM_MASM)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_REQUIRED true)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(BUILD_SHARED_LIBS "Build shared libraries" ON)

# add_subdirectory(third_party/user_fiber)

if (MSVC)
include_directories(
    "D:/Program Files/Microsoft Visual Studio/2022/Enterprise/VC/Tools/MSVC/14.44.35207/include"
    "D:/Program Files/Microsoft Visual Studio/2022/Enterprise/VC/Tools/MSVC/14.44.35207/atlmfc/include"
    "F:/code/vcpkg/installed/x64-windows/include"
)
endif ()


if (MSVC)
#      add_compile_options(/W3 /WX)
else ()
    add_compile_options(-Wall -Werror)
endif ()

find_package(Spdlog CONFIG REQUIRED)
find_package(Boost CONFIG REQUIRED)
find_package(yaml-cpp CONFIG REQUIRED)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include/asm)

include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/utils.cmake)

add_library(forrest
        src/TestFunc.cc
        src/forrest_log.cc
        src/forrest/forrest.cc
        src/forrest/forrest_init.cc
        src/config.cc
        src/fiber.cc

        src/forrest_timer.cc
        src/forrest_scheduler.cc
        src/forrest_iom.cc
        src/forrest_thread.cc

        src/time_tools.cc
#
        src/asm/jump_x86_64_ms_pe_masm.asm
        src/asm/make_x86_64_ms_pe_masm.asm
)
force_redefine_file_macro_for_sources(forrest)

target_compile_definitions(forrest PRIVATE FORREST_EXPORTS)

target_link_libraries(forrest PUBLIC spdlog::spdlog Boost::boost)
target_link_libraries(forrest PUBLIC yaml-cpp::yaml-cpp)

target_include_directories(forrest PUBLIC include)

target_include_directories(forrest PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

add_executable(test main.cc)
force_redefine_file_macro_for_sources(test)
target_link_libraries(test  PRIVATE
        forrest
)