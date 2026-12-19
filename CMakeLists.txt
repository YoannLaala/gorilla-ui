cmake_minimum_required(VERSION 3.23)
project(gorilla-ui LANGUAGES CXX)

include(FetchContent)
FetchContent_Declare(dear_imgui
    URL https://codeload.github.com/ocornut/imgui/tar.gz/6d910d5487d11ca567b61c7824b0c78c569d62f0
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(dear_imgui)

add_library(gorilla-ui
    src/overlay.cpp
    "${dear_imgui_SOURCE_DIR}/imgui.cpp"
    "${dear_imgui_SOURCE_DIR}/imgui_draw.cpp"
    "${dear_imgui_SOURCE_DIR}/imgui_tables.cpp"
    "${dear_imgui_SOURCE_DIR}/imgui_widgets.cpp"
)
target_compile_features(gorilla-ui PUBLIC cxx_std_20)
target_include_directories(gorilla-ui PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_include_directories(gorilla-ui SYSTEM PRIVATE "${dear_imgui_SOURCE_DIR}")

if(PROJECT_IS_TOP_LEVEL)
    enable_testing()
    set(TEST_TARGET unit-tests)
else()
    set(TEST_TARGET gorilla-ui-unit-tests)
endif()
add_executable(${TEST_TARGET} EXCLUDE_FROM_ALL tests/unit_tests.cpp)
target_link_libraries(${TEST_TARGET} PRIVATE gorilla-ui)
add_test(NAME ui.draw_data COMMAND ${TEST_TARGET} draw-data)
