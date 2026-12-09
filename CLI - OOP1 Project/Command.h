#ifndef Command_h
#define Command_h

#include "Parser.h"
#include "Reader.h"
#include "Writer.h"

#include <memory>
#include <string>

class Command
{
public:
    enum class CommandPipePosition { None = 0, First, Last, Only, Any };
    virtual ~Command() = default;

    static std::unique_ptr<Command> createCommand(const ParsedCommand& cmd,
        bool hasPipeInput,
        bool hasPipeOutput);
    static CommandPipePosition commandPipePosition(const std::string& name);

    std::string run(const std::string& pipeInput, bool hasPipeInput) const;

protected:
    Command(std::unique_ptr<Reader> reader, std::unique_ptr<Writer> writer);
    virtual std::string execute(const std::string& input) const = 0;
    bool hasWriter() const;

private:
    std::unique_ptr<Reader> reader;
    std::unique_ptr<Writer> writer;
};

#endif // Command_h