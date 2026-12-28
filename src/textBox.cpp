#include "textBox.h"
#include "font.h"
#include <utility>

using BufferHandle = std::unique_ptr<wolf::VertexBuffer, text_rendering::detail::BufferDeleter>;

/** @brief Creates a text box using the supplied font and dimensions.
 *  @param[in] inFont Font metrics and atlas used to render the text.
 *  @param[in] str Initial text to lay out.
 *  @param[in] width Text box width in pixels.
 *  @param[in] height Text box height in pixels.
 */
TextBox::TextBox(Font *const inFont, const std::string str, const float width, const float height)
{
    // Only init if not already done
    if (!program)
    {
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);

        sentence = str;
        font = inFont;
        textBoxWidth = width;
        textBoxHeight = height;

        _init();

        program.reset(wolf::ProgramManager::CreateProgram("data/textBox.vsh", "data/textBox.fsh"));
    }
}

/** @brief Rebuilds glyph geometry and GPU buffers for the current text. */
void TextBox::_init()
{
    const int newPageCount = _CountPages();
    std::vector<int> newPageCharCount(newPageCount, 0);

    for (char character : sentence)
    {
        int page = font->getChar(character).page % newPageCount;
        newPageCharCount[page]++;
    }

    std::vector<std::vector<Vertex>> newVertices(newPageCount);
    for (int i = 0; i < newPageCount; i++)
    {
        newVertices[i].resize(6 * newPageCharCount[i]);
    }

    _ConstructQuads(newVertices, newPageCount);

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

    dec = std::move(newDec);
    vertBuf = std::move(newVertBuf);
    pageCharCount = std::move(newPageCharCount);
    pagecount = newPageCount;
}

/** @brief Sets horizontal alignment and marks the layout for rebuilding.
 *  @param[in] inAlign Horizontal alignment to use.
 */
void TextBox::SetHorizontalAlignment(alignment inAlign)
{
    hAlignment = inAlign;
    dirty = true;
}

/** @brief Sets vertical alignment and marks the layout for rebuilding.
 *  @param[in] inAlign Vertical alignment to use.
 */
void TextBox::SetVerticalAlignment(alignment inAlign)
{
    vAlignment = inAlign;
    dirty = true;
}

/** @brief Counts the distinct atlas pages used by the current text. */
int TextBox::_CountPages() const
{
    std::string pages = "";
    int count = 0;

    for (int i = 0; i < sentence.length(); i++)
    {
        std::string temp = std::to_string(font->getChar(sentence[i]).page);
        if (pages.find(temp) == std::string::npos)
        {
            count++;
            pages += temp;
        }
    }

    return count;
}

/** @brief Sets the text box's world-space position.
 *  @param[in] inPos Position to apply.
 */
void TextBox::setPosition(const glm::vec3 &inPos)
{
    pos = inPos;
}

/** @brief Sets the tint color applied while rendering the text.
 *  @param[in] inColor RGBA color multiplier.
 */
void TextBox::SetColor(glm::vec4 inColor)
{
    color = inColor;
}

/** @brief Measures the text from a starting character up to the box width.
 *  @param[in] sentence Text to measure.
 *  @param[in] i Index of the first character to measure.
 *  @return Measured line length in pixels.
 */
int TextBox::_CalcLineLength(std::string const sentence, int i) const
{
    int cursorX = 0;

    for (i; i < sentence.length(); i++)
    {
        if (cursorX + font->getChar(sentence[i]).xadvance > textBoxWidth)
        {
            return cursorX;
        }
        cursorX += font->getChar(sentence[i]).xadvance;
    }

    return cursorX;
}

/** @brief Counts the wraps required to fit the text within the box width.
 *  @param[in] sentence Text to measure.
 *  @return Number of line breaks required by the current width.
 */
int TextBox::_CalcNumOfLines(std::string const sentence) const
{
    int lines = 0;
    float cursorX = 0;

    for (int i = 0; i < sentence.length(); i++)
    {
        if (cursorX + font->getChar(sentence[i]).xadvance > textBoxWidth)
        {
            lines++;
            cursorX = 0;
        }
        cursorX += font->getChar(sentence[i]).xadvance;
    }

    return lines;
}

