#pragma once

#include <string>
#include <glm/glm.hpp>

class ShaderProgram {
    public:
        ShaderProgram(const char* vertexShaderPath, const char* fragmentShaderPath);
        void Use() const;
        void Delete() const;

        void SetTransform(const std::string &variable, glm::mat4 matrix) const;

    private:
        unsigned int shaderProgramId;
        static std::string ReadShaderFile(const char* path);
        static unsigned int CreateShader(unsigned int type, const char* code);
};
