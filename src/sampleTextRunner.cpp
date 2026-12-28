#include "sampleTextRunner.h"

/** @brief Loads localized text and creates the font-rendering examples. */
void SampleTextRunner::init()
{
	textBoxes.clear();
	font1.reset();
	font2.reset();
	font3.reset();
	textTable = std::make_unique<TextTable>();
	textTable->Load("data/text.dat");

	textTable->SetLanguage("English");
	const std::string englishGreeting = textTable->GetString("str_greeting");
	const std::string englishCourseName = textTable->GetString("str_course_name");
	textTable->SetLanguage("French");
	const std::string frenchGreeting = textTable->GetString("str_greeting");
	const std::string frenchCourseName = textTable->GetString("str_course_name");

	font1 = std::make_unique<Font>("data/Aerialsize50_0.png", "data/Aerialsize50.fnt");
	font2 = std::make_unique<Font>("data/AerialSize32_0.png", "data/AerialSize32.fnt");
	font3 = std::make_unique<Font>("data/AerialSize24_0.png", "data/AerialSize24.fnt");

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

	addTextBox(font3.get(), "English | " + englishGreeting, 520.0f, 34.0f, localizationColor, AL_left, AL_Vcenter);
	addTextBox(font3.get(), "French | " + frenchGreeting, 520.0f, 34.0f, localizationColor, AL_left, AL_Vcenter);
	addTextBox(font3.get(), "English | " + englishCourseName, 520.0f, 34.0f, localizationColor, AL_left, AL_Vcenter);
	addTextBox(font3.get(), "French | " + frenchCourseName, 520.0f, 34.0f, localizationColor, AL_left, AL_Vcenter);

	addTextBox(font3.get(), "Left aligned text", 360.0f, 96.0f, horizontalColor, AL_left, AL_Vcenter);
	addTextBox(font3.get(), "Horizontal centered text", 360.0f, 96.0f, horizontalColor, AL_center, AL_Vcenter);
	addTextBox(font3.get(), "Right aligned text", 360.0f, 96.0f, horizontalColor, AL_right, AL_Vcenter);
	addTextBox(font3.get(), "Top aligned text", 360.0f, 96.0f, verticalColor, AL_center, AL_top);
	addTextBox(font3.get(), "Vertical center text", 360.0f, 96.0f, verticalColor, AL_center, AL_Vcenter);
	addTextBox(font3.get(), "Bottom aligned text", 360.0f, 96.0f, verticalColor, AL_center, AL_bottom);

	addTextBox(font3.get(), "24 px font", 240.0f, 55.0f, paragraphColor, AL_center, AL_bottom);
	addTextBox(font2.get(), "32 px font", 240.0f, 60.0f, paragraphColor, AL_center, AL_bottom);
	addTextBox(font1.get(), "50 px font", 300.0f, 70.0f, paragraphColor, AL_center, AL_bottom);
	addTextBox(font3.get(),
		"Wrapped text stays within its box while each new line follows the font's line spacing. "
		"This short paragraph shows how text flows across multiple lines.",
		560.0f, 112.0f, paragraphColor, AL_left, AL_top);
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
	const float leftEdge = -width / 2.0f + 32.0f;
	const float rightEdge = width / 2.0f - 32.0f;
	const float localizationTop = height / 2.0f - 48.0f;
	textBoxes[0]->setPosition(glm::vec3(leftEdge, localizationTop, 0.0f));
	textBoxes[1]->setPosition(glm::vec3(rightEdge - 520.0f, localizationTop, 0.0f));
	textBoxes[2]->setPosition(glm::vec3(leftEdge, localizationTop - 38.0f, 0.0f));
	textBoxes[3]->setPosition(glm::vec3(rightEdge - 520.0f, localizationTop - 38.0f, 0.0f));

	const float alignmentGridWidth = 3.0f * 360.0f + 2.0f * 24.0f;
	const float alignmentStart = -width / 2.0f + (width - alignmentGridWidth) / 2.0f;
	const float alignmentTop = height / 2.0f - 285.0f;
	for (int column = 0; column < 3; ++column)
	{
		const float x = alignmentStart + column * (360.0f + 24.0f);
		textBoxes[4 + column]->setPosition(glm::vec3(x, alignmentTop, 0.0f));
		textBoxes[7 + column]->setPosition(glm::vec3(x, alignmentTop - 120.0f, 0.0f));
	}

	const float sizeRowY = -height / 2.0f + 250.0f;
	for (int column = 0; column < 3; ++column)
	{
		const float boxWidth = column == 2 ? 300.0f : 240.0f;
		const float x = alignmentStart + column * (360.0f + 24.0f) + (360.0f - boxWidth) / 2.0f;
		textBoxes[10 + column]->setPosition(glm::vec3(x, sizeRowY, 0.0f));
	}

	textBoxes[13]->setPosition(glm::vec3(-280.0f, -height / 2.0f + 95.0f, 0.0f));
}

/** @brief Draws the sample's text boxes.
 *  @param[in] width Current framebuffer width in pixels.
 *  @param[in] height Current framebuffer height in pixels.
 */
void SampleTextRunner::render(int width, int height)
{
	glClearColor(0.08f, 0.09f, 0.11f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glm::mat4 viewMatrix = glm::lookAt(glm::vec3(1, 0, 1), glm::vec3(1, 0, 0), glm::vec3(0, 1, 0));
	const glm::mat4 projMatrix = glm::ortho(-width / 2.0f, width / 2.0f, -height / 2.0f, height / 2.0f, 0.1f, 1000.0f);

	positionTextBoxes(width, height);
	for (const auto &textBox : textBoxes)
	{
		textBox->render(viewMatrix, projMatrix);
	}
}
