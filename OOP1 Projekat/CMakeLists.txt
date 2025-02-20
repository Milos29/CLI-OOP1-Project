cmake_minimum_required(VERSION 3.29)
project(cli)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(cli
    Assertions.h
    CLI.cpp
    CLI.h
    Command.cpp
    Command.h
    MyException.cpp
    MyException.h
    Parser.cpp
    Parser.h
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
    main.cpp)