#include "CLI.h"
#include "Command.h"
#include "MyException.h"
#include "Tokenizer.h"
#include "Utility.h"

#include <iostream>

std::string CLI::readLine() const {
    std::string line;
    char c;

    while (true) {
        if (!std::cin.get(c) || c == '\n' || c == 26) {
            std::cin.clear();
            break;
        }

        if (line.size() < MAX_LINE_LENGTH) {
            line += c;
        }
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

void CLI::setPipeIO(const std::string& input) {
    pipeIO = input;
}

std::string CLI::getPipeIO() const {
    return pipeIO;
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

    std::vector<Command*> commands;
    std::string errors;

    try {
        std::vector<std::vector<std::string>> tokens = Tokenizer::tokenize(commandText);
        std::vector<std::vector<Tokenizer::TokenType>> vvt = Tokenizer::checkSyntax(tokens);

        commands.resize(tokens.size(), nullptr);

        for (size_t i = 0; i < tokens.size(); i++)
            commands[i] = Command::createCommand(tokens[i], vvt[i], i != 0, i != tokens.size() - 1);

        for (size_t i = 0; i < commands.size(); i++)
            commands[i] ? commands[i]->proccessCommand() : throw std::exception();
    }
    catch (const MyException& e) {
        errors += e.what();
        errors.push_back('\n');
    }
    catch (...) {
        errors += "Unknown error.\n";
    }

    Utility::deleteCommands(commands);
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