#include "Utility.h"

#include <cstdio>
#include <fstream>
#include <sstream>

int Utility::deleteFile(const std::string& fileName) {
    return std::remove(fileName.c_str());
}

void Utility::deleteFiles(const std::vector<std::string>& fileNames) {
    for (const std::string& fileName : fileNames)
        std::remove(fileName.c_str());
}

std::string Utility::getFileText(const std::string& fileName) {
    std::ifstream file(fileName);
    std::ostringstream outputStringStream;
    outputStringStream << file.rdbuf();
    return outputStringStream.str();
}

void Utility::setFileText(const std::string& fileName, const std::string& text) {
    std::ofstream f(fileName);
    f << text;
}

std::string Utility::replace(const std::string& s, const std::string& what, const std::string& with) {
    if (what.empty())
        return s;

    std::string result;
    size_t offset = 0;
    size_t index;

    while ((index = s.find(what, offset)) != std::string::npos) {
        result.append(s, offset, index - offset);
        result += with;
        offset = index + what.size();
    }

    result.append(s, offset, s.size() - offset);
    return result;
}

bool Utility::fileExists(const std::string& fileName) {
    std::ifstream f(fileName);
    return f.is_open();
}

bool Utility::isInteger(const std::string& s) {
    if (s.empty())
        return false;

    for (char c : s) {
        if (c < '0' || c > '9')
            return false;
    }

    return true;
}

bool Utility::isCharacter(char c, const std::vector<char>& characters) {
    for (char ch : characters) {
        if (c == ch)
            return true;
    }

    return false;
}