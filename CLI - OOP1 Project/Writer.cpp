#include "Writer.h"
#include "MyException.h"
#include "Utility.h"

#include <fstream>
#include <iostream>

std::unique_ptr<Writer> Writer::createFromParsed(const ParsedCommand& cmd, bool isPipedOutput) {
    if (isPipedOutput)
        return nullptr;

    if (!cmd.hasOutputRedirection())
        return std::make_unique<ConsoleWriter>();

    if (cmd.appendOutput && !Utility::fileExists(cmd.outputFile))
        throw FileNotFoundException(cmd.outputFile);

    return std::make_unique<FileWriter>(cmd.outputFile, cmd.appendOutput);
}

FileWriter::FileWriter(std::string fileName, bool shouldAppend)
    : fileName(std::move(fileName)), shouldAppend(shouldAppend) {
}

void FileWriter::writeOutput(const std::string& output) const {
    std::ios_base::openmode mode = shouldAppend ? std::ios::app : std::ios::out;
    std::ofstream file(fileName, mode);
    file << output;
}

void ConsoleWriter::writeOutput(const std::string& output) const {
    std::cout << output << '\n';
}