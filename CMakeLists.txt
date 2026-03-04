cmake_minimum_required(VERSION 3.28.3)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
#set(CMAKE_CXX_FLAGS "-std=c++20 -Wall -Wextra -Werror")
set(CMAKE_CXX_FLAGS_DEBUG "-ggdb3")

project(nanotekspice)

add_library(core
    src/NanoTekSpice.cpp
    src/AComponent.cpp
    src/IComponent.cpp
    src/parser/Parser.cpp
    src/shell.cpp
    src/ComponentFactory.cpp
    src/Component/Not.cpp
    src/Component/Clock.cpp
    src/Component/Output.cpp
    src/Component/Input.cpp
    src/Component/True.cpp
    src/Component/False.cpp
    src/Component/And.cpp
    src/Component/Or.cpp
    src/Component/Xor.cpp
    src/Component/Nand.cpp
    src/Component/Nor.cpp
    src/Component/Logger.cpp
    src/Component/2716.cpp
    src/Component/4001.cpp
    src/Component/4008.cpp
    src/Component/4011.cpp
    src/Component/4013.cpp
    src/Component/4017.cpp
    src/Component/4030.cpp
    src/Component/4069.cpp
    src/Component/4071.cpp
    src/Component/4081.cpp
    src/Component/4512.cpp
    src/Component/4514.cpp
    src/Component/4801.cpp
    src/Component/4040.cpp
    src/Component/4094.cpp
)
target_include_directories(core PUBLIC include include/Component)

add_executable(${PROJECT_NAME} src/main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE core)

option(TESTS "Build tests" OFF)
if (TESTS)
    enable_testing()
    set(TEST_BUILD tests_nts_build)
    set(TEST_BIN tests_nts)
    include(FetchContent)
    FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
    )
    # For Windows: Prevent overriding the parent project's compiler/linker settings
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    add_executable(${TEST_BUILD} tests/test_nts.cpp)
    target_link_libraries(${TEST_BUILD} PRIVATE
        core
        gtest
        gtest_main
    )
    target_compile_options(${TEST_BUILD} PRIVATE --coverage -O0 -g)
    target_link_options(${TEST_BUILD} PRIVATE --coverage)
    add_test(NAME ${TEST_BIN} COMMAND ${TEST_BUILD})
endif()
