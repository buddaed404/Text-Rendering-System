/**
 * @file
 * @brief Declares text layout settings and the bitmap-text rendering box.
 */
#pragma once
#include "font.h"
#include "resourceDeleters.h"
#include <vector>
#include <memory>
#include <utility>

/** @brief Selects horizontal or vertical text alignment. */
enum alignment
{
    kAlignLeft = 0,
    kAlignRight,
    kAlignCenter,
    kAlignTop,
    kAlignVCenter,
    kAlignBottom,
};

/** @brief Stores a text-quad vertex position and atlas coordinates. */
struct Vertex
{
    float x, y, z, u, v;
};

/** @brief Builds and renders glyph quads within a fixed-size text area. */
class TextBox
{
public:
    TextBox(Font &font, std::string const, float const, float const);

    void update();
    void render(const glm::mat4 &viewMatrix, const glm::mat4 &projMatrix);

    void setPosition(const glm::vec3 &pos);
    void setHorizontalAlignment(alignment);
    void setVerticalAlignment(alignment);
    void setText(std::string);
    void setColor(glm::vec4);

    const glm::vec3 &getPosition() const { return m_pos; }
    float getWidth() const { return m_textBoxWidth; }
    float getHeight() const { return m_textBoxHeight; }

    void constructQuads(std::vector<std::vector<Vertex>> &, int) const;
    void init();
    int countPages() const;
    int calcLineLength(std::string const, int) const;
    int calcNumOfLines(std::string const) const;

private:
    std::vector<std::pair<int, int>> calcLineRanges(std::string const &) const;

    Font &m_font;
    std::string m_sentence;
    glm::vec3 m_pos = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec4 m_color = glm::vec4(1, 1, 1, 1);
    alignment m_hAlignment = kAlignLeft;
    alignment m_vAlignment = kAlignVCenter;

    std::vector<std::unique_ptr<wolf::VertexBuffer, text_rendering::detail::BufferDeleter>> m_pVertBuf;
    std::vector<std::unique_ptr<wolf::VertexDeclaration>> m_pDec;
    std::unique_ptr<wolf::Program, text_rendering::detail::ProgramDeleter> m_pProgram;

    int m_pageCount = 0;
    std::vector<int> m_pageCharCount;
    bool m_dirty = false;
    float m_textBoxWidth, m_textBoxHeight;
};