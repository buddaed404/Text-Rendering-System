/**
 * @file
 * @brief Declares the text-rendering sample and its scene resources.
 */
#pragma once
#include "../wolf/wolf.h"
#include "font.h"
#include "textTable.h"
#include "textBox.h"
#include "resourceDeleters.h"
#include "../samplefw/Sample.h"
#include <memory>
#include <vector>

/** @brief Demonstrates bitmap text rendering with different sizes and alignment. */
class SampleTextRunner: public Sample
{
public:
    explicit SampleTextRunner(wolf::App &app) : Sample(app, "Text") {}
    ~SampleTextRunner() override = default;

    void init() override;
    void update(float dt) override;
    void render(int width, int height) override;

private:
    void positionTextBoxes(int width, int height);
    void drawTextBoxOutline(const TextBox &textBox, const glm::mat4 &viewMatrix, const glm::mat4 &projMatrix);

    std::unique_ptr<TextTable> m_pTextTable;
    std::unique_ptr<Font> m_pFont1;
    std::unique_ptr<Font> m_pFont2;
    std::unique_ptr<Font> m_pFont3;
    std::vector<std::unique_ptr<TextBox>> m_pTextBoxes;
    std::unique_ptr<wolf::Program, text_rendering::detail::ProgramDeleter> m_pOutlineProgram;
    std::unique_ptr<wolf::VertexBuffer, text_rendering::detail::BufferDeleter> m_pOutlineBuffer;
    std::unique_ptr<wolf::VertexDeclaration> m_pOutlineDeclaration;
};
