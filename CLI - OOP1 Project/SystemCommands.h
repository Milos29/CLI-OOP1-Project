#ifndef SystemCommands_h
#define SystemCommands_h

#include "Command.h"

#include <memory>
#include <string>

class PromptCmd : public Command
{
public:
    explicit PromptCmd(std::string newPrompt);

protected:
    std::string execute(const std::string& input) const override;

private:
    std::string newPrompt;
};

class TimeCmd : public Command
{
public:
    explicit TimeCmd(std::unique_ptr<Writer> writer);

protected:
    std::string execute(const std::string& input) const override;
};

class DateCmd : public Command
{
public:
    explicit DateCmd(std::unique_ptr<Writer> writer);

protected:
    std::string execute(const std::string& input) const override;
};

class ClsCmd : public Command
{
public:
    ClsCmd();

protected:
    std::string execute(const std::string& input) const override;
};

class BatchCmd : public Command
{
public:
    BatchCmd(std::unique_ptr<Reader> reader,
        std::unique_ptr<Writer> writer,
        bool isPipedOutput);

protected:
    std::string execute(const std::string& input) const override;

private:
    bool isPipedOutput;
};

std::unique_ptr<Command> createSystemCommand(const ParsedCommand& cmd,
    bool hasPipeInput,
    bool hasPipeOutput);

#endif // SystemCommands_h