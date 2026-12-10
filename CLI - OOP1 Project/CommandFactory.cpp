#include "CommandFactory.h"
#include "Command.h"
#include "MyException.h"
#include "Utility.h"

Command* CommandFactory::createCommand(const std::vector<std::string>& tokens, std::vector<Tokenizer::TokenType>& vt, bool hasPipeReader, bool hasPipeWriter, Pipe& pipe)
{
	if (tokens.size() == 0)
		throw NoInputException();

	int writerIndex = Tokenizer::indexOfTokenType(vt, Tokenizer::TokenType::OStream);
	int readerIndex = Tokenizer::indexOfTokenType(vt, Tokenizer::TokenType::IStream);
	std::string writerInfo = (writerIndex != -1 ? tokens[writerIndex] : "");

	if (tokens[0] == "cls")
		return createCls();
	
	if (tokens[0] == "time")
		return createTime(writerInfo, hasPipeWriter, pipe);
	
	if (tokens[0] == "date")
		return createDate(writerInfo, hasPipeWriter, pipe);

	if (tokens[0] == "touch")
		return createTouch(tokens, pipe);

	if (tokens[0] == "truncate")
		return createTruncate(tokens, pipe);

	if (tokens[0] == "rm")
		return createRm(tokens, pipe);

	if (tokens[0] == "prompt")
		return createPrompt(tokens, pipe);

	if (tokens[0] == "echo")
		return createEcho(tokens, readerIndex, writerIndex, writerInfo, hasPipeReader, hasPipeWriter, pipe);

	if (tokens[0] == "batch")
		return createBatch(tokens, readerIndex, writerIndex, writerInfo, hasPipeReader, hasPipeWriter, pipe);

	if (tokens[0] == "wc")
		return createWc(tokens, readerIndex, writerIndex, writerInfo, hasPipeReader, hasPipeWriter, pipe);

	if (tokens[0] == "head")
		return createHead(tokens, readerIndex, writerIndex, writerInfo, hasPipeReader, hasPipeWriter, pipe);

	if (tokens[0] == "tr")
		return createTr(tokens, readerIndex, writerIndex, writerInfo, hasPipeReader, hasPipeWriter, pipe);

	throw NoInputException();
}

Command* CommandFactory::createEcho(const std::vector<std::string>& tokens, int readerIndex, int writerIndex,
	std::string writerInfo, bool hasPipeReader, bool hasPipeWriter, Pipe& pipe)
{
	if (readerIndex == -1 && writerIndex != 1)
		readerIndex = 1;

	std::string argument = readerIndex < tokens.size() && readerIndex != -1 ? tokens[readerIndex] : "";

	return new EchoCmd(Reader::createReader(argument, pipe, hasPipeReader),
		Writer::createWriter(writerInfo, pipe, hasPipeWriter));
}

Command* CommandFactory::createPrompt(const std::vector<std::string>& tokens, Pipe& pipe)
{
	return new PromptCmd(Reader::createReader(tokens[1], pipe));
}

Command* CommandFactory::createTime(std::string writerInfo, bool hasPipeWriter, Pipe& pipe)
{
	return new TimeCmd(Writer::createWriter(writerInfo, pipe, hasPipeWriter));
}

Command* CommandFactory::createDate(std::string writerInfo, bool hasPipeWriter, Pipe& pipe)
{
	return new DateCmd(Writer::createWriter(writerInfo, pipe, hasPipeWriter));
}

Command* CommandFactory::createTouch(const std::vector<std::string>& tokens, Pipe& pipe)
{
	if (Utility::fileExists(tokens[1]))
		throw FileAlreadyExistsException(tokens[1]);

	return new TouchCmd(Reader::createReader("\"" + tokens[1] + "\"", pipe));
}

Command* CommandFactory::createTruncate(const std::vector<std::string>& tokens, Pipe& pipe)
{
	if (!Utility::fileExists(tokens[1]))
		throw FileNotFoundException(tokens[1]);

	return new TruncateCmd(Reader::createReader("\"" + tokens[1] + "\"", pipe));
}

Command* CommandFactory::createRm(const std::vector<std::string>& tokens, Pipe& pipe)
{
	if (!Utility::fileExists(tokens[1]))
		throw FileNotFoundException(tokens[1]);

	return new RmCmd(Reader::createReader("\"" + tokens[1] + "\"", pipe));
}

Command* CommandFactory::createWc(const std::vector<std::string>& tokens, int readerIndex, int writerIndex,
	std::string writerInfo, bool hasPipeReader, bool hasPipeWriter, Pipe& pipe)
{
	if (tokens[1] != "-w" && tokens[1] != "-c")
		throw InvalidArgumentException();

	if (readerIndex == -1 && tokens.size() > 2 && writerIndex != 2)
		readerIndex = 2;

	std::string argument = readerIndex != -1 ? tokens[readerIndex] : "";
	Writer* writer = Writer::createWriter(writerInfo, pipe, hasPipeWriter);

	return new WcCmd(Reader::createReader(argument, pipe, hasPipeReader), writer, tokens[1]);
}

Command* CommandFactory::createTr(const std::vector<std::string>& tokens, int readerIndex, int writerIndex,
	std::string writerInfo, bool hasPipeReader, bool hasPipeWriter, Pipe& pipe)
{
	std::string what = "", with = "", argument = "";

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

	Reader* reader = Reader::createReader(argument, pipe, hasPipeReader);
	Writer* writer = Writer::createWriter(writerInfo, pipe, hasPipeWriter);

	return new TrCmd(reader, writer, what, with);
}

