#include "textBox.h"
#include "font.h"
#include <utility>

using BufferHandle = std::unique_ptr<wolf::VertexBuffer, text_rendering::detail::BufferDeleter>;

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

/** @brief Rebuilds glyph geometry and GPU buffers for the current text. */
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
    int cursorX = 0;

    for (i; i < sentence.length(); i++)
    {
        if (cursorX + m_font.getChar(sentence[i]).xadvance > m_textBoxWidth)
        {
            return cursorX;
        }
        cursorX += m_font.getChar(sentence[i]).xadvance;
    }

    return cursorX;
}

/** @brief Counts the wraps required to fit the text within the box width.
 *  @param[in] sentence Text to measure.
 *  @return Number of line breaks required by the current width.
 */
int TextBox::calcNumOfLines(std::string const sentence) const
{
    int lines = 0;
    float cursorX = 0;

    for (int i = 0; i < sentence.length(); i++)
    {
        if (cursorX + m_font.getChar(sentence[i]).xadvance > m_textBoxWidth)
        {
            lines++;
            cursorX = 0;
        }
        cursorX += m_font.getChar(sentence[i]).xadvance;
    }

    return lines;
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

/** @brief Writes positioned glyph quads into the per-page vertex arrays. */
void TextBox::constructQuads(std::vector<std::vector<Vertex>> &vertices, int pageCount) const
{
    int lineLength;
    float cursorX;
    float cursorY;
    float lineHeight = m_font.getLineHeight();

    std::vector<int> pindex(pageCount, 0);
    Vertex *vArray;

    // left horizontal alignment
    if (m_hAlignment == kAlignLeft)
    {
        cursorX = 0;
    }
    // right horizontal alignment
    else if (m_hAlignment == kAlignRight)
    {
        lineLength = calcLineLength(m_sentence, 0);
        cursorX = m_textBoxWidth - lineLength;
    }
    // centered horizontal alignment
    else
    {
        lineLength = calcLineLength(m_sentence, 0);
        cursorX = m_textBoxWidth / 2 - lineLength / 2;
    }

    // top down vertical alignment
    if (m_vAlignment == kAlignTop)
    {
        cursorY = m_textBoxHeight - m_font.getSize();
    }
    // centered vertical alignment
    else if (m_vAlignment == kAlignVCenter)
    {
        cursorY = (m_textBoxHeight - (calcNumOfLines(m_sentence) - lineHeight)) / 2;
    }
    // bottom down vertical alignment
    else if (m_vAlignment == kAlignBottom)
    {
        cursorY = calcNumOfLines(m_sentence) * lineHeight;
    }

    // position quads vertices
    for (int i = 0; i < m_sentence.length(); i++)
    {
        float u = static_cast<float>(m_font.getChar(m_sentence[i]).x);
        float v = static_cast<float>(m_font.getChar(m_sentence[i]).y);
        float width = static_cast<float>(m_font.getChar(m_sentence[i]).width);
        float height = static_cast<float>(m_font.getChar(m_sentence[i]).height);
        float xoffset = static_cast<float>(m_font.getChar(m_sentence[i]).xoffset);
        float yoffset = 0;
        int page = m_font.getChar(m_sentence[i]).page % pageCount;

        // adjust height specifically for problematic letters
        if (m_sentence[i] == 'g' || m_sentence[i] == 'j' || m_sentence[i] == 'p' || m_sentence[i] == 'q' || m_sentence[i] == 'y')
        {
            yoffset = static_cast<float>(-m_font.getChar(m_sentence[i]).yoffset / 2);
        }

        if (cursorX + m_font.getChar(m_sentence[i]).xadvance > m_textBoxWidth)
        {
            switch (m_hAlignment)
            {
            case kAlignRight:
                lineLength = calcLineLength(m_sentence, i);
                cursorX = m_textBoxWidth - lineLength;
                cursorY -= lineHeight;
                break;

            case kAlignCenter:
                lineLength = calcLineLength(m_sentence, i);
                cursorX = m_textBoxWidth / 2 - lineLength / 2;
                cursorY -= lineHeight;
                break;

            default:
                cursorX = 0;
                cursorY -= lineHeight;
            }
        }

        vArray = vertices[page].data();

        vArray[pindex[page]++] = {cursorX + xoffset, cursorY + yoffset, 0, u / 255, (v + height) / 255};                   // bottom left
        vArray[pindex[page]++] = {cursorX + xoffset, cursorY + height + yoffset, 0, u / 255, v / 255};                     // top left
        vArray[pindex[page]++] = {cursorX + width + xoffset, cursorY + height + yoffset, 0, (u + width) / 255, v / 255};   // top right
        vArray[pindex[page]++] = {cursorX + width + xoffset, cursorY + height + yoffset, 0, (u + width) / 255, v / 255};   // top right
        vArray[pindex[page]++] = {cursorX + width + xoffset, cursorY + yoffset, 0, (u + width) / 255, (v + height) / 255}; // bottom right
        vArray[pindex[page]++] = {cursorX + xoffset, cursorY + yoffset, 0, u / 255, (v + height) / 255};                   // bottom left

        cursorX += m_font.getChar(m_sentence[i]).xadvance;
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