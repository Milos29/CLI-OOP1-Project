#include "CLI.h"
#include "Command.h"
#include "MyException.h"
#include "Parser.h"

#include <iostream>
#include <memory>
#include <vector>

std::string CLI::readLine() const {
    std::string line;
    char c;

    while (true) {
        if (!std::cin.get(c) || c == '\n' || c == 26) {
            std::cin.clear();
            break;
        }

        if (line.size() < static_cast<size_t>(MAX_LINE_LENGTH))
            line += c;
    }

    return line;
}

CLI& CLI::getInstance() {
    static CLI cli;
    return cli;
}

void CLI::setReadyPrompt(const std::string& readyPrompt) {
    this->readyPrompt = readyPrompt;
}

void CLI::run() const {
    while (true) {
        std::cout << readyPrompt << " ";

        std::string commandText = readLine();
        if (commandText == "exit")
            break;

        runOneCommand(commandText);
    }
}

std::string CLI::executeCommandLine(const std::string& commandText) const {
    if (commandText == "exit")
        return "";

    std::string errors;

    try {
        std::vector<ParsedCommand> parsed = Parser::parse(commandText);
        std::vector<std::unique_ptr<Command>> commands;
        commands.reserve(parsed.size());

        for (size_t i = 0; i < parsed.size(); i++)
            commands.push_back(Command::createCommand(parsed[i], i != 0, i != parsed.size() - 1));

        std::string pipeBuffer;
        for (size_t i = 0; i < commands.size(); i++)
            pipeBuffer = commands[i]->run(pipeBuffer, i != 0);
    }
    catch (const MyException& e) {
        errors += e.what();
        errors.push_back('\n');
    }
    catch (...) {
        errors += "Unknown error.\n";
    }

    return errors;
}

void CLI::runOneCommand(const std::string& commandText) const {
    std::string errors = executeCommandLine(commandText);
    if (!errors.empty())
        std::cout << errors;
}

std::string CLI::runOneCommandAndGetErrors(const std::string& commandText) const {
    return executeCommandLine(commandText);
}