#pragma once
#include "glm/vec3.hpp"
#include "enums/CameraMovement.h"
#include "SFML/Window/Event.hpp"
#include "glm/ext/matrix_transform.hpp"

class Camera {
    public:
        explicit Camera(const glm::vec3& spawnLocation);
        void ProcessMouse(const sf::Event::MouseMovedRaw* mouse);
        void ProcessKeyboard(const CameraMovement& direction, const float& deltaTime);
        glm::mat4 GetViewMatrix();
    private:
        float yaw = -90.0f;
        float pitch = 0.0f;
        const float SPEED = 2.5f;
        const float SENSITIVITY = 0.1f;
        const float FOV = 45.0f;
        glm::vec3 cameraPos;
        glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
        glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f,  0.0f);
};
