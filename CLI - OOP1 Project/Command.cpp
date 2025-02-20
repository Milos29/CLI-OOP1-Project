#include "Command.h"
#include "CLI.h"
#include "MyException.h"
#include "Utility.h"


#include <cstdlib>
#include <ctime>


Command::Command(std::shared_ptr<Reader> reader, std::shared_ptr<Writer> writer) :reader(reader), writer(writer) {}

Command::~Command() {}

void Command::proccessCommand() const
{
	std::string input = "";

	if (reader)
		input = reader->readInput();

	std::string output = executeCommand(input);

	if (writer)
		writer->writeOutput(output);
}

Command::CommandPipePosition Command::commandPipePosition(const std::string& cmd)
{
	if (cmd == "cls" || cmd == "prompt" || cmd == "touch" || cmd == "truncate" || cmd == "rm")
		return CommandPipePosition::Only;

	if (cmd == "time" || cmd == "date")
		return CommandPipePosition::First;

	if (cmd == "batch")
		return CommandPipePosition::Last;

	if (cmd == "echo" || cmd == "wc" || cmd == "tr" || cmd == "head")
		return CommandPipePosition::Any;

	return CommandPipePosition::None;
}

std::shared_ptr<Command> Command::createCommand(std::vector<std::string>tokens, std::vector<Tokenizer::TokenType>& vt,
	bool hasPipeReader, bool hasPipeWriter)
{
	if (tokens.size() == 0)
		throw NoInputException();

	int writerIndex = Tokenizer::indexOfTokenType(vt, Tokenizer::TokenType::OStream);
	int readerIndex = Tokenizer::indexOfTokenType(vt, Tokenizer::TokenType::IStream);
	std::string writerInfo = (writerIndex != -1 ? tokens[writerIndex] : "");

	if (tokens[0] == "cls")
	{
		return std::make_shared<ClsCmd>();
	}

	if (tokens[0] == "time")
	{
		return std::make_shared<TimeCmd>(Writer::createWriter(writerInfo, hasPipeWriter));
	}

	if (tokens[0] == "date")
	{
		return std::make_shared<DateCmd>(Writer::createWriter(writerInfo, hasPipeWriter));
	}

	if (tokens[0] == "touch")
	{
		std::ifstream file(tokens[1]);

		if (file.is_open())
		{
			file.close();
			throw FileAlreadyExistsException(tokens[1]);
		}

		return std::make_shared<TouchCmd>(Reader::createReader("\"" + tokens[1] + "\""));
	}

	if (tokens[0] == "truncate")
	{
		std::ifstream file(tokens[1]);

		if (!file.is_open())
		{
			throw FileNotFoundException(tokens[1]);
		}

		return std::make_shared<TruncateCmd>(Reader::createReader("\"" + tokens[1] + "\""));
	}

	if (tokens[0] == "rm")
	{
		std::ifstream file(tokens[1]);

		if (!file.is_open())
		{
			throw FileNotFoundException(tokens[1]);
		}

		return std::make_shared<RmCmd>(Reader::createReader("\"" + tokens[1] + "\""));
	}

	if (tokens[0] == "prompt")
	{
		return std::make_shared<PromptCmd>(Reader::createReader(tokens[1]));
	}

	if (tokens[0] == "echo")
	{
		if (readerIndex == -1 && writerIndex != 1)
			readerIndex = 1;

		std::string argument = readerIndex < tokens.size() && readerIndex != -1 ? tokens[readerIndex] : "";

		return std::make_shared<EchoCmd>(Reader::createReader(argument, hasPipeReader), Writer::createWriter(writerInfo, hasPipeWriter));
	}

	if (tokens[0] == "batch")
	{
		std::string argument = tokens.size() == 2 ? tokens[1] : "";

		return std::make_shared<BatchCmd>(Reader::createReader(argument, hasPipeReader), nullptr);
	}

	if (tokens[0] == "wc")
	{
		if (tokens[1] != "-w" && tokens[1] != "-c")
			throw InvalidArgumentException();

		if (readerIndex == -1 && tokens.size() > 2 && writerIndex != 2)
			readerIndex = 2;

		std::string argument = readerIndex != -1 ? tokens[readerIndex] : "";

		return std::make_shared<WcCmd>
			(Reader::createReader(argument, hasPipeReader), Writer::createWriter(writerInfo, hasPipeWriter), tokens[1]);
	}

	if (tokens[0] == "head")
	{
		if (tokens[1][0] != '-' || tokens[1][1] != 'n' || tokens[1].size() < 3 || tokens[1].size() > 6 || !Utility::isInteger(tokens[1].substr(2)))
			throw InvalidArgumentException();

		if (readerIndex == -1 && tokens.size() > 2 && writerIndex != 2)
			readerIndex = 2;

		std::string argument = readerIndex != -1 ? tokens[readerIndex] : "";

		return std::make_shared<HeadCmd>
			(Reader::createReader(argument, hasPipeReader), Writer::createWriter(writerInfo, hasPipeWriter), tokens[1]);
	}

	if (tokens[0] == "tr")
	{
		std::string what = "", with = "";
		std::string argument = "";

		if (hasPipeReader || readerIndex != -1)
		{
			what = tokens[1].substr(1, tokens[1].size() - 2);

			if (tokens.size() > 2 && writerIndex != 2 && readerIndex != 2)
				with = tokens[2].substr(1, tokens[2].size() - 2);
		}
		else
		{
			if (tokens.size() == 2 || (tokens.size() == 3 && writerIndex == 2))
			{
				what = tokens[1].substr(1, tokens[1].size() - 2);
			}
			else
			{
				argument = tokens[1];
				what = tokens[2].substr(1, tokens[2].size() - 2);

				if (tokens.size() > 3 && writerIndex != 3 && readerIndex != 3)
					with = tokens[3].substr(1, tokens[3].size() - 2);
			}
		}
		if (what.size() == 0)
			throw TrCommandException();

		return std::make_shared<TrCmd>(Reader::createReader(argument, hasPipeReader),
			Writer::createWriter(writerInfo, hasPipeWriter), what, with);
	}

	throw NoInputException();
}


