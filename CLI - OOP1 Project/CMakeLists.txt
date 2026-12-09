cmake_minimum_required(VERSION 3.16)
project(cli LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(.)

add_executable(cli
    CLI.cpp
    CLI.h
    Command.cpp
    Command.h
    MyException.cpp
    MyException.h
    Reader.cpp
    Reader.h
    Tester.cpp
    Tester.h
    Tokenizer.cpp
    Tokenizer.h
    Utility.cpp
    Utility.h
    Writer.cpp
    Writer.h
    main.cpp
)