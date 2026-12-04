cmake_minimum_required(VERSION 3.24)
project(ScreenRec VERSION 0.1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
include(CTest)
find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets)
add_library(screenrec_core
    include/screenrec/ffmpeg_session.hpp
    include/screenrec/settings.hpp
    src/core/ffmpeg_session.cpp
    src/core/settings.cpp
)
target_include_directories(screenrec_core PUBLIC include)
target_link_libraries(screenrec_core PUBLIC Qt6::Widgets)
add_executable(ScreenRec
    include/screenrec/main_window.hpp
    src/main.cpp
    src/ui/main_window.cpp
)
target_include_directories(ScreenRec PRIVATE include)
target_link_libraries(ScreenRec PRIVATE screenrec_core Qt6::Widgets)
if(BUILD_TESTING)
    add_executable(screenrec_tests tests/cpp/core_tests.cpp)
    target_link_libraries(screenrec_tests PRIVATE screenrec_core Qt6::Widgets)
    add_test(NAME screenrec_core_tests COMMAND screenrec_tests)
endif()
install(TARGETS ScreenRec RUNTIME DESTINATION bin)
