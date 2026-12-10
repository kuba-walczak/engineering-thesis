#pragma once

#include <string>

class ShaderProgram {
    public:
        ShaderProgram(const char* vertexShaderPath, const char* fragmentShaderPath);
        void Use() const;
        void Delete() const;

    private:
        unsigned int shaderProgramId;
        static std::string ReadShaderFile(const char* path);
        static unsigned int CreateShader(unsigned int type, const char* code);
};
