#ifndef Utility_h
#define Utility_h

#include <string>
#include <vector>
#include <fstream>
#include <sstream>

class Command;

class Utility
{
public:
    Utility() = delete;

    static int deleteFile(const std::string& fileName);
    static void deleteFiles(const std::vector<std::string>& fileNames);
    static bool fileExists(const std::string& fileName);
    static std::string getFileText(const std::string& fileName);
    static void setFileText(const std::string& fileName, const std::string text);
    static std::string replace(const std::string& s, const std::string& what, const std::string& with);
    static bool isInteger(const std::string& s);
    static bool isCharacter(char c, const std::vector<char>& characters);
    static void deleteCommands(std::vector<Command*>& commands);
};


#endif // Utility_h