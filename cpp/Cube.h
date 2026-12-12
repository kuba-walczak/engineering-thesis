#pragma once
#include "glm/vec3.hpp"
#include "ShaderProgram.h"

class Cube {
    public:
        explicit Cube(glm::vec3 spawnLocation);
        void Draw();
        void Delete();
        void SetView(glm::mat4 views);
        glm::vec3 location;
        glm::mat4 view;
    private:
        unsigned int VBO;
        unsigned int VAO;
        unsigned int EBO;
        ShaderProgram shaderProgram;
};
