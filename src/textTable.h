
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

    void load(std::string);
    void setLanguage(std::string);
    std::string getString(std::string) const;

    private:
    static std::map<std::string, std::string> s_english;
    static std::map<std::string, std::string> s_french;

    std::string m_greeting[2];
    std::string m_courseName[2];
    std::string m_language;
};