#include "ParticleSystem.h"
#include "Shader.h"
#include <algorithm>
#include <random>
#include <glm/gtc/type_ptr.hpp>

ParticleSystem::ParticleSystem(size_t maxCount) {
    resize(maxCount);
    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);
    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, particles_.size() * 8 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(7 * sizeof(float)));
    glBindVertexArray(0);
}

ParticleSystem::~ParticleSystem() {
    if (vbo_) glDeleteBuffers(1, &vbo_);
    if (vao_) glDeleteVertexArrays(1, &vao_);
}

void ParticleSystem::resize(size_t count) {
    particles_.resize(count);
    std::mt19937 rng(42);
    std::uniform_real_distribution<float> dist(-1.0f, 1.0f);
    for (auto& p : particles_) {
        p.pos = glm::vec3(dist(rng), dist(rng), dist(rng));
        p.vel = glm::vec3(0);
        p.color = glm::vec4(0.6f, 0.4f, 1.0f, 0.8f);
        p.size = 3.0f + dist(rng) * 2.0f;
        p.life = 1.0f;
    }
}

void ParticleSystem::update(float dt, float chaos, float intensity) {
    for (auto& p : particles_) {
        p.pos += p.vel * dt * (0.5f + intensity);
        if (glm::length(p.pos) > 8.0f) {
            p.pos *= 0.1f;
            p.life = 1.0f;
        }
        p.life -= dt * 0.05f;
        if (p.life < 0) p.life = 1.0f;
    }
}

void ParticleSystem::upload() {
    std::vector<float> data;
    data.reserve(particles_.size() * 8);
    for (const auto& p : particles_) {
        data.push_back(p.pos.x); data.push_back(p.pos.y); data.push_back(p.pos.z);
        data.push_back(p.color.r); data.push_back(p.color.g); data.push_back(p.color.b); data.push_back(p.color.a * p.life);
        data.push_back(p.size);
    }
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferSubData(GL_ARRAY_BUFFER, 0, data.size() * sizeof(float), data.data());
}

void ParticleSystem::render(const Shader& shader, const glm::mat4& viewProj, float time, float intensity) {
    upload();
    shader.use();
    shader.setMat4("uViewProj", glm::value_ptr(viewProj));
    shader.setFloat("uTime", time);
    shader.setFloat("uIntensity", intensity);
    glBindVertexArray(vao_);
    glDrawArrays(GL_POINTS, 0, static_cast<GLsizei>(particles_.size()));
    glBindVertexArray(0);
}
