#include "ShaderProgram.h"
#include <glad/glad.h>
#include <string>
#include <fstream>
#include <sstream>
#include <fmt/base.h>
#include <glm/gtc/type_ptr.hpp>

ShaderProgram::ShaderProgram(const char *vertexShaderPath, const char* fragmentShaderPath) {
    const std::string vertexShaderCode = ReadShaderFile(vertexShaderPath);
    const char* vertexShaderC = vertexShaderCode.c_str();
    const unsigned int vertexShader = CreateShader(GL_VERTEX_SHADER, vertexShaderC);

    const std::string fragmentShaderCode = ReadShaderFile(fragmentShaderPath);
    const char* fragmentShaderC = fragmentShaderCode.c_str();
    const unsigned int fragmentShader = CreateShader(GL_FRAGMENT_SHADER, fragmentShaderC);

    shaderProgramId = glCreateProgram();
    glAttachShader(shaderProgramId, vertexShader);
    glAttachShader(shaderProgramId, fragmentShader);
    glLinkProgram(shaderProgramId);
    int success;
    glGetProgramiv(shaderProgramId, GL_LINK_STATUS, &success);
    if(!success) {
        char infoLog[512];
        glGetProgramInfoLog(shaderProgramId, 512, NULL, infoLog);
        fmt::println("ERROR::SHADER::PROGRAM::LINKING_FAILED\n{}", infoLog);
        throw;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

void ShaderProgram::Use() const {
    glUseProgram(shaderProgramId);
}

void ShaderProgram::Delete() const {
    glDeleteProgram(shaderProgramId);
}

void ShaderProgram::SetTransform(const std::string &variable, glm::mat4 matrix) const {
    glUniformMatrix4fv(glGetUniformLocation(shaderProgramId, variable.c_str()), 1, GL_FALSE, glm::value_ptr(matrix));
}

std::string ShaderProgram::ReadShaderFile(const char *path) {
    try {
        std::ifstream shaderFile;
        shaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
        shaderFile.open(path);
        std::stringstream shaderStream;
        shaderStream << shaderFile.rdbuf();
        shaderFile.close();
        return shaderStream.str();
    } catch (std::ifstream::failure& e) {
        fmt::println("ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: {}", e.what());
        throw;
    }
}

unsigned int ShaderProgram::CreateShader(const unsigned int type, const char *code) {
    const unsigned int shader = glCreateShader(type);
    glShaderSource(shader, 1, &code, NULL);
    glCompileShader(shader);
    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if(!success) {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        fmt::print("ERROR::SHADER::COMPILATION_FAILED\n{}", infoLog);
        throw;
    }
    return shader;
}
