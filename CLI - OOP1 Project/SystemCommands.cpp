#include "SystemCommands.h"
#include "CLI.h"
#include "MyException.h"

#include <cstdlib>
#include <ctime>
#include <iostream>

namespace
{
    std::string formatCurrentTime(const char* format) {
        std::time_t currentTime = std::time(nullptr);
        std::tm localTime{};
#ifdef _WIN32
        localtime_s(&localTime, &currentTime);
#else
        localtime_r(&currentTime, &localTime);
#endif
        char buffer[100];
        if (std::strftime(buffer, sizeof(buffer), format, &localTime))
            return buffer;

        return "";
    }
} // namespace

PromptCmd::PromptCmd(std::string newPrompt)
    : Command(nullptr, nullptr), newPrompt(std::move(newPrompt)) {
}

std::string PromptCmd::execute(const std::string&) const {
    CLI::getInstance().setReadyPrompt(newPrompt);
    return "";
}

TimeCmd::TimeCmd(std::unique_ptr<Writer> writer)
    : Command(nullptr, std::move(writer)) {
}

std::string TimeCmd::execute(const std::string&) const {
    return formatCurrentTime("%H:%M:%S");
}

DateCmd::DateCmd(std::unique_ptr<Writer> writer)
    : Command(nullptr, std::move(writer)) {
}

std::string DateCmd::execute(const std::string&) const {
    return formatCurrentTime("%d.%m.%Y.");
}

ClsCmd::ClsCmd() : Command(nullptr, nullptr) {}

std::string ClsCmd::execute(const std::string&) const {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
    return "";
}

BatchCmd::BatchCmd(std::unique_ptr<Reader> reader,
    std::unique_ptr<Writer> writer,
    bool isPipedOutput)
    : Command(std::move(reader), std::move(writer)), isPipedOutput(isPipedOutput) {
}

std::string BatchCmd::execute(const std::string& input) const {
    std::string text = input;
    if (text.empty() || text.back() != '\n')
        text.push_back('\n');

    const bool collectErrors = hasWriter() || isPipedOutput;
    std::string allErrors;
    size_t offset = 0;

    while (true) {
        size_t ind = text.find('\n', offset);
        if (ind == std::string::npos)
            break;

        std::string errors = CLI::getInstance().runOneCommandAndGetErrors(text.substr(offset, ind - offset));
        if (!errors.empty()) {
            if (collectErrors)
                allErrors += errors;
            else
                std::cout << errors;
        }

        offset = ind + 1;
    }

    if (collectErrors && !allErrors.empty() && allErrors.back() == '\n')
        allErrors.pop_back();

    return allErrors;
}

std::unique_ptr<Command> createSystemCommand(const ParsedCommand& cmd,
    bool hasPipeInput,
    bool hasPipeOutput) {
    if (cmd.name == "cls") {
        if (!cmd.args.empty() || cmd.hasInputRedirection() || cmd.hasOutputRedirection())
            throw InvalidArgumentException();

        return std::make_unique<ClsCmd>();
    }

    if (cmd.name == "prompt") {
        if (cmd.args.size() != 1 || cmd.args[0].type != Token::Type::Literal ||
            cmd.hasInputRedirection() || cmd.hasOutputRedirection())
            throw InvalidArgumentException();

        return std::make_unique<PromptCmd>(cmd.args[0].value);
    }

    if (cmd.name == "time" || cmd.name == "date") {
        if (!cmd.args.empty() || cmd.hasInputRedirection())
            throw InvalidArgumentException();

        std::unique_ptr<Writer> writer = Writer::createFromParsed(cmd, hasPipeOutput);
        return (cmd.name == "time")
            ? std::unique_ptr<Command>(std::make_unique<TimeCmd>(std::move(writer)))
            : std::unique_ptr<Command>(std::make_unique<DateCmd>(std::move(writer)));
    }

    if (cmd.name == "batch") {
        if (hasPipeInput) {
            if (!cmd.args.empty())
                throw InvalidArgumentException();
        }
        else if (cmd.args.size() > 1 ||
            (cmd.args.size() == 1 &&
                (cmd.hasInputRedirection() ||
                    (cmd.args[0].type != Token::Type::Word &&
                        cmd.args[0].type != Token::Type::Literal)))) {
            throw InvalidArgumentException();
        }

        std::unique_ptr<Reader> reader = hasPipeInput ? nullptr : Reader::createFromParsed(cmd, 0);
        std::unique_ptr<Writer> writer = (!hasPipeOutput && !cmd.hasOutputRedirection())
            ? nullptr
            : Writer::createFromParsed(cmd, hasPipeOutput);

        return std::make_unique<BatchCmd>(std::move(reader), std::move(writer), hasPipeOutput);
    }

    throw NoCommandException(cmd.name);
}