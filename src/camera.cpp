#include "camera.h"

/** @brief Creates a camera attached to an application window.
 *  @param[in] app Application that supplies input and owns the window.
 */
Camera::Camera(wolf::App &app)
    : m_app(app)
{
    glfwSetInputMode(m_app.m_pWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
}

Camera::~Camera()
{
}

/** @brief Builds the camera view transform.
 *  @return View matrix for the current camera orientation and position.
 */
glm::mat4 Camera::getViewMatrix() const
{
    return glm::lookAt(m_cameraPos, m_cameraPos + m_cameraFront, m_cameraUp);
}

/** @brief Updates camera movement and orientation from current input.
 *  @param[in] dt Elapsed time in seconds since the previous update.
 */
void Camera::update(float dt)
{
    glm::vec2 mousePos = m_app.getMousePos();
    float speed = 100 * dt;

    if (m_app.isKeyDown('w'))
    {
        m_cameraPos += m_cameraFront * speed;
    }
    if (m_app.isKeyDown('s'))
    {
        m_cameraPos -= m_cameraFront * speed;
    }
    if (m_app.isKeyDown('a'))
    {
        m_cameraPos -= glm::normalize(glm::cross(m_cameraFront, m_cameraUp)) * speed;
    }
    if (m_app.isKeyDown('d'))
    {
        m_cameraPos += glm::normalize(glm::cross(m_cameraFront, m_cameraUp)) * speed;
    }

    if (m_firstMouse)
    {
        m_lastX = mousePos.x;
        m_lastY = mousePos.y;
        m_firstMouse = false;
    }

    float xOffset = mousePos.x - m_lastX;
    float yOffset = m_lastY - mousePos.y; // reversed since y-coordinates go from bottom to top
    m_lastX = mousePos.x;
    m_lastY = mousePos.y;

    float sensitivity = 0.1f; // change this value to your liking
    xOffset *= sensitivity;
    yOffset *= sensitivity;

    m_yaw += xOffset;
    m_pitch += yOffset;

    // make sure that when pitch is out of bounds, screen doesn't get flipped
    if (m_pitch > 89.0f)
        m_pitch = 89.0f;
    if (m_pitch < -89.0f)
        m_pitch = -89.0f;

    glm::vec3 front;

    front.x = cos(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    front.y = sin(glm::radians(m_pitch));
    front.z = sin(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));

    m_cameraFront = glm::normalize(front);
}