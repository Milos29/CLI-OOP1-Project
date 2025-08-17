#include "CLI.h"
#include "Command.h"
#include "MyException.h"
#include "Tokenizer.h"
#include "Utility.h"


#include <iostream>
#include<fstream>


std::string CLI::readLine() const
{
	std::string line = "";
	int i = 0;

	while (true)
	{
		char c;
		std::cin.get(c);

		if (c - 0 < 0)
		{
			std::cin.clear();
			continue;
		}

		if (std::cin.eof() || c == '\n' || c == 26)
		{
			std::cin.clear();
			break;
		}

		if (i < MAX_LINE_LENGTH)
		{
			line += c;
			i++;
		}
	}

	return line;
}

CLI& CLI::getInstance()
{
	static CLI cli;
	return cli;
}

void CLI::setReadyPrompt(const std::string& readyPrompt)
{
	this->readyPrompt = readyPrompt;
}

void CLI::setPipeIO(const std::string& input)
{
	pipeIO = input;
}

std::string CLI::getPipeIO()
{
	return pipeIO;
}

void CLI::run() const
{
	while (1)
	{
		std::cout << readyPrompt << " ";

		std::string commandText = readLine();

		runOneCommand(commandText);
	}
}

void CLI::runOneCommand(const std::string& commandText) const
{
	if (commandText == "exit")
		return;

	std::vector<Command*>commands;

	try
	{
		std::vector<std::vector<std::string>> tokens = Tokenizer::tokenize(commandText);
		std::vector<std::vector<Tokenizer::TokenType>> vvt = Tokenizer::checkSyntax(tokens);

		commands.resize(tokens.size(), nullptr);

		for (int i = 0; i < tokens.size(); i++)
			commands[i] = Command::createCommand(tokens[i], vvt[i], i != 0, i != tokens.size() - 1);

		for (int i = 0; i < commands.size(); i++)
			commands[i] ? commands[i]->proccessCommand() : throw std::exception();
	}

	catch (const MyException& e)
	{
		std::cout << e.what() << "\n";
	}

	catch (...)
	{
		std::cout << "Unknown error.\n";
	}

	Utility::deleteCommands(commands);
}

std::string CLI::runOneCommandAndGetErrors(const std::string& commandText) const
{
	if (commandText == "exit")
		return "";

	std::vector<Command*>commands;
	std::string errors = "";

	try
	{
		std::vector<std::vector<std::string>> tokens = Tokenizer::tokenize(commandText);
		std::vector<std::vector<Tokenizer::TokenType>> vvt = Tokenizer::checkSyntax(tokens);

		commands.resize(tokens.size(), nullptr);

		for (int i = 0; i < tokens.size(); i++)
			commands[i] = Command::createCommand(tokens[i], vvt[i], i != 0, i != tokens.size() - 1);

		for (int i = 0; i < commands.size(); i++)
			commands[i] ? commands[i]->proccessCommand() : throw std::exception();
	}

	catch (const MyException& e)
	{
		errors += e.what();
		errors.push_back('\n');
	}

	catch (...)
	{
		errors += "Unknown error.\n";
	}

	Utility::deleteCommands(commands);

	return errors;
}
