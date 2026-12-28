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

constexpr float kLocalizationBoxWidth = 520.0f;
constexpr float kLocalizationBoxHeight = 34.0f;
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
constexpr float kLocalizationRowGap = 38.0f;
constexpr float kAlignmentTopOffset = 285.0f;
constexpr float kAlignmentRowGap = 120.0f;
constexpr float kSizeRowBottomOffset = 250.0f;
constexpr float kParagraphLeftOffset = 280.0f;
constexpr float kParagraphBottomOffset = 95.0f;

constexpr float kProjectionNear = 0.1f;
constexpr float kProjectionFar = 1000.0f;
constexpr float kClearRed = 0.08f;
constexpr float kClearGreen = 0.09f;
constexpr float kClearBlue = 0.11f;
constexpr float kClearAlpha = 1.0f;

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
	textBoxes.clear();
	font1.reset();
	font2.reset();
	font3.reset();
	textTable = std::make_unique<TextTable>();
	textTable->Load(kTextDataPath);

	textTable->SetLanguage(kEnglishLanguage);
	const std::string englishGreeting = textTable->GetString("str_greeting");
	const std::string englishCourseName = textTable->GetString("str_course_name");
	textTable->SetLanguage(kFrenchLanguage);
	const std::string frenchGreeting = textTable->GetString("str_greeting");
	const std::string frenchCourseName = textTable->GetString("str_course_name");

	font1 = std::make_unique<Font>(kFont50TexturePath, kFont50MetadataPath);
	font2 = std::make_unique<Font>(kFont32TexturePath, kFont32MetadataPath);
	font3 = std::make_unique<Font>(kFont24TexturePath, kFont24MetadataPath);

	const glm::vec4 localizationColor(0.55f, 0.82f, 0.88f, 1.0f);
	const glm::vec4 horizontalColor(0.88f, 0.88f, 0.84f, 1.0f);
	const glm::vec4 verticalColor(0.82f, 0.76f, 0.96f, 1.0f);
	const glm::vec4 paragraphColor(0.72f, 0.78f, 0.83f, 1.0f);
	const auto addTextBox = [this](Font *font, const std::string &text, float width, float height,
		const glm::vec4 &color, alignment horizontal, alignment vertical)
	{
		auto textBox = std::make_unique<TextBox>(font, text, width, height);
		textBox->SetColor(color);
		textBox->SetHorizontalAlignment(horizontal);
		textBox->SetVerticalAlignment(vertical);
		textBoxes.push_back(std::move(textBox));
	};

	addTextBox(font3.get(), "English | " + englishGreeting, kLocalizationBoxWidth, kLocalizationBoxHeight, localizationColor, AL_left, AL_Vcenter);
	addTextBox(font3.get(), "French | " + frenchGreeting, kLocalizationBoxWidth, kLocalizationBoxHeight, localizationColor, AL_left, AL_Vcenter);
	addTextBox(font3.get(), "English | " + englishCourseName, kLocalizationBoxWidth, kLocalizationBoxHeight, localizationColor, AL_left, AL_Vcenter);
	addTextBox(font3.get(), "French | " + frenchCourseName, kLocalizationBoxWidth, kLocalizationBoxHeight, localizationColor, AL_left, AL_Vcenter);

	addTextBox(font3.get(), "Left aligned text", kAlignmentBoxWidth, kAlignmentBoxHeight, horizontalColor, AL_left, AL_Vcenter);
	addTextBox(font3.get(), "Horizontal centered text", kAlignmentBoxWidth, kAlignmentBoxHeight, horizontalColor, AL_center, AL_Vcenter);
	addTextBox(font3.get(), "Right aligned text", kAlignmentBoxWidth, kAlignmentBoxHeight, horizontalColor, AL_right, AL_Vcenter);
	addTextBox(font3.get(), "Top aligned text", kAlignmentBoxWidth, kAlignmentBoxHeight, verticalColor, AL_center, AL_top);
	addTextBox(font3.get(), "Vertical center text", kAlignmentBoxWidth, kAlignmentBoxHeight, verticalColor, AL_center, AL_Vcenter);
	addTextBox(font3.get(), "Bottom aligned text", kAlignmentBoxWidth, kAlignmentBoxHeight, verticalColor, AL_center, AL_bottom);

	addTextBox(font3.get(), "24 px font", kFont24BoxWidth, kFont24BoxHeight, paragraphColor, AL_center, AL_bottom);
	addTextBox(font2.get(), "32 px font", kFont32BoxWidth, kFont32BoxHeight, paragraphColor, AL_center, AL_bottom);
	addTextBox(font1.get(), "50 px font", kFont50BoxWidth, kFont50BoxHeight, paragraphColor, AL_center, AL_bottom);
	addTextBox(font3.get(),
		"Wrapped text stays within its box while each new line follows the font's line spacing. "
		"This short paragraph shows how text flows across multiple lines.",
		kParagraphBoxWidth, kParagraphBoxHeight, paragraphColor, AL_left, AL_top);
}

/** @brief Updates each text box so pending layout changes are applied.
 *  @param[in] dt Elapsed time in seconds since the previous frame.
 */
void SampleTextRunner::update(float dt)
{
	for (const auto &textBox : textBoxes)
	{
		textBox->update();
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
	textBoxes[kEnglishGreeting]->setPosition(glm::vec3(leftEdge, localizationTop, 0.0f));
	textBoxes[kFrenchGreeting]->setPosition(glm::vec3(rightEdge - kLocalizationBoxWidth, localizationTop, 0.0f));
	textBoxes[kEnglishCourseName]->setPosition(glm::vec3(leftEdge, localizationTop - kLocalizationRowGap, 0.0f));
	textBoxes[kFrenchCourseName]->setPosition(glm::vec3(rightEdge - kLocalizationBoxWidth, localizationTop - kLocalizationRowGap, 0.0f));

	const float alignmentGridWidth = kAlignmentColumnCount * kAlignmentBoxWidth + (kAlignmentColumnCount - 1) * kAlignmentColumnGap;
	const float alignmentStart = -width / 2.0f + (width - alignmentGridWidth) / 2.0f;
	const float alignmentTop = height / 2.0f - kAlignmentTopOffset;
	for (int column = 0; column < kAlignmentColumnCount; ++column)
	{
		const float x = alignmentStart + column * (kAlignmentBoxWidth + kAlignmentColumnGap);
		textBoxes[kLeftAligned + column]->setPosition(glm::vec3(x, alignmentTop, 0.0f));
		textBoxes[kTopAligned + column]->setPosition(glm::vec3(x, alignmentTop - kAlignmentRowGap, 0.0f));
	}

	const float sizeRowY = -height / 2.0f + kSizeRowBottomOffset;
	for (int column = 0; column < kAlignmentColumnCount; ++column)
	{
		const float boxWidth = column == 2 ? kFont50BoxWidth : kFont24BoxWidth;
		const float x = alignmentStart + column * (kAlignmentBoxWidth + kAlignmentColumnGap) + (kAlignmentBoxWidth - boxWidth) / 2.0f;
		textBoxes[kFont24 + column]->setPosition(glm::vec3(x, sizeRowY, 0.0f));
	}

	textBoxes[kParagraph]->setPosition(glm::vec3(-kParagraphLeftOffset, -height / 2.0f + kParagraphBottomOffset, 0.0f));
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
	for (const auto &textBox : textBoxes)
	{
		textBox->render(viewMatrix, projMatrix);
	}
}
