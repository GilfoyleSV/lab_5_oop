cmake_minimum_required(VERSION 3.14)
project(PmrContainerProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Подключаем директорию include
include_directories(include)

# Создаем библиотеку для Memory Resource (чтобы переиспользовать в тестах и main)
add_library(core_lib src/FixedBlockResource.cpp)

# Основное приложение
add_executable(demo_app src/main.cpp)
target_link_libraries(demo_app core_lib)

# --- Google Test ---
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(unit_tests tests/test.cpp)
target_link_libraries(unit_tests core_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(unit_tests)