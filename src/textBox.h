/**
 * @file
 * @brief Declares text layout settings and the bitmap-text rendering box.
 */
#pragma once
#include "font.h"
#include "resourceDeleters.h"
#include <vector>
#include <memory>

/** @brief Selects horizontal or vertical text alignment. */
enum alignment
{
    AL_left = 0,
    AL_right,
    AL_center,
    AL_top,
    AL_Vcenter,
    AL_bottom,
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
    TextBox(Font *const, std::string const, float const, float const);

    void update();
    void render(const glm::mat4 &viewMatrix, const glm::mat4 &projMatrix);

    void setPosition(const glm::vec3 &pos);
    void SetHorizontalAlignment(alignment);
    void SetVerticalAlignment(alignment);
    void SetText(std::string);
    void SetColor(glm::vec4);

    void _ConstructQuads(std::vector<std::vector<Vertex>> &, int) const;
    void _init();
    int _CountPages() const;
    int _CalcLineLength(std::string const, int) const;
    int _CalcNumOfLines(std::string const) const;

private:
    Font *font;
    std::string sentence;
    glm::vec3 pos = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec4 color = glm::vec4(1, 1, 1, 1);
    alignment hAlignment = AL_left;
    alignment vAlignment = AL_Vcenter;

    std::vector<std::unique_ptr<wolf::VertexBuffer, text_rendering::detail::BufferDeleter>> vertBuf;
    std::vector<std::unique_ptr<wolf::VertexDeclaration>> dec;
    std::unique_ptr<wolf::Program, text_rendering::detail::ProgramDeleter> program;

    int pagecount = 0;
    std::vector<int> pageCharCount;
    bool dirty = false;
    float textBoxWidth, textBoxHeight;
};