#ifndef Parser_h
#define Parser_h


#include "Tokenizer.h"


#include<iostream>
#include <string>
#include <vector>


class Parser
{
public:
	static std::vector<std::vector<Tokenizer::TokenType>> checkSyntax(std::vector<std::vector<std::string>> tokens);
};


#endif // Parser_h
