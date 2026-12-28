#include "textBox.h"
#include "font.h"
#include <algorithm>
#include <cctype>
#include <utility>

using BufferHandle = std::unique_ptr<wolf::VertexBuffer, text_rendering::detail::BufferDeleter>;

namespace
{
constexpr float kHorizontalPadding = 8.0f;
constexpr float kVerticalPadding = 4.0f;

bool isWhitespace(char character)
{
    return std::isspace(static_cast<unsigned char>(character)) != 0;
}
}

/** @brief Creates a text box using the supplied font and dimensions.
 *  @param[in] font Font metrics and atlas used to render the text.
 *  @param[in] str Initial text to lay out.
 *  @param[in] width Text box width in pixels.
 *  @param[in] height Text box height in pixels.
 */
TextBox::TextBox(Font &font, const std::string str, const float width, const float height)
    : m_font(font)
{
    // Only init if not already done
    if (!m_pProgram)
    {
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);

        m_sentence = str;
        m_textBoxWidth = width;
        m_textBoxHeight = height;

        init();

        m_pProgram.reset(wolf::ProgramManager::CreateProgram("data/textBox.vsh", "data/textBox.fsh"));
    }
}

/** @brief Rebuilds character geometry and GPU buffers for the current text. */
void TextBox::init()
{
    const int newPageCount = countPages();
    std::vector<int> newPageCharCount(newPageCount, 0);

    for (char character : m_sentence)
    {
        int page = m_font.getChar(character).page % newPageCount;
        newPageCharCount[page]++;
    }

    std::vector<std::vector<Vertex>> newVertices(newPageCount);
    for (int i = 0; i < newPageCount; i++)
    {
        newVertices[i].resize(6 * newPageCharCount[i]);
    }

    constructQuads(newVertices, newPageCount);

    std::vector<BufferHandle> newVertBuf;
    std::vector<std::unique_ptr<wolf::VertexDeclaration>> newDec;
    newVertBuf.reserve(newPageCount);
    newDec.reserve(newPageCount);

    for (int i = 0; i < newPageCount; i++)
    {
        newVertBuf.emplace_back(wolf::BufferManager::CreateVertexBuffer(
            newVertices[i].data(), static_cast<unsigned int>(newVertices[i].size() * sizeof(Vertex))));

        auto declaration = std::make_unique<wolf::VertexDeclaration>();
        declaration->Begin();
        declaration->AppendAttribute(wolf::AT_Position, 3, wolf::CT_Float);
        declaration->AppendAttribute(wolf::AT_TexCoord1, 2, wolf::CT_Float);
        declaration->SetVertexBuffer(newVertBuf.back().get());
        declaration->End();
        newDec.push_back(std::move(declaration));
    }

    m_pDec = std::move(newDec);
    m_pVertBuf = std::move(newVertBuf);
    m_pageCharCount = std::move(newPageCharCount);
    m_pageCount = newPageCount;
}

/** @brief Sets horizontal alignment and marks the layout for rebuilding.
 *  @param[in] alignment Horizontal alignment to use.
 */
void TextBox::setHorizontalAlignment(alignment alignment)
{
    m_hAlignment = alignment;
    m_dirty = true;
}

/** @brief Sets vertical alignment and marks the layout for rebuilding.
 *  @param[in] alignment Vertical alignment to use.
 */
void TextBox::setVerticalAlignment(alignment alignment)
{
    m_vAlignment = alignment;
    m_dirty = true;
}

/** @brief Counts the distinct atlas pages used by the current text. */
int TextBox::countPages() const
{
    std::string pages = "";
    int count = 0;

    for (int i = 0; i < m_sentence.length(); i++)
    {
        std::string temp = std::to_string(m_font.getChar(m_sentence[i]).page);
        if (pages.find(temp) == std::string::npos)
        {
            count++;
            pages += temp;
        }
    }

    return count;
}

/** @brief Sets the text box's world-space position.
 *  @param[in] pos Position to apply.
 */
void TextBox::setPosition(const glm::vec3 &pos)
{
    m_pos = pos;
}

/** @brief Sets the tint color applied while rendering the text.
 *  @param[in] color RGBA color multiplier.
 */
void TextBox::setColor(glm::vec4 color)
{
    m_color = color;
}

