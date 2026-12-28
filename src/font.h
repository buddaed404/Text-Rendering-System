
/**
 * @file
 * @brief Declares BMFont glyph metrics and font-atlas access.
 */
#pragma once
#include "../wolf/wolf.h"
#include <map>
#include <vector>
#include <string>
#include <memory>
#include "resourceDeleters.h"

/** @brief Stores atlas coordinates and layout metrics for one glyph. */
struct FontGlyph
{
    wolf::Texture *pSheet;
    int x, y, width, height, xoffset, yoffset, xadvance, page;
};

/** @brief Loads BMFont metadata and provides glyph and atlas lookups. */
class Font
{
public:
    Font(std::string const, std::string const);

    void init(std::string);

    int getSize() const;
    int getLineHeight() const;
    const wolf::Texture *getTexture(int page) const;
    FontGlyph getChar(char const) const;

private:
    std::map<char, FontGlyph> m_characters;
    std::vector<std::unique_ptr<wolf::Texture, text_rendering::detail::TextureDeleter>> m_pTextures;
    std::string m_pngPath;

    int m_pageCount = 0;
    int m_size = 0;
    int m_lineHeight = 0;
};