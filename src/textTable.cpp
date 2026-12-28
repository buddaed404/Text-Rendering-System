#include "textTable.h"
#include <iostream>
#include <fstream>

std::map<std::string, std::string> TextTable::s_english;
std::map<std::string, std::string> TextTable::s_french;

/** @brief Creates a text table using English as the default language. */
TextTable::TextTable()
{
    //default language
    m_language = "English";
}

TextTable::~TextTable()
{

}

/** @brief Loads keyed English and French strings from a tab-delimited file.
 *  @param[in] file Path to the text data file.
 */
void TextTable::load(std::string file)
{
    std::ifstream readFile(file);
    std::string sentence, type;

    getline(readFile, file); //skip first line
    
    while (getline(readFile, file))
    {
        type = file.substr(0, file.find("\t"));
        file.erase(0, file.find("\t")+1);
        sentence = file.substr(0, file.find("\t"));
        s_english.insert(std::pair<std::string, std::string>(type, sentence));

        file.erase(0, file.find("\t")+1);
        sentence = file.substr(0, file.find("\t"));
        s_french.insert(std::pair<std::string, std::string>(type, sentence)); 
    }

}

/** @brief Selects the language used for subsequent lookups.
 *  @param[in] languageName Language name to select.
 */
void TextTable::setLanguage(std::string languageName)
{
    m_language = languageName;
}

/** @brief Retrieves a localized string by key.
 *  @param[in] key Key to look up in the selected language.
 *  @return Localized text associated with the key.
 */
std::string TextTable::getString(std::string key) const
{
    if (m_language.compare("English") == 0)
    {
        return s_english.find(key)->second;
    }
    else
    {
        return s_french.find(key)->second;
    }  
}