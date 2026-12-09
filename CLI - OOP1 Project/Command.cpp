#include "Command.h"
#include "FileCommands.h"
#include "TextCommands.h"
#include "SystemCommands.h"
#include "MyException.h"

Command::Command(std::unique_ptr<Reader> reader, std::unique_ptr<Writer> writer)
    : reader(std::move(reader)), writer(std::move(writer)) {
}

bool Command::hasWriter() const {
    return writer != nullptr;
}

std::string Command::run(const std::string& pipeInput, bool hasPipeInput) const {
    std::string input = hasPipeInput ? pipeInput : (reader ? reader->readInput() : "");
    std::string output = execute(input);

    if (writer)
        writer->writeOutput(output);

    return output;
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

std::unique_ptr<Command> Command::createCommand(const ParsedCommand& cmd,
    bool hasPipeInput,
    bool hasPipeOutput) {
    if (cmd.name == "touch" || cmd.name == "truncate" || cmd.name == "rm")
        return createFileCommand(cmd);

    if (cmd.name == "echo" || cmd.name == "wc" || cmd.name == "head" || cmd.name == "tr")
        return createTextCommand(cmd, hasPipeInput, hasPipeOutput);

    if (cmd.name == "cls" || cmd.name == "prompt" || cmd.name == "time" ||
        cmd.name == "date" || cmd.name == "batch")
        return createSystemCommand(cmd, hasPipeInput, hasPipeOutput);

    throw NoCommandException(cmd.name);
}