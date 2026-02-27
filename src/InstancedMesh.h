#pragma once

#include "Mesh.h"
#include <vector>
#include <glm/glm.hpp>

// Structure for per-instance data
struct InstanceData {
    glm::mat4 modelMatrix;
    glm::vec2 texScale; // Scale U, Scale V
};

class InstancedMesh : public Mesh {
public:
    InstancedMesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices);
    ~InstancedMesh();
    
    // Override standard Draw to perform instanced rendering
    void Draw(class Shader* shader = nullptr) override;

    // Add an instance to be rendered
    void addInstance(const glm::mat4& modelMatrix, float scaleU = 1.0f, float scaleV = 1.0f);
    
    // Update the instance buffer (called before draw if dirty)
    void updateInstances();
    
    // Draw all instances
    void DrawInstanced(class Shader* shader);
    
    // Clear all instances
    void clearInstances();
    
    size_t getInstanceCount() const { return instances.size(); }

private:
    std::vector<InstanceData> instances;
    GLuint instanceVBO;
    bool isDirty;
    size_t bufferCapacity; // To avoid reallocation every frame if possible
};
