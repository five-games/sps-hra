//
// Created by smoliicek on 19/12/2026.
//

#include "engine/Shader.h"

#include <glad/gl.h>
#include <stdexcept>
#include <string>
#include <fstream>
#include <sstream>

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
    glCompileShader(shader); // zkompiluje, ale o chybě sám nic neřekne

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


}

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
        throw std::runtime_error("Chyba linkovani " + vertexPath + " + " + fragmentPath + ":\n" + infoLog);
    }

}

Shader::~Shader() {
    glDeleteProgram(m_programId);
}

void Shader::use() const {
    glUseProgram(m_programId);
}

} // namespace engine