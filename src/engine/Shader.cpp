//
// Created by smoliicek on 19/12/2026.
//

#include "engine/Shader.h"

#include <fstream>
#include <glad/gl.h>
#include <glm/gtc/type_ptr.hpp>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace {
std::string loadFile(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Nejde otevrit soubor: " + path);
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

GLuint compileShader(GLenum type, const std::string& path) {
    const std::string source = loadFile(path);
    const char* sourcePtr = source.c_str(); // OpenGL chce ukazatel na char*, ne std::string

    const GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &sourcePtr, nullptr); // předá zdroják: 1 string, délku si zjistí sám
    glCompileShader(shader);                        // zkompiluje, ale o chybě sám nic neřekne

    int success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(shader, sizeof(infoLog), nullptr, infoLog); // chyba z ovladace
        glDeleteShader(shader);
        throw std::runtime_error("Chyba kompilace " + path + ":\n" + infoLog);
    }
    return shader;
}

} // namespace

namespace engine {

Shader::Shader(const std::string& vertexPath, const std::string& fragmentPath) {

    const GLuint vertex = compileShader(GL_VERTEX_SHADER, vertexPath);

    GLuint fragment = 0;
    try {
        fragment = compileShader(GL_FRAGMENT_SHADER, fragmentPath);
    } catch (...) {
        glDeleteShader(vertex);
        throw;
    }

    m_programId = glCreateProgram();

    glAttachShader(m_programId, vertex);
    glAttachShader(m_programId, fragment);

    glLinkProgram(m_programId);

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    int success = 0;

    glGetProgramiv(m_programId, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetProgramInfoLog(m_programId, sizeof(infoLog), nullptr, infoLog);
        glDeleteProgram(m_programId);
        throw std::runtime_error("Chyba linkovani " + vertexPath + " + " + fragmentPath + ":\n" +
                                 infoLog);
    }
}

Shader::~Shader() {
    glDeleteProgram(m_programId);
}

void Shader::use() const {
    glUseProgram(m_programId);
}

Shader::Shader(Shader&& other) noexcept : m_programId(std::exchange(other.m_programId, 0)) {}

Shader& Shader::operator=(Shader&& other) noexcept {
    if (this != &other) {
        glDeleteProgram(m_programId);
        m_programId = std::exchange(other.m_programId, 0);
    }
    return *this;
}

void Shader::setMat4(const std::string& name, const glm::mat4& value) const {
    const GLint location = glGetUniformLocation(m_programId, name.c_str());
    glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));
}

} // namespace engine
