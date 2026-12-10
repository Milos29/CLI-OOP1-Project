#include "FileCommands.h"
#include "MyException.h"
#include "Utility.h"

#include <fstream>

TouchCmd::TouchCmd(std::string fileName)
    : Command(nullptr, nullptr), fileName(std::move(fileName)) {
}

std::string TouchCmd::execute(const std::string&) const {
    std::ofstream file(fileName);
    return "";
}

TruncateCmd::TruncateCmd(std::string fileName)
    : Command(nullptr, nullptr), fileName(std::move(fileName)) {
}

std::string TruncateCmd::execute(const std::string&) const {
    Utility::setFileText(fileName, "");
    return "";
}

RmCmd::RmCmd(std::string fileName)
    : Command(nullptr, nullptr), fileName(std::move(fileName)) {
}

std::string RmCmd::execute(const std::string&) const {
    if (Utility::deleteFile(fileName) != 0)
        throw FileCantBeDeletedException(fileName);

    return "";
}

std::unique_ptr<Command> createFileCommand(const ParsedCommand& cmd) {
    if (cmd.args.size() != 1 || cmd.args[0].type != Token::Type::Word ||
        cmd.hasInputRedirection() || cmd.hasOutputRedirection())
        throw InvalidArgumentException();

    const std::string& fileName = cmd.args[0].value;

    if (cmd.name == "touch") {
        if (Utility::fileExists(fileName))
            throw FileAlreadyExistsException(fileName);

        return std::make_unique<TouchCmd>(fileName);
    }

    if (!Utility::fileExists(fileName))
        throw FileNotFoundException(fileName);

    if (cmd.name == "truncate")
        return std::make_unique<TruncateCmd>(fileName);

    return std::make_unique<RmCmd>(fileName);
}