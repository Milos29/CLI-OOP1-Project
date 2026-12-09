#ifndef CLI_h
#define CLI_h

#include <string>

class CLI
{
public:
    static CLI& getInstance();
    CLI(const CLI&) = delete;
    CLI& operator=(const CLI&) = delete;

    CLI(CLI&&) = delete;
    CLI& operator=(CLI&&) = delete;

    void setReadyPrompt(const std::string& readyPrompt);
    void run() const;
    void runOneCommand(const std::string& commandText) const;
    std::string runOneCommandAndGetErrors(const std::string& commandText) const;

private:
    CLI() = default;
    std::string readLine() const;
    std::string executeCommandLine(const std::string& commandText) const;

    static constexpr int MAX_LINE_LENGTH = 512;
    std::string readyPrompt = "$";
};

#endif // CLI_h