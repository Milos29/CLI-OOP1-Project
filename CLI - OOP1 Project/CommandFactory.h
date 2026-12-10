#ifndef CommandFactory_h
#define CommandFactory_h


#include "Tokenizer.h"


#include <vector>
#include <string>

class Command;
class Pipe;


class CommandFactory
{
public:
	static Command* createCommand(const std::vector<std::string>& tokens, std::vector<Tokenizer::TokenType>& vt,
		bool hasPipeReader, bool hasPipeWriter, Pipe& pipe);

private:
	static Command* createEcho(const std::vector<std::string>& tokens, int readerIndex, int writerIndex,
		std::string writerInfo, bool hasPipeReader, bool hasPipeWriter, Pipe& pipe);
	static Command* createPrompt(const std::vector<std::string>& tokens, Pipe& pipe);
	static Command* createTime(std::string writerInfo, bool hasPipeWriter, Pipe& pipe);
	static Command* createDate(std::string writerInfo, bool hasPipeWriter, Pipe& pipe);
	static Command* createTouch(const std::vector<std::string>& tokens, Pipe& pipe);
	static Command* createTruncate(const std::vector<std::string>& tokens, Pipe& pipe);
	static Command* createRm(const std::vector<std::string>& tokens, Pipe& pipe);
	static Command* createWc(const std::vector<std::string>& tokens, int readerIndex, int writerIndex,
		std::string writerInfo, bool hasPipeReader, bool hasPipeWriter, Pipe& pipe);
	static Command* createTr(const std::vector<std::string>& tokens, int readerIndex, int writerIndex,
		std::string writerInfo, bool hasPipeReader, bool hasPipeWriter, Pipe& pipe);
	static Command* createHead(const std::vector<std::string>& tokens, int readerIndex, int writerIndex,
		std::string writerInfo, bool hasPipeReader, bool hasPipeWriter, Pipe& pipe);
	static Command* createBatch(const std::vector<std::string>& tokens, int readerIndex, int writerIndex,
		std::string writerInfo, bool hasPipeReader, bool hasPipeWriter, Pipe& pipe);
	static Command* createCls();
};


#endif // CommandFactory_h
