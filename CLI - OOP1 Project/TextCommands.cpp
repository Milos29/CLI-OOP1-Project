#include "TextCommands.h"
#include "MyException.h"
#include "Utility.h"

#include <cctype>

namespace
{
    bool isInputArgToken(const Token& tok) {
        return tok.type == Token::Type::Word || tok.type == Token::Type::Literal;
    }

    std::unique_ptr<Reader> createInputReader(const ParsedCommand& cmd,
        bool hasPipeInput,
        size_t argIndex) {
        if (hasPipeInput)
            return nullptr;

        return Reader::createFromParsed(cmd, argIndex);
    }

    std::unique_ptr<Command> createEcho(const ParsedCommand& cmd, bool hasPipeInput, bool hasPipeOutput) {
        if (hasPipeInput) {
            if (!cmd.args.empty())
                throw InvalidArgumentException();
        }
        else if (cmd.args.size() > 1 ||
            (cmd.args.size() == 1 && (cmd.hasInputRedirection() || !isInputArgToken(cmd.args[0])))) {
            throw InvalidArgumentException();
        }

        return std::make_unique<EchoCmd>(
            createInputReader(cmd, hasPipeInput, 0),
            Writer::createFromParsed(cmd, hasPipeOutput));
    }

    std::unique_ptr<Command> createWc(const ParsedCommand& cmd, bool hasPipeInput, bool hasPipeOutput) {
        if (cmd.args.empty() || cmd.args[0].type != Token::Type::Parameter)
            throw InvalidArgumentException();

        const std::string& option = cmd.args[0].value;
        if (option != "-w" && option != "-c")
            throw InvalidArgumentException();

        if (hasPipeInput) {
            if (cmd.args.size() != 1)
                throw InvalidArgumentException();
        }
        else if (cmd.args.size() > 2 ||
            (cmd.args.size() == 2 && (cmd.hasInputRedirection() || !isInputArgToken(cmd.args[1])))) {
            throw InvalidArgumentException();
        }

        return std::make_unique<WcCmd>(
            createInputReader(cmd, hasPipeInput, 1),
            Writer::createFromParsed(cmd, hasPipeOutput),
            option);
    }

    std::unique_ptr<Command> createHead(const ParsedCommand& cmd, bool hasPipeInput, bool hasPipeOutput) {
        if (cmd.args.empty() || cmd.args[0].type != Token::Type::Parameter)
            throw InvalidArgumentException();

        const std::string& param = cmd.args[0].value;
        if (param.size() < 3 || param.size() > 6 || param[0] != '-' || param[1] != 'n' ||
            !Utility::isInteger(param.substr(2)))
            throw InvalidArgumentException();

        if (hasPipeInput) {
            if (cmd.args.size() != 1)
                throw InvalidArgumentException();
        }
        else if (cmd.args.size() > 2 ||
            (cmd.args.size() == 2 && (cmd.hasInputRedirection() || !isInputArgToken(cmd.args[1])))) {
            throw InvalidArgumentException();
        }

        return std::make_unique<HeadCmd>(
            createInputReader(cmd, hasPipeInput, 1),
            Writer::createFromParsed(cmd, hasPipeOutput),
            std::stoi(param.substr(2)));
    }

    std::unique_ptr<Command> createTr(const ParsedCommand& cmd, bool hasPipeInput, bool hasPipeOutput) {
        std::string what;
        std::string with;
        size_t inputArgIndex = 0;

        if (hasPipeInput || cmd.hasInputRedirection()) {
            if (cmd.args.size() < 1 || cmd.args.size() > 2)
                throw InvalidArgumentException();

            for (const Token& tok : cmd.args) {
                if (tok.type != Token::Type::Literal)
                    throw InvalidArgumentException();
            }

            what = cmd.args[0].value;
            if (cmd.args.size() == 2)
                with = cmd.args[1].value;
        }
        else {
            if (cmd.args.size() < 1 || cmd.args.size() > 3)
                throw InvalidArgumentException();

            if (cmd.args.size() == 1) {
                if (cmd.args[0].type != Token::Type::Literal)
                    throw InvalidArgumentException();

                what = cmd.args[0].value;
                inputArgIndex = 1; // No input arg -> ConsoleReader
            }
            else {
                if (!isInputArgToken(cmd.args[0]) || cmd.args[1].type != Token::Type::Literal ||
                    (cmd.args.size() == 3 && cmd.args[2].type != Token::Type::Literal))
                    throw InvalidArgumentException();

                what = cmd.args[1].value;
                if (cmd.args.size() == 3)
                    with = cmd.args[2].value;
            }
        }

        if (what.empty())
            throw TrCommandException();

        return std::make_unique<TrCmd>(
            createInputReader(cmd, hasPipeInput, inputArgIndex),
            Writer::createFromParsed(cmd, hasPipeOutput),
            what,
            with);
    }
} // namespace

EchoCmd::EchoCmd(std::unique_ptr<Reader> reader, std::unique_ptr<Writer> writer)
    : Command(std::move(reader), std::move(writer)) {
}

std::string EchoCmd::execute(const std::string& input) const {
    return input;
}

WcCmd::WcCmd(std::unique_ptr<Reader> reader, std::unique_ptr<Writer> writer, std::string option)
    : Command(std::move(reader), std::move(writer)), option(std::move(option)) {
}

std::string WcCmd::execute(const std::string& input) const {
    if (input.empty())
        return "0";

    if (option == "-c")
        return std::to_string(input.size());

    int wordCount = std::isspace(static_cast<unsigned char>(input[0])) ? 0 : 1;
    for (size_t i = 1; i < input.size(); i++) {
        if (!std::isspace(static_cast<unsigned char>(input[i])) &&
            std::isspace(static_cast<unsigned char>(input[i - 1]))) {
            wordCount++;
        }
    }

    return std::to_string(wordCount);
}

HeadCmd::HeadCmd(std::unique_ptr<Reader> reader, std::unique_ptr<Writer> writer, int lineCount)
    : Command(std::move(reader), std::move(writer)), lineCount(lineCount) {
}

std::string HeadCmd::execute(const std::string& input) const {
    if (lineCount == 0)
        return "";

    size_t index = 0;
    int count = 0;

    while (index < input.size() && count < lineCount) {
        if (input[index] == '\n')
            count++;
        index++;
    }

    return input.substr(0, index == input.size() ? index : index - 1);
}

TrCmd::TrCmd(std::unique_ptr<Reader> reader, std::unique_ptr<Writer> writer,
    std::string what, std::string with)
    : Command(std::move(reader), std::move(writer)),
    what(std::move(what)),
    with(std::move(with)) {
}

std::string TrCmd::execute(const std::string& input) const {
    return Utility::replace(input, what, with);
}

std::unique_ptr<Command> createTextCommand(const ParsedCommand& cmd,
    bool hasPipeInput,
    bool hasPipeOutput) {
    if (cmd.name == "echo")
        return createEcho(cmd, hasPipeInput, hasPipeOutput);
    if (cmd.name == "wc")
        return createWc(cmd, hasPipeInput, hasPipeOutput);
    if (cmd.name == "head")
        return createHead(cmd, hasPipeInput, hasPipeOutput);
    if (cmd.name == "tr")
        return createTr(cmd, hasPipeInput, hasPipeOutput);

    throw NoCommandException(cmd.name);
}