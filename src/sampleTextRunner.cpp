#include "sampleTextRunner.h"

/** @brief Loads localized text and creates the font-rendering examples. */
void SampleTextRunner::init()
{
	textBox1.reset();
	textBox2.reset();
	textBox3.reset();
	font1.reset();
	font2.reset();
	font3.reset();
	textTable = std::make_unique<TextTable>();
	textTable->Load("data/text.dat");
	textTable->SetLanguage("English");
	std::string str = textTable->GetString("str_course_name");

	font1 = std::make_unique<Font>("data/Aerialsize50_0.png", "data/Aerialsize50.fnt");
	textBox1 = std::make_unique<TextBox>(font1.get(), str, 400.0f, 200.0f);
	textBox1->SetColor(glm::vec4(1, 0, 0, 1));
	textBox1->SetHorizontalAlignment(AL_center);
	textBox1->SetText("horizontal  centered text");

	font2 = std::make_unique<Font>("data/AerialSize32_0.png", "data/AerialSize32.fnt");
	textBox2 = std::make_unique<TextBox>(font2.get(), str, 400.0f, 200.0f);
	textBox2->setPosition(glm::vec3(0, -200, 0));
	textBox2->SetVerticalAlignment(AL_bottom);
	textBox2->SetColor(glm::vec4(0, 1, 0, 1));
	textBox2->SetText("bottom to top vertical alignment");

	font3 = std::make_unique<Font>("data/AerialSize24_0.png", "data/AerialSize24.fnt");
	textBox3 = std::make_unique<TextBox>(font3.get(), str, 400.0f, 200.0f);
	textBox3->SetHorizontalAlignment(AL_right);
	textBox3->setPosition(glm::vec3(0, -400, 0));
	textBox3->SetColor(glm::vec4(1, 0, 1, 1));
	textBox3->SetText("right aligned text");
}

/** @brief Updates each text box so pending layout changes are applied.
 *  @param[in] dt Elapsed time in seconds since the previous frame.
 */
void SampleTextRunner::update(float dt)
{
	textBox1->update();
	textBox2->update();
	textBox3->update();
}

/** @brief Draws the sample's text boxes.
 *  @param[in] width Current framebuffer width in pixels.
 *  @param[in] height Current framebuffer height in pixels.
 */
void SampleTextRunner::render(int width, int height)
{
	glClearColor(0.0f, 0.0f, 0.0f, 1.0);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glm::mat4 viewMatrix = glm::lookAt(glm::vec3(1, 0, 1), glm::vec3(1, 0, 0), glm::vec3(0, 1, 0));
	const glm::mat4 projMatrix = glm::ortho(-width / 2.0f, width / 2.0f, -height / 2.0f, height / 2.0f, 0.1f, 1000.0f);

	textBox1->render(viewMatrix, projMatrix);
	textBox2->render(viewMatrix, projMatrix);
	textBox3->render(viewMatrix, projMatrix);
}