EchoCmd::EchoCmd(std::shared_ptr<Reader> reader, std::shared_ptr<Writer> writer) :Command(reader, writer) {}

std::string EchoCmd::executeCommand(std::string input) const
{
	return input;
}


PromptCmd::PromptCmd(std::shared_ptr<Reader> reader) :Command(reader, nullptr) {}

std::string PromptCmd::executeCommand(std::string input) const
{
	CLI::getInstance().setReadyPrompt(input);
	return "";
}


TimeCmd::TimeCmd(std::shared_ptr<Writer> writer) :Command(nullptr, writer) {}

std::string TimeCmd::executeCommand(std::string input) const
{
	std::time_t currentTime = std::time(nullptr);
	char buffer[100];

	std::tm localTime;
	localtime_s(&localTime, &currentTime);

	if (std::strftime(buffer, sizeof(buffer), "%H:%M:%S", &localTime))
		return buffer;

	return "";
}


DateCmd::DateCmd(std::shared_ptr<Writer> writer) :Command(nullptr, writer) {}

std::string DateCmd::executeCommand(std::string input) const
{
	std::time_t currentTime = std::time(nullptr);
	char buffer[100];

	std::tm localTime;
	localtime_s(&localTime, &currentTime);

	if (std::strftime(buffer, sizeof(buffer), "%d.%m.%Y.", &localTime))
		return buffer;

	return "";
}


TouchCmd::TouchCmd(std::shared_ptr<Reader> reader) :Command(reader, nullptr) {}

std::string TouchCmd::executeCommand(std::string input) const
{
	std::ofstream file(input);
	file.close();

	return "";
}


TruncateCmd::TruncateCmd(std::shared_ptr<Reader> reader) :Command(reader, nullptr) {}

std::string TruncateCmd::executeCommand(std::string input) const
{
	Utility::setFileText(input, "");
	return "";
}


RmCmd::RmCmd(std::shared_ptr<Reader> reader) :Command(reader, nullptr) {}

std::string RmCmd::executeCommand(std::string input) const
{
	int status = Utility::deleteFile(input);

	if (status)
	{
		throw FileNotFoundException(input);
	}

	return "";
}


WcCmd::WcCmd(std::shared_ptr<Reader> reader, std::shared_ptr<Writer> writer, std::string option) :Command(reader, writer), option(option) {}

std::string WcCmd::executeCommand(std::string input) const
{
	if (input.size() == 0)
		return "0";
	
	if (option == "-c")
		return std::to_string(input.size());

	int wordCount = std::isspace(input[0]) ? 0 : 1;

	for (int i = 1; i < input.size(); i++)
	{
		if (!std::isspace(input[i]) && std::isspace(input[i - 1]))
			wordCount++;
	}

	return std::to_string(wordCount);
}


BatchCmd::BatchCmd(std::shared_ptr<Reader> reader, std::shared_ptr<Writer> writer) :Command(reader, nullptr) {}

std::string BatchCmd::executeCommand(std::string input) const
{
	CLI::getInstance().runOneCommand(input);
	return "";
}


ClsCmd::ClsCmd() :Command(nullptr, nullptr) {}

std::string ClsCmd::executeCommand(std::string input) const
{
	system("cls");
	return "";
}


HeadCmd::HeadCmd(std::shared_ptr<Reader> reader, std::shared_ptr<Writer> writer, std::string ncount) :Command(reader, writer), ncount(ncount) {}

std::string HeadCmd::executeCommand(std::string input) const
{
	int index = 0, count = 0;
	int n = std::stoi(ncount.substr(2));

	if (n == 0)
		return "";

	while (index < input.size() && count < n)
	{
		if (input[index] == '\n')
			count++;

		index++;
	}

	return input.substr(0, index == input.size() ? index : index - 1);
}


TrCmd::TrCmd(std::shared_ptr<Reader> reader, std::shared_ptr<Writer> writer, std::string what, std::string with)
	:Command(reader, writer), what(what), with(with) {}

std::string TrCmd::executeCommand(std::string input) const
{
	return Utility::replace(input, what, with);
}
