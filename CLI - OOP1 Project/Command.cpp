#include "Command.h"
#include "CLI.h"
#include "MyException.h"
#include "Utility.h"


#include <cctype>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>

Command::Command(Reader* reader, Writer* writer) :reader(reader), writer(writer) {}

Command::~Command() {
    delete reader;
    delete writer;
}

void Command::proccessCommand() const {
    std::string input = "";

    if (reader)
        input = reader->readInput();

    std::string output = executeCommand(input);

    if (writer)
        writer->writeOutput(output);
}

Command::CommandPipePosition Command::commandPipePosition(const std::string& cmd) {
    if (cmd == "cls" || cmd == "prompt" || cmd == "touch" || cmd == "truncate" || cmd == "rm")
        return CommandPipePosition::Only;

    if (cmd == "time" || cmd == "date")
        return CommandPipePosition::First;

    if (cmd == "echo" || cmd == "wc" || cmd == "tr" || cmd == "head" || cmd == "batch")
        return CommandPipePosition::Any;

    return CommandPipePosition::None;
}

bool Command::hasWriter() const {
    return writer;
}

void Command::writeOutput(const std::string& output) const {
    if (writer)
        writer->writeOutput(output);
}

Command* Command::createCommand(const std::vector<std::string>& tokens, std::vector<Tokenizer::TokenType>& vt,
    bool hasPipeReader, bool hasPipeWriter) {
    if (tokens.size() == 0)
        throw NoInputException();

    int writerIndex = Tokenizer::indexOfTokenType(vt, Tokenizer::TokenType::OStream);
    int readerIndex = Tokenizer::indexOfTokenType(vt, Tokenizer::TokenType::IStream);
    std::string writerInfo = (writerIndex != -1 ? tokens[writerIndex] : "");

    if (tokens[0] == "cls") {
        return new ClsCmd();
    }

    if (tokens[0] == "time") {
        return new TimeCmd(Writer::createWriter(writerInfo, hasPipeWriter));
    }

    if (tokens[0] == "date") {
        return new DateCmd(Writer::createWriter(writerInfo, hasPipeWriter));
    }

    if (tokens[0] == "touch") {
        if (Utility::fileExists(tokens[1]))
            throw FileAlreadyExistsException(tokens[1]);

        return new TouchCmd(Reader::createReader("\"" + tokens[1] + "\""));
    }

    if (tokens[0] == "truncate") {
        if (!Utility::fileExists(tokens[1]))
            throw FileNotFoundException(tokens[1]);

        return new TruncateCmd(Reader::createReader("\"" + tokens[1] + "\""));
    }

    if (tokens[0] == "rm") {
        if (!Utility::fileExists(tokens[1]))
            throw FileNotFoundException(tokens[1]);

        return new RmCmd(Reader::createReader("\"" + tokens[1] + "\""));
    }

    if (tokens[0] == "prompt") {
        return new PromptCmd(Reader::createReader(tokens[1]));
    }

    if (tokens[0] == "echo") {
        if (readerIndex == -1 && writerIndex != 1)
            readerIndex = 1;

        std::string argument = readerIndex < tokens.size() && readerIndex != -1 ? tokens[readerIndex] : "";

        return new EchoCmd(Reader::createReader(argument, hasPipeReader), Writer::createWriter(writerInfo, hasPipeWriter));
    }

    if (tokens[0] == "batch") {
        if (readerIndex == -1 && writerIndex != 1)
            readerIndex = 1;

        std::string argument = readerIndex < tokens.size() && readerIndex != -1 ? tokens[readerIndex] : "";

        Writer* writer = !hasPipeWriter && writerInfo == "" ? nullptr : Writer::createWriter(writerInfo, hasPipeWriter);

        return new BatchCmd(Reader::createReader(argument, hasPipeReader), writer);
    }

    if (tokens[0] == "wc") {
        if (tokens[1] != "-w" && tokens[1] != "-c")
            throw InvalidArgumentException();

        if (readerIndex == -1 && tokens.size() > 2 && writerIndex != 2)
            readerIndex = 2;

        std::string argument = readerIndex != -1 ? tokens[readerIndex] : "";

        return new WcCmd
        (Reader::createReader(argument, hasPipeReader), Writer::createWriter(writerInfo, hasPipeWriter), tokens[1]);
    }

    if (tokens[0] == "head") {
        if (tokens[1][0] != '-' || tokens[1][1] != 'n' || tokens[1].size() < 3
            || tokens[1].size() > 6 || !Utility::isInteger(tokens[1].substr(2)))
            throw InvalidArgumentException();

        if (readerIndex == -1 && tokens.size() > 2 && writerIndex != 2)
            readerIndex = 2;

        std::string argument = readerIndex != -1 ? tokens[readerIndex] : "";

        return new HeadCmd
        (Reader::createReader(argument, hasPipeReader), Writer::createWriter(writerInfo, hasPipeWriter), tokens[1]);
    }

    if (tokens[0] == "tr") {
        std::string what = "", with = "";
        std::string argument = "";

        if (hasPipeReader || readerIndex != -1) {
            if (readerIndex != -1)
                argument = tokens[readerIndex];

            what = tokens[1].substr(1, tokens[1].size() - 2);

            if (tokens.size() > 2 && writerIndex != 2 && readerIndex != 2)
                with = tokens[2].substr(1, tokens[2].size() - 2);
        }
        else {
            if (tokens.size() == 2 || (tokens.size() == 3 && writerIndex == 2)) {
                what = tokens[1].substr(1, tokens[1].size() - 2);
            }
            else {
                argument = tokens[1];
                what = tokens[2].substr(1, tokens[2].size() - 2);

                if (tokens.size() > 3 && writerIndex != 3 && readerIndex != 3)
                    with = tokens[3].substr(1, tokens[3].size() - 2);
            }
        }
        if (what.size() == 0)
            throw TrCommandException();

        return new TrCmd(Reader::createReader(argument, hasPipeReader),
            Writer::createWriter(writerInfo, hasPipeWriter), what, with);
    }

    throw NoInputException();
}


