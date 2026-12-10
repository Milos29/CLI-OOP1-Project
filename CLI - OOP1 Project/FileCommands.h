#ifndef FileCommands_h
#define FileCommands_h

#include "Command.h"

#include <memory>
#include <string>

class TouchCmd : public Command
{
public:
    explicit TouchCmd(std::string fileName);

protected:
    std::string execute(const std::string& input) const override;

private:
    std::string fileName;
};

class TruncateCmd : public Command
{
public:
    explicit TruncateCmd(std::string fileName);

protected:
    std::string execute(const std::string& input) const override;

private:
    std::string fileName;
};

class RmCmd : public Command
{
public:
    explicit RmCmd(std::string fileName);

protected:
    std::string execute(const std::string& input) const override;

private:
    std::string fileName;
};

std::unique_ptr<Command> createFileCommand(const ParsedCommand& cmd);

#endif // FileCommands_h