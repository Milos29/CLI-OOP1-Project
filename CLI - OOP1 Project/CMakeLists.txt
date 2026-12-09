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
    FileCommands.cpp
    FileCommands.h
    MyException.cpp
    MyException.h
    Parser.cpp
    Parser.h
    Reader.cpp
    Reader.h
    SystemCommands.cpp
    SystemCommands.h
    Tester.cpp
    Tester.h
    TextCommands.cpp
    TextCommands.h
    Tokenizer.cpp
    Tokenizer.h
    Utility.cpp
    Utility.h
    Writer.cpp
    Writer.h
    main.cpp
)