#pragma once
#include <string>
#include <GL/glew.h>

class Shader {
public:
    Shader() = default;
    ~Shader();
    bool load(const std::string& vertPath, const std::string& fragPath);
    void use() const;
    void setFloat(const std::string& name, float v) const;
    void setInt(const std::string& name, int v) const;
    void setMat4(const std::string& name, const float* m) const;
    GLuint id() const { return program_; }
private:
    GLuint program_ = 0;
    GLuint compile(GLenum type, const std::string& src);
};
