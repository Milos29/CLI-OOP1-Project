#ifndef CLI_h
#define CLI_h


#include <string>


// Command Line Interface
class CLI
{
public:
	static CLI& getInstance();
	void setReadyPrompt(const std::string& readyPrompt);
	void setPipeIO(const std::string& input);
	std::string getPipeIO();
	void run() const;
	void runOneCommand(const std::string& commandText) const;
	std::string runOneCommandAndGetErrors(const std::string& commandText) const;

private:
	std::string readLine() const;

	const int MAX_LINE_LENGTH = 512;
	std::string readyPrompt = "$";
	std::string pipeIO = "";
};


#endif // CLI_h

