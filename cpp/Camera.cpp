#include "Camera.h"
#include <SFML/Window.hpp>
#include "glm/ext/matrix_transform.hpp"

Camera::Camera(const glm::vec3& spawnLocation) : cameraPos(spawnLocation) {}

void Camera::ProcessKeyboard(const CameraMovement &direction, const float &deltaTime) {
    float cameraSpeed = SPEED * deltaTime;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) cameraPos += cameraSpeed * cameraFront;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) cameraPos -= cameraSpeed * cameraFront;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
}

void Camera::ProcessMouse(const sf::Event::MouseMovedRaw* mouse) {
    yaw += mouse->delta.x * SENSITIVITY;
    pitch -= mouse->delta.y * SENSITIVITY;
    pitch = std::clamp(pitch, -89.f, 89.f);
    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront = glm::normalize(front);
}

glm::mat4 Camera::GetViewMatrix() {
    return glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
}