Command* CommandFactory::createHead(const std::vector<std::string>& tokens, int readerIndex, int writerIndex,
	std::string writerInfo, bool hasPipeReader, bool hasPipeWriter, Pipe& pipe)
{
	if (tokens[1].size() < 3 || tokens[1][0] != '-' || tokens[1][1] != 'n'
		|| tokens[1].size() > 12 || !Utility::isInteger(tokens[1].substr(2)))
		throw InvalidArgumentException();

	if (readerIndex == -1 && tokens.size() > 2 && writerIndex != 2)
		readerIndex = 2;

	std::string argument = readerIndex != -1 ? tokens[readerIndex] : "";
	Reader* reader = Reader::createReader(argument, pipe, hasPipeReader);
	Writer* writer = Writer::createWriter(writerInfo, pipe, hasPipeWriter);

	return new HeadCmd(reader, writer, tokens[1]);
}

Command* CommandFactory::createBatch(const std::vector<std::string>& tokens, int readerIndex, int writerIndex, std::string writerInfo, bool hasPipeReader, bool hasPipeWriter, Pipe& pipe)
{
	if (readerIndex == -1 && writerIndex != 1)
		readerIndex = 1;

	std::string argument = readerIndex < tokens.size() && readerIndex != -1 ? tokens[readerIndex] : "";

	Writer* writer = !hasPipeWriter && writerInfo == "" ? nullptr : Writer::createWriter(writerInfo, pipe, hasPipeWriter);

	return new BatchCmd(Reader::createReader(argument, pipe, hasPipeReader), writer);
}

Command* CommandFactory::createCls()
{
	return new ClsCmd();
}




/*
Command* CommandFactory::createCommand(const std::vector<std::string>& tokens, std::vector<Tokenizer::TokenType>& vt, bool hasPipeReader, bool hasPipeWriter, Pipe& pipe)
{
	if (tokens.size() == 0)
		throw NoInputException();

	int writerIndex = Tokenizer::indexOfTokenType(vt, Tokenizer::TokenType::OStream);
	int readerIndex = Tokenizer::indexOfTokenType(vt, Tokenizer::TokenType::IStream);
	std::string writerInfo = (writerIndex != -1 ? tokens[writerIndex] : "");

	if (tokens[0] == "cls")
	{
		return new ClsCmd();
	}

	if (tokens[0] == "time")
	{
		return new TimeCmd(Writer::createWriter(writerInfo, pipe, hasPipeWriter));
	}

	if (tokens[0] == "date")
	{
		return new DateCmd(Writer::createWriter(writerInfo, pipe, hasPipeWriter));
	}

	if (tokens[0] == "touch")
	{
		if (Utility::fileExists(tokens[1]))
			throw FileAlreadyExistsException(tokens[1]);

		return new TouchCmd(Reader::createReader("\"" + tokens[1] + "\"", pipe));
	}

	if (tokens[0] == "truncate")
	{
		if (!Utility::fileExists(tokens[1]))
			throw FileNotFoundException(tokens[1]);

		return new TruncateCmd(Reader::createReader("\"" + tokens[1] + "\"", pipe));
	}

	if (tokens[0] == "rm")
	{
		if (!Utility::fileExists(tokens[1]))
			throw FileNotFoundException(tokens[1]);

		return new RmCmd(Reader::createReader("\"" + tokens[1] + "\"", pipe));
	}

	if (tokens[0] == "prompt")
	{
		return new PromptCmd(Reader::createReader(tokens[1], pipe));
	}

	if (tokens[0] == "echo")
	{
		if (readerIndex == -1 && writerIndex != 1)
			readerIndex = 1;

		std::string argument = readerIndex < tokens.size() && readerIndex != -1 ? tokens[readerIndex] : "";

		return new EchoCmd(Reader::createReader(argument, pipe, hasPipeReader),
			Writer::createWriter(writerInfo, pipe, hasPipeWriter));
	}

	if (tokens[0] == "batch")
	{
		if (readerIndex == -1 && writerIndex != 1)
			readerIndex = 1;

		std::string argument = readerIndex < tokens.size() && readerIndex != -1 ? tokens[readerIndex] : "";

		Writer* writer = !hasPipeWriter && writerInfo == "" ? nullptr : Writer::createWriter(writerInfo, pipe, hasPipeWriter);

		return new BatchCmd(Reader::createReader(argument, pipe, hasPipeReader), writer);
	}

	if (tokens[0] == "wc")
	{
		if (tokens[1] != "-w" && tokens[1] != "-c")
			throw InvalidArgumentException();

		if (readerIndex == -1 && tokens.size() > 2 && writerIndex != 2)
			readerIndex = 2;

		std::string argument = readerIndex != -1 ? tokens[readerIndex] : "";

		return new WcCmd
		(Reader::createReader(argument, pipe, hasPipeReader), Writer::createWriter(writerInfo, pipe, hasPipeWriter), tokens[1]);
	}

	if (tokens[0] == "head")
	{
		if (tokens[1][0] != '-' || tokens[1][1] != 'n' || tokens[1].size() < 3
			|| tokens[1].size() > 6 || !Utility::isInteger(tokens[1].substr(2)))
			throw InvalidArgumentException();

		if (readerIndex == -1 && tokens.size() > 2 && writerIndex != 2)
			readerIndex = 2;

		std::string argument = readerIndex != -1 ? tokens[readerIndex] : "";

		return new HeadCmd
		(Reader::createReader(argument, pipe, hasPipeReader), Writer::createWriter(writerInfo, pipe, hasPipeWriter), tokens[1]);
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

		return new TrCmd(Reader::createReader(argument, pipe, hasPipeReader),
			Writer::createWriter(writerInfo, pipe, hasPipeWriter), what, with);
	}

	throw NoInputException();
}



*/