
/**
 * @file
 * @brief Declares a key-based table for localized display strings.
 */
#pragma once
#include "../wolf/wolf.h"
#include <string>
#include <map>


/** @brief Loads and retrieves English or French strings by key. */
class TextTable
{
    public:
    TextTable();
    ~TextTable();

    void Load(std::string);
    void SetLanguage(std::string);
    std::string GetString(std::string) const;

    private:
    static std::map<std::string, std::string> english;
    static std::map<std::string, std::string> french;

    std::string greeting[2];
    std::string courseName[2];
    std::string language;
};