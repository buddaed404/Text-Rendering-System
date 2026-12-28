#include "sampleTextRunner.h"

namespace
{
constexpr char kTextDataPath[] = "data/text.dat";
constexpr char kEnglishLanguage[] = "English";
constexpr char kFrenchLanguage[] = "French";

constexpr char kFont50TexturePath[] = "data/Aerialsize50_0.png";
constexpr char kFont50MetadataPath[] = "data/Aerialsize50.fnt";
constexpr char kFont32TexturePath[] = "data/AerialSize32_0.png";
constexpr char kFont32MetadataPath[] = "data/AerialSize32.fnt";
constexpr char kFont24TexturePath[] = "data/AerialSize24_0.png";
constexpr char kFont24MetadataPath[] = "data/AerialSize24.fnt";
constexpr char kOutlineVertexShaderPath[] = "data/textBoxBorder.vsh";
constexpr char kOutlineFragmentShaderPath[] = "data/textBoxBorder.fsh";

constexpr float kLocalizationBoxWidth = 520.0f;
constexpr float kLocalizationBoxHeight = 40.0f;
constexpr float kAlignmentBoxWidth = 360.0f;
constexpr float kAlignmentBoxHeight = 96.0f;
constexpr float kAlignmentColumnGap = 24.0f;
constexpr int kAlignmentColumnCount = 3;
constexpr float kFont24BoxWidth = 240.0f;
constexpr float kFont32BoxWidth = 240.0f;
constexpr float kFont50BoxWidth = 300.0f;
constexpr float kFont24BoxHeight = 55.0f;
constexpr float kFont32BoxHeight = 60.0f;
constexpr float kFont50BoxHeight = 70.0f;
constexpr float kParagraphBoxWidth = 560.0f;
constexpr float kParagraphBoxHeight = 112.0f;

constexpr float kEdgeMargin = 32.0f;
constexpr float kLocalizationTopOffset = 48.0f;
constexpr float kLocalizationRowGap = 48.0f;
constexpr float kAlignmentTopOffset = 285.0f;
constexpr float kAlignmentRowGap = 120.0f;
constexpr float kSizeRowGap = 30.0f;
constexpr float kParagraphLeftOffset = 280.0f;
constexpr float kParagraphGap = 28.0f;

constexpr float kProjectionNear = 0.1f;
constexpr float kProjectionFar = 1000.0f;
constexpr float kClearRed = 0.08f;
constexpr float kClearGreen = 0.09f;
constexpr float kClearBlue = 0.11f;
constexpr float kClearAlpha = 1.0f;
const glm::vec4 kOutlineColor(0.32f, 0.36f, 0.44f, 1.0f);

enum TextBoxIndex
{
	kEnglishGreeting,
	kFrenchGreeting,
	kEnglishCourseName,
	kFrenchCourseName,
	kLeftAligned,
	kHorizontalCentered,
	kRightAligned,
	kTopAligned,
	kVerticalCentered,
	kBottomAligned,
	kFont24,
	kFont32,
	kFont50,
	kParagraph
};
}

