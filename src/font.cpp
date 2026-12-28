#include "font.h"
#include <iostream>
#include <fstream>

/** @brief Loads font atlas textures and glyph metrics from BMFont files.
 *  @param[in] pngPath Path pattern for the font atlas image pages.
 *  @param[in] fnt Path to the BMFont descriptor.
 */
Font::Font(std::string const pngPath, std::string const fnt)
{
    m_pngPath = pngPath;
    init(fnt);
}

/** @brief Returns the nominal font size from the BMFont descriptor.
 *  @return Font size in pixels.
 */
int Font::getSize() const
{
    return m_size;
}

/** @brief Returns the line spacing from the BMFont descriptor.
 *  @return Line height in pixels.
 */
int Font::getLineHeight() const
{
    return m_lineHeight;
}
/** @brief Returns the atlas texture for a font page.
 *  @param[in] page Atlas page index.
 *  @return Non-owning pointer to the requested page texture.
 */
const wolf::Texture *Font::getTexture(int page) const
{
    return m_pTextures.at(page).get();
}

/** @brief Loads atlas pages and per-character metrics from a descriptor.
 *  @param[in] file Path to the BMFont descriptor file.
 */
void Font::init(std::string file)
{
    std::ifstream readFile(file);
    // skip first 4 lines and extract important info
    for (size_t i = 0; i < 4; i++)
    {
        getline(readFile, file);
        std::string line = "lineHeight=";
        std::string::size_type index = file.find(line);
        if (index != std::string::npos) // if the specified string is found in the current line
        {
            line = file.substr(file.find(line) + line.length(), 3);
            line.erase(std::remove(line.begin(), line.end(), ' '), line.end()); // trim white spaces
            m_lineHeight = std::stoi(line);
        }

        line = "pages=";
        index = file.find(line);
        if (index != std::string::npos) // if the specified string is found in the current line
        {
            line = file.substr(file.find(line) + line.length(), 2);
            line.erase(std::remove(line.begin(), line.end(), ' '), line.end()); // trim white spaces
            m_pageCount = std::stoi(line);
        }

        line = "size=";
        index = file.find(line);
        if (index != std::string::npos) // if the specified string is found in the current line
        {
            line = file.substr(file.find(line) + line.length(), 3);
            line.erase(std::remove(line.begin(), line.end(), ' '), line.end()); // trim white spaces
            m_size = std::stoi(line);
        }
    }

    m_pTextures.reserve(m_pageCount);
    for (int i = 0; i < m_pageCount; i++)
    {
        m_pngPath[m_pngPath.length() - 5] = '0' + i;
        m_pTextures.emplace_back(wolf::TextureManager::CreateTexture(m_pngPath));
    }

    while (getline(readFile, file))
    {
        std::string delimiter = "char id=";

        std::string temp = file.substr(file.find(delimiter) + delimiter.length(), 5);
        temp.erase(std::remove(temp.begin(), temp.end(), ' '), temp.end()); // trim white spaces
        char ID = char(std::stoi(temp));

        delimiter = "x=";
        temp = file.substr(file.find(delimiter) + delimiter.length(), 5);
        temp.erase(std::remove(temp.begin(), temp.end(), ' '), temp.end());
        int x = std::stoi(temp);

        delimiter = "y=";
        temp = file.substr(file.find(delimiter) + delimiter.length(), 5);
        temp.erase(std::remove(temp.begin(), temp.end(), ' '), temp.end());
        int y = std::stoi(temp);

        delimiter = "width=";
        temp = file.substr(file.find(delimiter) + delimiter.length(), 5);
        temp.erase(std::remove(temp.begin(), temp.end(), ' '), temp.end());
        int width = std::stoi(temp);

        delimiter = "height=";
        temp = file.substr(file.find(delimiter) + delimiter.length(), 5);
        temp.erase(std::remove(temp.begin(), temp.end(), ' '), temp.end());
        int height = std::stoi(temp);

        delimiter = "xoffset=";
        temp = file.substr(file.find(delimiter) + delimiter.length(), 5);
        temp.erase(std::remove(temp.begin(), temp.end(), ' '), temp.end());
        int xoffset = std::stoi(temp);

        delimiter = "yoffset=";
        temp = file.substr(file.find(delimiter) + delimiter.length(), 5);
        temp.erase(std::remove(temp.begin(), temp.end(), ' '), temp.end());
        int yoffset = std::stoi(temp);

        delimiter = "xadvance=";
        temp = file.substr(file.find(delimiter) + delimiter.length(), 5);
        temp.erase(std::remove(temp.begin(), temp.end(), ' '), temp.end());
        int xadvance = std::stoi(temp);

        delimiter = "page=";
        temp = file.substr(file.find(delimiter) + delimiter.length(), 5);
        temp.erase(std::remove(temp.begin(), temp.end(), ' '), temp.end());
        int page = std::stoi(temp);

        FontGlyph fontGlyph = {m_pTextures[page].get(), x, y, width, height, xoffset, yoffset, xadvance, page};

        m_characters.insert(std::pair<char, FontGlyph>(ID, fontGlyph));
    }
    readFile.close();
}

/** @brief Looks up the metrics for a glyph.
 *  @param[in] character Character whose glyph metrics are requested.
 *  @return Atlas coordinates, offsets, advance, and page for the glyph.
 */
FontGlyph Font::getChar(char const character) const
{
    return m_characters.find(character)->second;
}