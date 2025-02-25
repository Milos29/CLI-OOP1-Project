#include "Parser.h"
#include "MyException.h"
#include "Command.h"
#include "Tokenizer.h"


typedef std::vector<std::string> vecStr;


std::vector<std::vector<Tokenizer::TokenType>> Parser::checkSyntax(const std::vector<std::vector<std::string>>& tokens)
{
	if (tokens.size() == 0)
		throw NoInputException();

	std::vector<std::vector<Tokenizer::TokenType>> vvt(tokens.size());

	for (int i = 0; i < tokens.size(); i++)
	{
		if(tokens[i].size()==0)
			throw NoInputException();
		
		const std::string& cmd = tokens[i][0];
		
		Command::CommandPipePosition cmdPipePosition = Command::commandPipePosition(cmd);

		if (cmdPipePosition == Command::CommandPipePosition::None)
			throw NoCommandException(cmd);

		if (cmdPipePosition == Command::CommandPipePosition::Only && tokens.size() != 1)
			throw CommandPipePositionException();

		if (cmdPipePosition == Command::CommandPipePosition::First && i != 0)
			throw CommandPipePositionException();
		
		if (cmdPipePosition == Command::CommandPipePosition::Last && i != tokens.size() - 1)
			throw CommandPipePositionException();

		std::vector<Tokenizer::TokenType>v = Tokenizer::tokenTypes(tokens[i]);
		vvt[i] = v;

		if (i != 0 && Tokenizer::hasTokenType(v, Tokenizer::TokenType::IStream))
			throw IStreamRedirectionException();

		if (i != tokens.size() - 1 && Tokenizer::hasTokenType(v, Tokenizer::TokenType::OStream))
			throw OStreamRedirectionException();
		

		if (cmd == "cls")
		{
			if (!Tokenizer::equals(v, vecStr{ "s" }))
				throw InvalidArgumentException();
		}

		else if ( cmd == "date" || cmd == "time")
		{
			if (!Tokenizer::equals(v, vecStr{ "s", "so" }))
				throw InvalidArgumentException();
		}

		else if (cmd == "prompt")
		{
			if (!Tokenizer::equals(v, vecStr{ "sl" }))
				throw InvalidArgumentException();
		}

		else if (cmd == "touch" || cmd == "truncate" || cmd == "rm")
		{
			if (!Tokenizer::equals(v, vecStr{ "ss" }))
				throw InvalidArgumentException();
		}

		else if (cmd == "echo")
		{
			if ((i == 0 && !Tokenizer::equals(v, vecStr{ "s", "s[lsio]","s[ls]o","s[io][io]" })) ||
				(i != 0 && !Tokenizer::equals(v, vecStr{ "s", "so" })))
				throw InvalidArgumentException();
		}

		else if (cmd == "batch")
		{
			if ((i == 0 && !Tokenizer::equals(v, vecStr{ "s", "s[lsi]" })) ||
				(i != 0 && !Tokenizer::equals(v, vecStr{ "s" })))
				throw InvalidArgumentException();
		}

		else if (cmd == "wc" || cmd == "head")
		{
			if ((i == 0 && !Tokenizer::equals(v, vecStr{ "sp","sp[lsio]","sp[ls]o","sp[io][io]" })) ||
				(i != 0 && !Tokenizer::equals(v, vecStr{ "sp","spo" })))
				throw InvalidArgumentException();
		}

		else if (cmd == "tr")
		{
			if ((i == 0 && !Tokenizer::equals(v, vecStr{ "sl","s[ls]l","sl[io]","s[ls]l[lo]","slli","sl[io][io]","s[sl]llo","sll[io][io]"})) ||
				(i != 0 && !Tokenizer::equals(v, vecStr{ "sl","sl[lo]","sllo" })))
				throw InvalidArgumentException();
		}
	}
	
	return vvt;
}
