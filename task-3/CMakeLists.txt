project(task-0)

set(CMAKE_CXX_STANDARD 17)

add_executable(
        task-3
        WavReader.cpp
        WavWriter.cpp
        ../task-0/FileReader.cpp
        Converter.cpp
        ConfigParser.cpp
        main.cpp
)