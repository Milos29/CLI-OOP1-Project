#include "Writer.h"
#include "MyException.h"
#include "CLI.h"


#include <fstream>
#include <iostream>



Writer::Writer() {}

Writer::~Writer() {}

std::shared_ptr<Writer> Writer::createWriter(std::string outputName, bool isPipeWriter)
{
	if (isPipeWriter)
		return std::make_shared<PipeWriter>();
	
	if (outputName == "")
		return std::make_shared<ConsoleWriter>();
	
	bool shouldAppend = (outputName.find(">>") == 0);

	if (shouldAppend)
		outputName = outputName.substr(2);
	else if (outputName[0] == '>')
		outputName = outputName.substr(1);

	std::ifstream file(outputName);

	if (!file.is_open() && shouldAppend)
		throw FileNotFoundException(outputName);

	file.close();

	return std::make_shared<FileWriter>(outputName, shouldAppend);
}


FileWriter::FileWriter(std::string fileName, bool shouldAppend)
	:fileName(fileName),shouldAppend(shouldAppend) {}

void FileWriter::writeOutput(std::string output) const
{
	std::ios_base::openmode mode = shouldAppend ? std::ios::app : std::ios::out;
	std::ofstream file(fileName, mode);
	
	file << output;
	file.close();
}


ConsoleWriter::ConsoleWriter() {}

void ConsoleWriter::writeOutput(std::string output) const
{
	std::cout << output << '\n';
}


PipeWriter::PipeWriter() {}

void PipeWriter::writeOutput(std::string output) const
{
	CLI::getInstance().setPipeIO(output);
}
