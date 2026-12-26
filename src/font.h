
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
struct s_font
{
    wolf::Texture *sheet;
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
    s_font getChar(char const) const;

private:
    std::map<char, s_font> characters;
    std::vector<std::unique_ptr<wolf::Texture, text_rendering::detail::TextureDeleter>> tex;
    std::string PNG;

    int pages = 0;
    int size = 0;
    int lineHeight = 0;
};