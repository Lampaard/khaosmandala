#include "Shader.h"
#include <fstream>
#include <sstream>
#include <iostream>

Shader::~Shader() {
    if (program_) glDeleteProgram(program_);
}

bool Shader::load(const std::string& vertPath, const std::string& fragPath) {
    std::ifstream vf(vertPath), ff(fragPath);
    if (!vf || !ff) {
        std::cerr << "Failed to open shader files\n";
        return false;
    }
    std::stringstream vs, fs;
    vs << vf.rdbuf();
    fs << ff.rdbuf();
    GLuint vert = compile(GL_VERTEX_SHADER, vs.str());
    GLuint frag = compile(GL_FRAGMENT_SHADER, fs.str());
    if (!vert || !frag) return false;
    program_ = glCreateProgram();
    glAttachShader(program_, vert);
    glAttachShader(program_, frag);
    glLinkProgram(program_);
    GLint ok;
    glGetProgramiv(program_, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[512];
        glGetProgramInfoLog(program_, 512, nullptr, log);
        std::cerr << "Shader link error: " << log << "\n";
        return false;
    }
    glDeleteShader(vert);
    glDeleteShader(frag);
    return true;
}

GLuint Shader::compile(GLenum type, const std::string& src) {
    GLuint s = glCreateShader(type);
    const char* c = src.c_str();
    glShaderSource(s, 1, &c, nullptr);
    glCompileShader(s);
    GLint ok;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[512];
        glGetShaderInfoLog(s, 512, nullptr, log);
        std::cerr << "Shader compile error: " << log << "\n";
        return 0;
    }
    return s;
}

void Shader::use() const { glUseProgram(program_); }

void Shader::setFloat(const std::string& name, float v) const {
    glUniform1f(glGetUniformLocation(program_, name.c_str()), v);
}
void Shader::setInt(const std::string& name, int v) const {
    glUniform1i(glGetUniformLocation(program_, name.c_str()), v);
}
void Shader::setMat4(const std::string& name, const float* m) const {
    glUniformMatrix4fv(glGetUniformLocation(program_, name.c_str()), 1, GL_FALSE, m);
}
