#include "textTable.h"
#include <iostream>
#include <fstream>

std::map<std::string, std::string> TextTable::english;
std::map<std::string, std::string> TextTable::french;

/** @brief Creates a text table using English as the default language. */
TextTable::TextTable()
{
    //default language
    language = "English";
}

TextTable::~TextTable()
{

}

/** @brief Loads keyed English and French strings from a tab-delimited file.
 *  @param[in] file Path to the text data file.
 */
void TextTable::Load(std::string file)
{
    std::ifstream readFile(file);
    int index;
    std::string sentence, type;

    getline(readFile, file); //skip first line
    
    while (getline(readFile, file))
    {
        type = file.substr(0, file.find("\t"));
        file.erase(0, file.find("\t")+1);
        sentence = file.substr(0, file.find("\t"));
        english.insert(std::pair<std::string, std::string>(type, sentence));

        file.erase(0, file.find("\t")+1);
        sentence = file.substr(0, file.find("\t"));
        french.insert(std::pair<std::string, std::string>(type, sentence)); 
    }

}

/** @brief Selects the language used for subsequent lookups.
 *  @param[in] inLanguage Language name to select.
 */
void TextTable::SetLanguage(std::string inLanguage)
{
    language = inLanguage;
}

/** @brief Retrieves a localized string by key.
 *  @param[in] string Key to look up in the selected language.
 *  @return Localized text associated with the key.
 */
std::string TextTable::GetString(std::string string) const
{
    if (language.compare("English") == 0)
    {
        return english.find(string)->second;
    }
    else
    {
        return french.find(string)->second;
    }  
}