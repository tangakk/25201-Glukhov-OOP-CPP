project(tests)

include(FetchContent)
FetchContent_Declare(
        googletest
        # Specify the commit you depend on and update it regularly.
        URL https://github.com/google/googletest/archive/5376968f6948923e2411081fd9372e71a59d8e77.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(
        task-0_tests_run
        task-0/ParserTests.cpp
        task-0/StatisticsStorageTests.cpp
        ../task-0/Parser.cpp
        ../task-0/Parser.h
        ../task-0/StatisticsStorage.cpp
        ../task-0/StatisticsStorage.h)

target_link_libraries(
        task-0_tests_run
        gtest
        gtest_main)

add_executable(
        task-1_tests_run
        task-1/BitArrayTests.cpp
        ../task-1/BitArray.cpp
        ../task-1/BitArray.h
)

target_link_libraries(
        task-1_tests_run
        gtest
        gtest_main
)

add_executable(
        task-2_tests_run
        task-2/UniverseTests.cpp
        ../task-2/model/Universe.cpp
        ../task-2/model/Universe.h
)

target_link_libraries(
        task-2_tests_run
        gtest
        gtest_main
)

add_executable(
        task-4_tests_run
        task-4/CSVParserTests.cpp
        ../task-4/CSVParser.h
        ../task-4/CSVParser.tpp
        ../task-4/FileReader.cpp
        ../task-4/FileReader.h
)

target_link_libraries(
        task-4_tests_run
        gtest
        gtest_main
)
