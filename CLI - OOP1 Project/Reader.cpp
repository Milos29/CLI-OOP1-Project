#include "Reader.h"
#include "MyException.h"
#include "CLI.h"


#include<fstream>
#include <iostream>
#include <sstream>


Reader::Reader() {}

Reader::~Reader() {}

std::shared_ptr<Reader> Reader::createReader(std::string inputStream, bool isPipeReader)
{
    if (isPipeReader)
        return std::make_shared<PipeReader>();

    if (inputStream == "")
        return std::make_shared<ConsoleReader>();

    if (inputStream[0] == '\"')
        return std::make_shared<StringReader>(inputStream);

    if (inputStream[0] == '<')
        inputStream = inputStream.substr(1);

    std::ifstream file(inputStream);
    if (!file.is_open())
        throw FileNotFoundException(inputStream);
    file.close();

    return std::make_shared<FileReader>(inputStream);
}


ConsoleReader::ConsoleReader() {}

std::string ConsoleReader::readInput() const
{
    std::string input;
    char c;

    while (std::cin.get(c)) {
        if (std::cin.eof()||c == 26) 
        { 
            std::cin.clear();
            break;
        }
        input += c;
    }

    return input;
}


FileReader::FileReader(std::string fileName):fileName(fileName) {}

std::string FileReader::readInput() const
{
    std::fstream file(fileName);
    if (!file.is_open())
        throw FileNotFoundException(fileName);

    std::ostringstream outputStringStream;
    outputStringStream << file.rdbuf();
    file.close();

    return outputStringStream.str();
}


StringReader::StringReader(std::string input):input(input) {}

std::string StringReader::readInput() const
{
    return input.substr(1, input.size() - 2);
}


PipeReader::PipeReader() {}

std::string PipeReader::readInput() const
{
    return CLI::getInstance().getPipeIO();
}
