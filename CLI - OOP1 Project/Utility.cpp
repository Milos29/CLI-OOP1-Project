#include "Utility.h"


int Utility::deleteFile(const std::string& fileName) {
    return std::remove(fileName.c_str());
}

void Utility::deleteFiles(const std::vector<std::string>& fileNames) {
    for (int i = 0; i < fileNames.size(); i++)
        std::remove(fileNames[i].c_str());
}

std::string Utility::getFileText(const std::string& fileName) {
    std::fstream file(fileName);
    std::ostringstream outputStringStream;

    outputStringStream << file.rdbuf();
    file.close();

    return outputStringStream.str();
}

void Utility::setFileText(const std::string& fileName, const std::string text) {
    std::ofstream f(fileName);
    f << text;
    f.close();
}

std::string Utility::replace(const std::string& s, const std::string& what, const std::string& with) {
    if (what.empty())
        return s;

    std::vector<int> indexes;
    int n = what.size(), index = 0, offset = 0;

    while ((index = s.find(what, offset)) != -1) {
        indexes.push_back(index);
        offset = index + n;
    }

    if (indexes.size() == 0)
        return s;

    indexes.push_back(s.size());
    std::string s1 = s.substr(0, indexes[0]);

    for (int i = 0; i < indexes.size() - 1; i++)
        s1 += with + s.substr(indexes[i] + n, indexes[i + 1] - indexes[i] - n);

    return s1;
}

bool Utility::fileExists(const std::string& fileName) {
    std::ifstream f(fileName);

    if (!f.is_open())
        return false;
    f.close();

    return true;
}

bool Utility::isInteger(const std::string& s) {
    if (s.size() == 0)
        return false;

    for (int i = 0; i < s.size(); i++) {
        if (s[i] < '0' || s[i]>'9')
            return false;
    }

    return true;
}

bool Utility::isCharacter(char c, const std::vector<char>& characters) {
    for (int i = 0; i < characters.size(); i++) {
        if (c == characters[i])
            return true;
    }

    return false;
}

void Utility::deleteCommands(std::vector<Command*>& commands) {
    for (int i = 0; i < commands.size(); i++) {
        delete commands[i];
        commands[i] = nullptr;
    }
}