/** @brief Loads localized text and creates the font-rendering examples. */
void SampleTextRunner::init()
{
	m_pTextBoxes.clear();
	m_pFont1.reset();
	m_pFont2.reset();
	m_pFont3.reset();
	m_pTextTable = std::make_unique<TextTable>();
	m_pTextTable->load(kTextDataPath);

	m_pTextTable->setLanguage(kEnglishLanguage);
	const std::string englishGreeting = m_pTextTable->getString("str_greeting");
	const std::string englishCourseName = m_pTextTable->getString("str_course_name");
	m_pTextTable->setLanguage(kFrenchLanguage);
	const std::string frenchGreeting = m_pTextTable->getString("str_greeting");
	const std::string frenchCourseName = m_pTextTable->getString("str_course_name");

	m_pFont1 = std::make_unique<Font>(kFont50TexturePath, kFont50MetadataPath);
	m_pFont2 = std::make_unique<Font>(kFont32TexturePath, kFont32MetadataPath);
	m_pFont3 = std::make_unique<Font>(kFont24TexturePath, kFont24MetadataPath);
	m_pOutlineProgram.reset(wolf::ProgramManager::CreateProgram(kOutlineVertexShaderPath, kOutlineFragmentShaderPath));

	const float outlineVertices[12] = {};
	m_pOutlineBuffer.reset(wolf::BufferManager::CreateVertexBuffer(outlineVertices, sizeof(outlineVertices)));
	m_pOutlineDeclaration = std::make_unique<wolf::VertexDeclaration>();
	m_pOutlineDeclaration->Begin();
	m_pOutlineDeclaration->AppendAttribute(wolf::AT_Position, 3, wolf::CT_Float);
	m_pOutlineDeclaration->SetVertexBuffer(m_pOutlineBuffer.get());
	m_pOutlineDeclaration->End();

	const glm::vec4 localizationColor(0.55f, 0.82f, 0.88f, 1.0f);
	const glm::vec4 horizontalColor(0.88f, 0.88f, 0.84f, 1.0f);
	const glm::vec4 verticalColor(0.82f, 0.76f, 0.96f, 1.0f);
	const glm::vec4 paragraphColor(0.72f, 0.78f, 0.83f, 1.0f);
	const auto addTextBox = [this](Font &font, const std::string &text, float width, float height,
		const glm::vec4 &color, alignment horizontal, alignment vertical)
	{
		auto pTextBox = std::make_unique<TextBox>(font, text, width, height);
		pTextBox->setColor(color);
		pTextBox->setHorizontalAlignment(horizontal);
		pTextBox->setVerticalAlignment(vertical);
		m_pTextBoxes.push_back(std::move(pTextBox));
	};

	addTextBox(*m_pFont3, "English | " + englishGreeting, kLocalizationBoxWidth, kLocalizationBoxHeight, localizationColor, kAlignLeft, kAlignVCenter);
	addTextBox(*m_pFont3, "French | " + frenchGreeting, kLocalizationBoxWidth, kLocalizationBoxHeight, localizationColor, kAlignLeft, kAlignVCenter);
	addTextBox(*m_pFont3, "English | " + englishCourseName, kLocalizationBoxWidth, kLocalizationBoxHeight, localizationColor, kAlignLeft, kAlignVCenter);
	addTextBox(*m_pFont3, "French | " + frenchCourseName, kLocalizationBoxWidth, kLocalizationBoxHeight, localizationColor, kAlignLeft, kAlignVCenter);

	addTextBox(*m_pFont3, "Left aligned text", kAlignmentBoxWidth, kAlignmentBoxHeight, horizontalColor, kAlignLeft, kAlignVCenter);
	addTextBox(*m_pFont3, "Horizontal centered text", kAlignmentBoxWidth, kAlignmentBoxHeight, horizontalColor, kAlignCenter, kAlignVCenter);
	addTextBox(*m_pFont3, "Right aligned text", kAlignmentBoxWidth, kAlignmentBoxHeight, horizontalColor, kAlignRight, kAlignVCenter);
	addTextBox(*m_pFont3, "Top aligned text", kAlignmentBoxWidth, kAlignmentBoxHeight, verticalColor, kAlignCenter, kAlignTop);
	addTextBox(*m_pFont3, "Vertical center text", kAlignmentBoxWidth, kAlignmentBoxHeight, verticalColor, kAlignCenter, kAlignVCenter);
	addTextBox(*m_pFont3, "Bottom aligned text", kAlignmentBoxWidth, kAlignmentBoxHeight, verticalColor, kAlignCenter, kAlignBottom);

	addTextBox(*m_pFont3, "24 px font", kFont24BoxWidth, kFont24BoxHeight, paragraphColor, kAlignCenter, kAlignBottom);
	addTextBox(*m_pFont2, "32 px font", kFont32BoxWidth, kFont32BoxHeight, paragraphColor, kAlignCenter, kAlignBottom);
	addTextBox(*m_pFont1, "50 px font", kFont50BoxWidth, kFont50BoxHeight, paragraphColor, kAlignCenter, kAlignBottom);
	addTextBox(*m_pFont3,
		"Wrapped text stays within its box while each new line follows the font's line spacing. "
		"This short paragraph shows how text flows across multiple lines.",
		kParagraphBoxWidth, kParagraphBoxHeight, paragraphColor, kAlignLeft, kAlignTop);
}

/** @brief Updates each text box so pending layout changes are applied.
 *  @param[in] dt Elapsed time in seconds since the previous frame.
 */
void SampleTextRunner::update(float dt)
{
	for (const auto &pTextBox : m_pTextBoxes)
	{
		pTextBox->update();
	}
}

/** @brief Positions each text example within the current framebuffer.
 *  @param[in] width Current framebuffer width in pixels.
 *  @param[in] height Current framebuffer height in pixels.
 */
