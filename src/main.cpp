#include <stdio.h>
#include <iostream>
#include <glm/glm.hpp>
#include "../wolf/wolf.h"
#include "../samplefw/SampleRunner.h"
#include "sampleTextRunner.h"

/** @brief Runs the text-rendering sample through the wolf application loop. */
class Week2: public wolf::App
{
public:
    /** @brief Creates the application and registers its text sample. */
    Week2() : App("TextRenderingSystem demo")
    {
        m_sampleRunner.addSample(new SampleTextRunner(*this));
    }

    ~Week2()
    {
    }

    /** @brief Updates the active sample.
     *  @param[in] dt Elapsed time in seconds since the previous frame.
     */
    void update(float dt) override
    {
        m_sampleRunner.update(dt);
    }

    /** @brief Renders the active sample using the current window dimensions. */
    void render() override
    {
        m_sampleRunner.render(m_width, m_height);
    }

private:
    SampleRunner m_sampleRunner;
    bool m_lastDown = false;
};

/** @brief Starts the text-rendering application.
 *  @return Process exit status; zero indicates successful completion.
 */
int main(int, char**) {
    Week2 week2;
    week2.run();
}