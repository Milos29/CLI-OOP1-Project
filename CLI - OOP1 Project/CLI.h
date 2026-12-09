#ifndef CLI_h
#define CLI_h

#include <string>

// Command Line Interface
class CLI
{
public:
    static CLI& getInstance();
    CLI(const CLI&) = delete;
    CLI& operator=(const CLI&) = delete;

    CLI(CLI&&) = delete;
    CLI& operator=(CLI&&) = delete;

    void setReadyPrompt(const std::string& readyPrompt);
    void setPipeIO(const std::string& input);
    std::string getPipeIO() const;

    void run() const;
    void runOneCommand(const std::string& commandText) const;
    std::string runOneCommandAndGetErrors(const std::string& commandText) const;

private:
    CLI() = default;
    std::string readLine() const;
    std::string executeCommandLine(const std::string& commandText) const;

    static constexpr int MAX_LINE_LENGTH = 512;
    std::string readyPrompt = "$";
    std::string pipeIO = "";
};

#endif // CLI_h