#include "Writer.h"
#include "MyException.h"
#include "CLI.h"


#include <fstream>
#include <iostream>



Writer::Writer() {}

Writer::~Writer() {}

Writer* Writer::createWriter(std::string outputName, bool isPipeWriter)
{
	if (isPipeWriter)
		return new PipeWriter();
	
	if (outputName == "")
		return new ConsoleWriter();
	
	bool shouldAppend = (outputName.find(">>") == 0);

	if (shouldAppend)
		outputName = outputName.substr(2);
	else if (outputName[0] == '>')
		outputName = outputName.substr(1);

	std::ifstream file(outputName);

	if (!file.is_open() && shouldAppend)
		throw FileNotFoundException(outputName);

	file.close();

	return new FileWriter(outputName, shouldAppend);
}


FileWriter::FileWriter(std::string fileName, bool shouldAppend)
	:fileName(fileName),shouldAppend(shouldAppend) {}

void FileWriter::writeOutput(const std::string& output) const
{
	std::ios_base::openmode mode = shouldAppend ? std::ios::app : std::ios::out;
	std::ofstream file(fileName, mode);
	
	file << output;
	file.close();
}


ConsoleWriter::ConsoleWriter() {}

void ConsoleWriter::writeOutput(const std::string& output) const
{
	std::cout << output << '\n';
}

void ConsoleWriter::write(const std::string& output) const
{
	std::cout << output;
}


PipeWriter::PipeWriter() {}

void PipeWriter::writeOutput(const std::string& output) const
{
	CLI::getInstance().setPipeIO(output);
}
