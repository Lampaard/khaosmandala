#pragma once
#include <vector>
#include <glm/glm.hpp>
#include <GL/glew.h>
#include "Shader.h"

struct Particle {
    glm::vec3 pos;
    glm::vec3 vel;
    glm::vec4 color;
    float size = 4.0f;
    float life = 1.0f;
};

class ParticleSystem {
public:
    ParticleSystem(size_t maxCount = 30000);
    ~ParticleSystem();
    void resize(size_t count);
    void update(float dt, float chaos, float intensity);
    void render(const Shader& shader, const glm::mat4& viewProj, float time, float intensity);
    std::vector<Particle>& particles() { return particles_; }
    size_t count() const { return particles_.size(); }
private:
    std::vector<Particle> particles_;
    GLuint vao_ = 0, vbo_ = 0;
    void upload();
};
