#include "Pipe.h"

Pipe::Pipe() :pipe("") {}

void Pipe::setPipeIO(const std::string& input)
{
	pipe = input;
}

std::string Pipe::getPipeIO() const
{
	return pipe;
}