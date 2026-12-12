cmake_minimum_required(VERSION 3.24)
project(minuteur VERSION 1.0.0 LANGUAGES CXX)

include(FetchContent)
find_package(Threads REQUIRED)

FetchContent_Declare(ftxui
    URL https://codeload.github.com/ArthurSonzogni/FTXUI/tar.gz/refs/tags/v7.0.3
    URL_HASH SHA256=e7c62ffe19009759821b4f0f8df7f2a6fb83784c3a9f1477d81f56d3ee723c88
)
FetchContent_MakeAvailable(ftxui)

add_executable(minuteur
    src/config.cpp
    src/display.cpp
    src/language.cpp
    src/main.cpp
    src/theme.cpp
    src/timer.cpp
)
target_compile_features(minuteur PRIVATE cxx_std_20)
set_target_properties(minuteur PROPERTIES CXX_EXTENSIONS OFF)
target_link_libraries(minuteur PRIVATE ftxui::component Threads::Threads)

if(MSVC)
    target_compile_options(minuteur PRIVATE /W4 /utf-8)
else()
    target_compile_options(minuteur PRIVATE -Wall -Wextra -Wpedantic)
endif()