EchoCmd::EchoCmd(Reader* reader, Writer* writer) :Command(reader, writer) {}

std::string EchoCmd::executeCommand(std::string input) const {
    return input;
}


PromptCmd::PromptCmd(Reader* reader) :Command(reader, nullptr) {}

std::string PromptCmd::executeCommand(std::string input) const {
    CLI::getInstance().setReadyPrompt(input);
    return "";
}


TimeCmd::TimeCmd(Writer* writer) :Command(nullptr, writer) {}

std::string TimeCmd::executeCommand(std::string input) const {
    std::time_t currentTime = std::time(nullptr);
    char buffer[100];

    std::tm localTime;
    localtime_s(&localTime, &currentTime);

    if (std::strftime(buffer, sizeof(buffer), "%H:%M:%S", &localTime))
        return buffer;

    return "";
}


DateCmd::DateCmd(Writer* writer) :Command(nullptr, writer) {}

std::string DateCmd::executeCommand(std::string input) const {
    std::time_t currentTime = std::time(nullptr);
    char buffer[100];

    std::tm localTime;
    localtime_s(&localTime, &currentTime);

    if (std::strftime(buffer, sizeof(buffer), "%d.%m.%Y.", &localTime))
        return buffer;

    return "";
}


TouchCmd::TouchCmd(Reader* reader) :Command(reader, nullptr) {}

std::string TouchCmd::executeCommand(std::string input) const {
    std::ofstream file(input);
    file.close();

    return "";
}


TruncateCmd::TruncateCmd(Reader* reader) :Command(reader, nullptr) {}

std::string TruncateCmd::executeCommand(std::string input) const {
    Utility::setFileText(input, "");
    return "";
}


RmCmd::RmCmd(Reader* reader) :Command(reader, nullptr) {}

std::string RmCmd::executeCommand(std::string input) const {
    int status = Utility::deleteFile(input);

    if (status)
        throw FileCantBeDeletedException(input);

    return "";
}


WcCmd::WcCmd(Reader* reader, Writer* writer, std::string option) :Command(reader, writer), option(option) {}

std::string WcCmd::executeCommand(std::string input) const {
    if (input.size() == 0)
        return "0";

    if (option == "-c")
        return std::to_string(input.size());

    int wordCount = std::isspace(static_cast<unsigned char>(input[0])) ? 0 : 1;

    for (size_t i = 1; i < input.size(); i++) {
        if (!std::isspace(static_cast<unsigned char>(input[i])) &&
            std::isspace(static_cast<unsigned char>(input[i - 1])))
            wordCount++;
    }

    return std::to_string(wordCount);
}


BatchCmd::BatchCmd(Reader* reader, Writer* writer) :Command(reader, writer) {}

std::string BatchCmd::executeCommand(std::string input) const {
    if (input.empty() || input.back() != '\n')
        input.push_back('\n');

    std::string allErrors;
    size_t offset = 0;

    while (true) {
        size_t ind = input.find('\n', offset);
        if (ind == std::string::npos)
            break;

        std::string errors = CLI::getInstance().runOneCommandAndGetErrors(input.substr(offset, ind - offset));
        if (!errors.empty()) {
            if (hasWriter())
                allErrors += errors;
            else
                std::cout << errors;
        }

        offset = ind + 1;
    }

    if (hasWriter() && !allErrors.empty() && allErrors.back() == '\n')
        allErrors.pop_back();

    return allErrors;
}

ClsCmd::ClsCmd() :Command(nullptr, nullptr) {}

std::string ClsCmd::executeCommand(std::string input) const {
    system("cls");
    return "";
}


HeadCmd::HeadCmd(Reader* reader, Writer* writer, std::string ncount) :Command(reader, writer), ncount(ncount) {}

std::string HeadCmd::executeCommand(std::string input) const {
    int index = 0, count = 0;
    int n = std::stoi(ncount.substr(2));

    if (n == 0)
        return "";

    while (index < input.size() && count < n) {
        if (input[index] == '\n')
            count++;

        index++;
    }

    return input.substr(0, index == input.size() ? index : index - 1);
}


TrCmd::TrCmd(Reader* reader, Writer* writer, std::string what, std::string with)
    :Command(reader, writer), what(what), with(with) {
}

std::string TrCmd::executeCommand(std::string input) const {
    return Utility::replace(input, what, with);
}