/** @brief Measures the text from a starting character up to the box width.
 *  @param[in] sentence Text to measure.
 *  @param[in] i Index of the first character to measure.
 *  @return Measured line length in pixels.
 */
int TextBox::calcLineLength(std::string const sentence, int i) const
{
    if (i < 0 || i >= static_cast<int>(sentence.length()))
    {
        return 0;
    }

    const auto lines = calcLineRanges(sentence.substr(i));
    if (lines.empty())
    {
        return 0;
    }

    int lineLength = 0;
    for (int character = lines.front().first; character < lines.front().second; ++character)
    {
        lineLength += m_font.getChar(sentence[i + character]).xadvance;
    }
    return lineLength;
}

/** @brief Calculates character ranges using word wrapping within the padded box width. */
std::vector<std::pair<int, int>> TextBox::calcLineRanges(std::string const &sentence) const
{
    // Keep wrapping inside the same horizontal inset used when placing characters.
    const int availableWidth = std::max(0, static_cast<int>(m_textBoxWidth - 2.0f * kHorizontalPadding));
    std::vector<std::pair<int, int>> lines;
    int start = 0;

    while (start < static_cast<int>(sentence.length()))
    {
        // A wrap consumes its separating whitespace rather than indenting the next line.
        while (start < static_cast<int>(sentence.length()) && isWhitespace(sentence[start]))
        {
            ++start;
        }
        if (start == static_cast<int>(sentence.length()))
        {
            break;
        }

        int cursorX = 0;
        int lastWhitespace = -1;
        int character = start;
        for (; character < static_cast<int>(sentence.length()); ++character)
        {
            const int advance = m_font.getChar(sentence[character]).xadvance;
            if (cursorX + advance > availableWidth)
            {
                // Prefer the last word boundary that still fits on this line.
                if (lastWhitespace >= start)
                {
                    lines.emplace_back(start, lastWhitespace);
                    start = lastWhitespace + 1;
                    break;
                }
                // If no word boundary fits, split this overlong word; always consume
                // at least one character when a single character exceeds the box.
                if (character > start)
                {
                    lines.emplace_back(start, character);
                    start = character;
                }
                else
                {
                    lines.emplace_back(character, character + 1);
                    start = character + 1;
                }
                break;
            }

            cursorX += advance;
            if (isWhitespace(sentence[character]))
            {
                lastWhitespace = character;
            }
        }

        if (character == static_cast<int>(sentence.length()))
        {
            int end = character;
            while (end > start && isWhitespace(sentence[end - 1]))
            {
                --end;
            }
            if (end > start)
            {
                lines.emplace_back(start, end);
            }
            break;
        }
    }

    return lines;
}

/** @brief Counts the wraps required to fit the text within the box width.
 *  @param[in] sentence Text to measure.
 *  @return Number of line breaks required by the current width.
 */
int TextBox::calcNumOfLines(std::string const sentence) const
{
    const auto lines = calcLineRanges(sentence);
    return lines.empty() ? 0 : static_cast<int>(lines.size()) - 1;
}

/** @brief Replaces the text and marks the layout dirty when it changes.
 *  @param[in] line New text to display.
 */
void TextBox::setText(std::string line)
{
    if (m_sentence != line)
    {
        m_dirty = true;
        m_sentence = line;
    }
}

