/**
 * @file
 * @brief Declares the text-rendering sample and its scene resources.
 */
#pragma once
#include "../wolf/wolf.h"
#include "font.h"
#include "textTable.h"
#include "textBox.h"
#include "../samplefw/Sample.h"
#include <memory>

/** @brief Demonstrates bitmap text rendering with different sizes and alignment. */
class SampleTextRunner: public Sample
{
public:
    SampleTextRunner(wolf::App* app) : Sample(app,"Text") {}
    ~SampleTextRunner() override = default;

    void init() override;
    void update(float dt) override;
    void render(int width, int height) override;

private:
    std::unique_ptr<TextTable> textTable;
    std::unique_ptr<Font> font1;
    std::unique_ptr<Font> font2;
    std::unique_ptr<Font> font3;
    std::unique_ptr<TextBox> textBox1;
    std::unique_ptr<TextBox> textBox2;
    std::unique_ptr<TextBox> textBox3;
};
