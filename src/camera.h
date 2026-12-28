/**
 * @file
 * @brief Declares the interactive camera used by the text-rendering sample.
 */
#pragma once
#include "../wolf/wolf.h"

/** @brief Updates a view camera from application keyboard and mouse input. */
class Camera
{
public:
    explicit Camera(wolf::App &app);
    ~Camera();

    void update(float);

    glm::mat4 getViewMatrix() const;

private:
    wolf::App &m_app;

    glm::vec3 m_cameraPos = glm::vec3(0.0f, 0.0f, 800.0f);
    glm::vec3 m_cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 m_cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

    float m_camX = 0.0f;
    float m_camZ = 0.0f;
    float m_yaw = -90.0f; // yaw is initialized to -90.0 degrees since a yaw of 0.0 results in a direction vector pointing to the right so we initially rotate a bit to the left.
    float m_pitch = 0.0f;
    float m_lastX;
    float m_lastY;
    bool m_firstMouse = true;
};