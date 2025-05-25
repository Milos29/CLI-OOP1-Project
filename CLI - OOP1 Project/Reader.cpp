#include "Reader.h"
#include "MyException.h"
#include "CLI.h"


#include<fstream>
#include <iostream>
#include <sstream>


Reader::Reader() {}

Reader::~Reader() {}

Reader* Reader::createReader(std::string inputStream, bool isPipeReader)
{
    if (isPipeReader)
        return new PipeReader();

    if (inputStream == "")
        return new ConsoleReader();

    if (inputStream[0] == '\"')
        return new StringReader(inputStream);

    if (inputStream[0] == '<')
        inputStream = inputStream.substr(1);

    std::ifstream file(inputStream);
    if (!file.is_open())
        throw FileNotFoundException(inputStream);
    file.close();

    return new FileReader(inputStream);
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
