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
	static std::shared_ptr<Command> createCommand(const std::vector<std::string>& tokens, std::vector<Tokenizer::TokenType>& vt,
								  bool hasPipeReader, bool hasPipeWriter);
	void proccessCommand() const;
	static Command::CommandPipePosition commandPipePosition(const std::string& name);

protected:
	Command(std::shared_ptr<Reader>, std::shared_ptr<Writer> writer);
	virtual std::string executeCommand(std::string input) const = 0;

private:
	std::shared_ptr<Reader> reader = nullptr;
	std::shared_ptr<Writer> writer = nullptr;
};


class EchoCmd :public Command
{
public:
	EchoCmd(std::shared_ptr<Reader> reader, std::shared_ptr<Writer> writer);
	virtual std::string executeCommand(std::string input) const override;
};


class PromptCmd :public Command
{
public:
	PromptCmd(std::shared_ptr<Reader> reader);
	virtual std::string executeCommand(std::string input) const override;
};


class TimeCmd :public Command
{
public:
	TimeCmd(std::shared_ptr<Writer> writer);
	virtual std::string executeCommand(std::string input) const override;
};


class DateCmd :public Command
{
public:
	DateCmd(std::shared_ptr<Writer> writer);
	virtual std::string executeCommand(std::string input) const override;
};


class TouchCmd :public Command
{
public:
	TouchCmd(std::shared_ptr<Reader> reader);
	virtual std::string executeCommand(std::string input) const override;
};


class TruncateCmd :public Command
{
public:
	TruncateCmd(std::shared_ptr<Reader> reader);
	virtual std::string executeCommand(std::string input) const override;
};


class RmCmd :public Command
{
public:
	RmCmd(std::shared_ptr<Reader> reader);
	virtual std::string executeCommand(std::string input) const override;
};


class WcCmd :public Command
{
public:
	WcCmd(std::shared_ptr<Reader> reader, std::shared_ptr<Writer> writer, std::string option);
	virtual std::string executeCommand(std::string input) const override;

private:
	std::string option;
};


class HeadCmd :public Command
{
public:
	HeadCmd(std::shared_ptr<Reader>, std::shared_ptr<Writer> writer, std::string ncount);
	virtual std::string executeCommand(std::string input) const override;

private:
	std::string ncount;
};


class TrCmd :public Command
{
public:
	TrCmd(std::shared_ptr<Reader> reader, std::shared_ptr<Writer> writer, std::string what, std::string with);
	virtual std::string executeCommand(std::string input) const override;

private:
	std::string what, with;
};


class BatchCmd :public Command
{
public:
	BatchCmd(std::shared_ptr<Reader>, std::shared_ptr<Writer> writer);
	virtual std::string executeCommand(std::string input) const override;
};


class ClsCmd :public Command
{
public:
	ClsCmd();
	virtual std::string executeCommand(std::string input) const override;
};


#endif // Command_h