void SampleTextRunner::positionTextBoxes(int width, int height)
{
	const float leftEdge = -width / 2.0f + kEdgeMargin;
	const float rightEdge = width / 2.0f - kEdgeMargin;
	const float localizationTop = height / 2.0f - kLocalizationTopOffset;
	m_pTextBoxes[kEnglishGreeting]->setPosition(glm::vec3(leftEdge, localizationTop, 0.0f));
	m_pTextBoxes[kFrenchGreeting]->setPosition(glm::vec3(rightEdge - kLocalizationBoxWidth, localizationTop, 0.0f));
	m_pTextBoxes[kEnglishCourseName]->setPosition(glm::vec3(leftEdge, localizationTop - kLocalizationRowGap, 0.0f));
	m_pTextBoxes[kFrenchCourseName]->setPosition(glm::vec3(rightEdge - kLocalizationBoxWidth, localizationTop - kLocalizationRowGap, 0.0f));

	const float alignmentGridWidth = kAlignmentColumnCount * kAlignmentBoxWidth + (kAlignmentColumnCount - 1) * kAlignmentColumnGap;
	const float alignmentStart = -width / 2.0f + (width - alignmentGridWidth) / 2.0f;
	const float alignmentTop = height / 2.0f - kAlignmentTopOffset;
	for (int column = 0; column < kAlignmentColumnCount; ++column)
	{
		const float x = alignmentStart + column * (kAlignmentBoxWidth + kAlignmentColumnGap);
		m_pTextBoxes[kLeftAligned + column]->setPosition(glm::vec3(x, alignmentTop, 0.0f));
		m_pTextBoxes[kTopAligned + column]->setPosition(glm::vec3(x, alignmentTop - kAlignmentRowGap, 0.0f));
	}

	const float alignmentBottom = alignmentTop - kAlignmentRowGap;
	const float sizeRowY = alignmentBottom - kSizeRowGap - kFont50BoxHeight;
	for (int column = 0; column < kAlignmentColumnCount; ++column)
	{
		const float boxWidth = column == 2 ? kFont50BoxWidth : kFont24BoxWidth;
		const float x = alignmentStart + column * (kAlignmentBoxWidth + kAlignmentColumnGap) + (kAlignmentBoxWidth - boxWidth) / 2.0f;
		m_pTextBoxes[kFont24 + column]->setPosition(glm::vec3(x, sizeRowY, 0.0f));
	}

	const float paragraphY = sizeRowY - kParagraphGap - kParagraphBoxHeight;
	m_pTextBoxes[kParagraph]->setPosition(glm::vec3(-kParagraphLeftOffset, paragraphY, 0.0f));
}

void SampleTextRunner::drawTextBoxOutline(const TextBox &textBox, const glm::mat4 &viewMatrix, const glm::mat4 &projMatrix)
{
	const glm::vec3 &pos = textBox.getPosition();
	const float right = pos.x + textBox.getWidth();
	const float top = pos.y + textBox.getHeight();
	const float vertices[] = {
		pos.x, pos.y, pos.z,
		right, pos.y, pos.z,
		right, top, pos.z,
		pos.x, top, pos.z
	};

	m_pOutlineBuffer->Write(vertices, sizeof(vertices));
	m_pOutlineProgram->SetUniform("projection", projMatrix);
	m_pOutlineProgram->SetUniform("view", viewMatrix);
	m_pOutlineProgram->SetUniform("world", glm::mat4(1.0f));
	m_pOutlineProgram->SetUniform("color", kOutlineColor);
	m_pOutlineProgram->Bind();
	m_pOutlineDeclaration->Bind();
	glLineWidth(1.0f);
	glDrawArrays(GL_LINE_LOOP, 0, 4);
}

/** @brief Draws the sample's text boxes.
 *  @param[in] width Current framebuffer width in pixels.
 *  @param[in] height Current framebuffer height in pixels.
 */
void SampleTextRunner::render(int width, int height)
{
	glClearColor(kClearRed, kClearGreen, kClearBlue, kClearAlpha);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glm::mat4 viewMatrix = glm::lookAt(glm::vec3(1, 0, 1), glm::vec3(1, 0, 0), glm::vec3(0, 1, 0));
	const glm::mat4 projMatrix = glm::ortho(-width / 2.0f, width / 2.0f, -height / 2.0f, height / 2.0f, kProjectionNear, kProjectionFar);

	positionTextBoxes(width, height);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	for (const auto &pTextBox : m_pTextBoxes)
	{
		drawTextBoxOutline(*pTextBox, viewMatrix, projMatrix);
	}

	for (const auto &pTextBox : m_pTextBoxes)
	{
		pTextBox->render(viewMatrix, projMatrix);
	}
}