/** @brief Writes positioned character quads into the per-page vertex arrays. */
void TextBox::constructQuads(std::vector<std::vector<Vertex>> &vertices, int pageCount) const
{
    const auto lines = calcLineRanges(m_sentence);
    const float lineHeight = static_cast<float>(m_font.getLineHeight());
    const float availableWidth = std::max(0.0f, m_textBoxWidth - 2.0f * kHorizontalPadding);
    std::vector<int> pindex(pageCount, 0);

    if (lines.empty())
    {
        return;
    }

    float contentTop = -lineHeight;
    float contentBottom = 0.0f;
    bool hasVisibleCharacter = false;
    for (size_t line = 0; line < lines.size(); ++line)
    {
        for (int i = lines[line].first; i < lines[line].second; ++i)
        {
            if (isWhitespace(m_sentence[i]))
            {
                continue;
            }

            const auto character = m_font.getChar(m_sentence[i]);
            // BMFont yoffset is measured down from the line's top edge.
            const float top = -static_cast<float>(line) * lineHeight + lineHeight - character.yoffset;
            const float bottom = top - character.height;
            contentTop = hasVisibleCharacter ? std::max(contentTop, top) : top;
            contentBottom = hasVisibleCharacter ? std::min(contentBottom, bottom) : bottom;
            hasVisibleCharacter = true;
        }
    }

    float firstLineY;
    // Align the actual character bounds (not the font's nominal line boxes) to the
    // requested edge or center, so descenders remain inside the text box.
    if (m_vAlignment == kAlignTop)
    {
        firstLineY = m_textBoxHeight - kVerticalPadding - contentTop;
    }
    else if (m_vAlignment == kAlignBottom)
    {
        firstLineY = kVerticalPadding - contentBottom;
    }
    else
    {
        firstLineY = (m_textBoxHeight - (contentTop - contentBottom)) / 2.0f - contentBottom;
    }

    for (size_t line = 0; line < lines.size(); ++line)
    {
        int lineLength = 0;
        for (int i = lines[line].first; i < lines[line].second; ++i)
        {
            lineLength += m_font.getChar(m_sentence[i]).xadvance;
        }

        float cursorX = kHorizontalPadding;
        if (m_hAlignment == kAlignRight)
        {
            cursorX += availableWidth - lineLength;
        }
        else if (m_hAlignment != kAlignLeft)
        {
            cursorX += (availableWidth - lineLength) / 2.0f;
        }

        const float lineY = firstLineY - static_cast<float>(line) * lineHeight;
        for (int i = lines[line].first; i < lines[line].second; ++i)
        {
            const auto character = m_font.getChar(m_sentence[i]);
            const float u = static_cast<float>(character.x);
            const float v = static_cast<float>(character.y);
            const float width = static_cast<float>(character.width);
            const float height = static_cast<float>(character.height);
            const float left = cursorX + character.xoffset;
            // Convert the top-down BMFont offset to this box's bottom-up coordinates.
            const float top = lineY + lineHeight - character.yoffset;
            const float bottom = top - height;
            const int page = character.page % pageCount;
            Vertex *vArray = vertices[page].data();

            vArray[pindex[page]++] = {left, bottom, 0, u / 255, (v + height) / 255};						// bottom left
            vArray[pindex[page]++] = {left, top, 0, u / 255, v / 255};									    // top left
            vArray[pindex[page]++] = {left + width, top, 0, (u + width) / 255, v / 255};					// top right
            vArray[pindex[page]++] = {left + width, top, 0, (u + width) / 255, v / 255};					// top right
            vArray[pindex[page]++] = {left + width, bottom, 0, (u + width) / 255, (v + height) / 255};		// bottom right
            vArray[pindex[page]++] = {left, bottom, 0, u / 255, (v + height) / 255};						// bottom left

            cursorX += character.xadvance;
        }
    }
}

/** @brief Rebuilds text geometry when a setter has invalidated the layout. */
void TextBox::update()
{
    if (m_dirty)
    {
        init();
        m_dirty = false;
    }
}

/** @brief Draws the text box using the supplied view and projection matrices.
 *  @param[in] viewMatrix Camera view transform.
 *  @param[in] projMatrix Projection transform.
 */
void TextBox::render(const glm::mat4 &viewMatrix, const glm::mat4 &projMatrix)
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glm::mat4 worldMatrix = glm::scale(glm::vec3(1, 1, 1));
    worldMatrix = glm::translate(m_pos) * worldMatrix;

    // Bind Uniforms
    m_pProgram->SetUniform("projection", projMatrix);
    m_pProgram->SetUniform("view", viewMatrix);
    m_pProgram->SetUniform("world", worldMatrix);
    m_pProgram->SetUniform("color", m_color);
    m_pProgram->SetUniform("texture1", 0);

    //  Use shader program.
    m_pProgram->Bind();

    for (int i = 0; i < m_pageCount; i++)
    {
        if (m_pageCount < 2)
        {
            int page = m_font.getChar(m_sentence[0]).page;
            m_font.getTexture(page)->Bind();
        }
        else
        {
            m_font.getTexture(i)->Bind();
        }

        m_pDec[i]->Bind();
        glDrawArrays(GL_TRIANGLES, 0, 6 * m_pageCharCount[i]);
    }
}