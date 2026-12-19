//
// Created by smoliicek on 19/12/2026.
//

#pragma once

#include <glad/gl.h>
#include <string>

namespace engine {

class Shader {
public:
    Shader(const std::string& vertexPath, const std::string& fragmentPath);
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    void use() const;

private:
    GLuint m_programId = 0;
};

} // namespace engine