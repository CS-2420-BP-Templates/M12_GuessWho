cmake_minimum_required(VERSION 4.3)
project(GuessWho)

set(CMAKE_CXX_STANDARD 20)

# Main program
add_executable(GuessWho
        main.cpp
        GuessWhoTree.cpp
)

# Unit tests
enable_testing()

add_executable(GuessWho_test
        tests/GuessWho_test.cpp
        GuessWhoTree.cpp
)
target_compile_definitions(GuessWho_test PRIVATE CATCH_CONFIG_NO_POSIX_SIGNALS)

target_include_directories(GuessWho_test PRIVATE
        ${CMAKE_SOURCE_DIR}/externals/catch2
)

add_test(NAME GuessWho_test COMMAND GuessWho_test)

set_tests_properties(GuessWho_test PROPERTIES
        WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}/tests"
)