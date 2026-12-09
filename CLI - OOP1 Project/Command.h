#ifndef Command_h
#define Command_h


#include "Reader.h"
#include "Writer.h"
#include "Tokenizer.h"


#include <string>
#include<vector>
#include<memory>


// Abstract class, base class for all commands
class Command
{
public:
    enum class CommandPipePosition { None = 0, First, Last, Only, Any };
    virtual ~Command();
    static Command* createCommand(const std::vector<std::string>& tokens, std::vector<Tokenizer::TokenType>& vt,
        bool hasPipeReader, bool hasPipeWriter);
    void proccessCommand() const;
    static Command::CommandPipePosition commandPipePosition(const std::string& name);

protected:
    Command(Reader*, Writer* writer);
    virtual std::string executeCommand(std::string input) const = 0;
    bool hasWriter() const;
    void writeOutput(const std::string& output) const;

private:
    Reader* reader = nullptr;
    Writer* writer = nullptr;
};


class EchoCmd :public Command
{
public:
    EchoCmd(Reader* reader, Writer* writer);
    virtual std::string executeCommand(std::string input) const override;
};


class PromptCmd :public Command
{
public:
    PromptCmd(Reader* reader);
    virtual std::string executeCommand(std::string input) const override;
};


class TimeCmd :public Command
{
public:
    TimeCmd(Writer* writer);
    virtual std::string executeCommand(std::string input) const override;
};


class DateCmd :public Command
{
public:
    DateCmd(Writer* writer);
    virtual std::string executeCommand(std::string input) const override;
};


class TouchCmd :public Command
{
public:
    TouchCmd(Reader* reader);
    virtual std::string executeCommand(std::string input) const override;
};


class TruncateCmd :public Command
{
public:
    TruncateCmd(Reader* reader);
    virtual std::string executeCommand(std::string input) const override;
};


class RmCmd :public Command
{
public:
    RmCmd(Reader* reader);
    virtual std::string executeCommand(std::string input) const override;
};


class WcCmd :public Command
{
public:
    WcCmd(Reader* reader, Writer* writer, std::string option);
    virtual std::string executeCommand(std::string input) const override;

private:
    std::string option;
};


class HeadCmd :public Command
{
public:
    HeadCmd(Reader* reader, Writer* writer, std::string ncount);
    virtual std::string executeCommand(std::string input) const override;

private:
    std::string ncount;
};


class TrCmd :public Command
{
public:
    TrCmd(Reader* reader, Writer* writer, std::string what, std::string with);
    virtual std::string executeCommand(std::string input) const override;

private:
    std::string what, with;
};


class BatchCmd :public Command
{
public:
    BatchCmd(Reader* reader, Writer* writer);
    virtual std::string executeCommand(std::string input) const override;
};


class ClsCmd :public Command
{
public:
    ClsCmd();
    virtual std::string executeCommand(std::string input) const override;
};


#endif // Command_h
