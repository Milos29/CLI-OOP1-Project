#ifndef TextCommands_h
#define TextCommands_h

#include "Command.h"

#include <memory>
#include <string>

class EchoCmd : public Command
{
public:
    EchoCmd(std::unique_ptr<Reader> reader, std::unique_ptr<Writer> writer);

protected:
    std::string execute(const std::string& input) const override;
};

class WcCmd : public Command
{
public:
    WcCmd(std::unique_ptr<Reader> reader, std::unique_ptr<Writer> writer, std::string option);

protected:
    std::string execute(const std::string& input) const override;

private:
    std::string option;
};

class HeadCmd : public Command
{
public:
    HeadCmd(std::unique_ptr<Reader> reader, std::unique_ptr<Writer> writer, int lineCount);

protected:
    std::string execute(const std::string& input) const override;

private:
    int lineCount;
};

class TrCmd : public Command
{
public:
    TrCmd(std::unique_ptr<Reader> reader, std::unique_ptr<Writer> writer,
        std::string what, std::string with);

protected:
    std::string execute(const std::string& input) const override;

private:
    std::string what;
    std::string with;
};

std::unique_ptr<Command> createTextCommand(const ParsedCommand& cmd,
    bool hasPipeInput,
    bool hasPipeOutput);

#endif // TextCommands_h