/** @brief Replaces the text and marks the layout dirty when it changes.
 *  @param[in] line New text to display.
 */
void TextBox::SetText(std::string line)
{
    if (sentence != line)
    {
        dirty = true;
        sentence = line;
    }
}

/** @brief Writes positioned glyph quads into the per-page vertex arrays. */
void TextBox::_ConstructQuads(std::vector<std::vector<Vertex>> &vertices, int pageCount) const
{
    int lineLength;
    float cursorX;
    float cursorY;
    float lineHeight = font->getLineHeight();

    std::vector<int> pindex(pageCount, 0);
    Vertex *vArray;

    // left horizontal alignment
    if (hAlignment == AL_left)
    {
        cursorX = 0;
    }
    // right horizontal alignment
    else if (hAlignment == AL_right)
    {
        lineLength = _CalcLineLength(sentence, 0);
        cursorX = textBoxWidth - lineLength;
    }
    // centered horizontal alignment
    else
    {
        lineLength = _CalcLineLength(sentence, 0);
        cursorX = textBoxWidth / 2 - lineLength / 2;
    }

    // top down vertical alignment
    if (vAlignment == AL_top)
    {
        cursorY = textBoxHeight - font->getSize();
    }
    // centered vertical alignment
    else if (vAlignment == AL_Vcenter)
    {
        cursorY = (textBoxHeight - (_CalcNumOfLines(sentence) - lineHeight)) / 2;
    }
    // bottom down vertical alignment
    else if (vAlignment == AL_bottom)
    {
        cursorY = _CalcNumOfLines(sentence) * lineHeight;
    }

    // position quads vertices
    for (int i = 0; i < sentence.length(); i++)
    {
        float u = static_cast<float>(font->getChar(sentence[i]).x);
        float v = static_cast<float>(font->getChar(sentence[i]).y);
        float width = static_cast<float>(font->getChar(sentence[i]).width);
        float height = static_cast<float>(font->getChar(sentence[i]).height);
        float xoffset = static_cast<float>(font->getChar(sentence[i]).xoffset);
        float yoffset = 0;
        int page = font->getChar(sentence[i]).page % pageCount;

        // adjust height specifically for problematic letters
        if (sentence[i] == 'g' || sentence[i] == 'j' || sentence[i] == 'p' || sentence[i] == 'q' || sentence[i] == 'y')
        {
            yoffset = static_cast<float>(-font->getChar(sentence[i]).yoffset / 2);
        }

        if (cursorX + font->getChar(sentence[i]).xadvance > textBoxWidth)
        {
            switch (hAlignment)
            {
            case 1:
                lineLength = _CalcLineLength(sentence, i);
                cursorX = textBoxWidth - lineLength;
                cursorY -= lineHeight;
                break;

            case 2:
                lineLength = _CalcLineLength(sentence, i);
                cursorX = textBoxWidth / 2 - lineLength / 2;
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

        cursorX += font->getChar(sentence[i]).xadvance;
    }

}

/** @brief Rebuilds text geometry when a setter has invalidated the layout. */
void TextBox::update()
{
    if (dirty)
    {
        _init();
        dirty = false;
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
    worldMatrix = glm::translate(pos) * worldMatrix;

    // Bind Uniforms
    program->SetUniform("projection", projMatrix);
    program->SetUniform("view", viewMatrix);
    program->SetUniform("world", worldMatrix);
    program->SetUniform("color", color);
    program->SetUniform("texture1", 0);

    //  Use shader program.
    program->Bind();

    for (int i = 0; i < pagecount; i++)
    {
        if (pagecount < 2)
        {
            int page = font->getChar(sentence[0]).page;
            font->getTexture(page)->Bind();
        }
        else
        {
            font->getTexture(i)->Bind();
        }

        dec[i]->Bind();
        glDrawArrays(GL_TRIANGLES, 0, 6 * pageCharCount[i]);
    }
}