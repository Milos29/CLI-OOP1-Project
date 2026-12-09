#include "Reader.h"
#include "MyException.h"

#include <fstream>
#include <iostream>
#include <sstream>

std::unique_ptr<Reader> Reader::createFromParsed(const ParsedCommand& cmd, size_t argIndex) {
    if (cmd.hasInputRedirection()) {
        std::ifstream file(cmd.inputFile);
        if (!file.is_open())
            throw FileNotFoundException(cmd.inputFile);

        return std::make_unique<FileReader>(cmd.inputFile);
    }

    if (argIndex < cmd.args.size()) {
        const Token& tok = cmd.args[argIndex];
        if (tok.type == Token::Type::Literal)
            return std::make_unique<StringReader>(tok.value);

        std::ifstream file(tok.value);
        if (!file.is_open())
            throw FileNotFoundException(tok.value);

        return std::make_unique<FileReader>(tok.value);
    }

    return std::make_unique<ConsoleReader>();
}

std::string ConsoleReader::readInput() const {
    std::string input;
    char c;

    while (std::cin.get(c)) {
        if (c == 26) {
            std::cin.clear();
            break;
        }
        input += c;
    }

    if (std::cin.eof())
        std::cin.clear();

    return input;
}

FileReader::FileReader(std::string fileName) : fileName(std::move(fileName)) {}

std::string FileReader::readInput() const {
    std::ifstream file(fileName);
    if (!file.is_open())
        throw FileNotFoundException(fileName);

    std::ostringstream oss;
    oss << file.rdbuf();
    return oss.str();
}

StringReader::StringReader(std::string input) : input(std::move(input)) {}

std::string StringReader::readInput() const {
    return input;
}