#include "InstancedMesh.h"
#include "Shader.h"
#include <iostream>

InstancedMesh::InstancedMesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices)
    : Mesh(vertices, indices), instanceVBO(0), isDirty(false), bufferCapacity(0)
{
    // Generate buffer for instance data
    glGenBuffers(1, &instanceVBO);
    
    // Setup VAO for instance attributes
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
    
    // Model matrix (4 * vec4)
    // Attribute locations 3, 4, 5, 6 (since Mesh uses 0, 1, 2)
    std::size_t vec4Size = sizeof(glm::vec4);
    
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, sizeof(InstanceData), (void*)0);
    
    glEnableVertexAttribArray(4);
    glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, sizeof(InstanceData), (void*)(vec4Size));
    
    glEnableVertexAttribArray(5);
    glVertexAttribPointer(5, 4, GL_FLOAT, GL_FALSE, sizeof(InstanceData), (void*)(2 * vec4Size));
    
    glEnableVertexAttribArray(6);
    glVertexAttribPointer(6, 4, GL_FLOAT, GL_FALSE, sizeof(InstanceData), (void*)(3 * vec4Size));
    
    // Texture Scale (vec2)
    // Attribute location 7
    glEnableVertexAttribArray(7);
    glVertexAttribPointer(7, 2, GL_FLOAT, GL_FALSE, sizeof(InstanceData), (void*)offsetof(InstanceData, texScale));
    
    // Tell OpenGL that these attributes are per-instance, not per-vertex
    glVertexAttribDivisor(3, 1);
    glVertexAttribDivisor(4, 1);
    glVertexAttribDivisor(5, 1);
    glVertexAttribDivisor(6, 1);
    glVertexAttribDivisor(7, 1);
    
    glBindVertexArray(0);
}

InstancedMesh::~InstancedMesh()
{
    glDeleteBuffers(1, &instanceVBO);
}

void InstancedMesh::addInstance(const glm::mat4& modelMatrix, float scaleU, float scaleV)
{
    InstanceData data;
    data.modelMatrix = modelMatrix;
    data.texScale = glm::vec2(scaleU, scaleV);
    instances.push_back(data);
    isDirty = true;
}

void InstancedMesh::clearInstances()
{
    instances.clear();
    isDirty = true;
}

void InstancedMesh::updateInstances()
{
    if (!isDirty && instances.size() <= bufferCapacity) return;
    if (instances.empty()) return;

    glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
    
    // If we need more space, reallocate
    if (instances.size() > bufferCapacity) {
        bufferCapacity = instances.size() * 1.5; // Grow with some headroom
        glBufferData(GL_ARRAY_BUFFER, bufferCapacity * sizeof(InstanceData), nullptr, GL_DYNAMIC_DRAW);
    }
    
    // Update data
    glBufferSubData(GL_ARRAY_BUFFER, 0, instances.size() * sizeof(InstanceData), instances.data());
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    
    isDirty = false;
}

void InstancedMesh::DrawInstanced(Shader* shader)
{
    if (instances.empty()) return;
    
    updateInstances();
    
    // Configurar texturas (igual que Mesh normal)
    if (shader) {
        shader->setBool("hasTexture", textureInfo.loaded && textureInfo.textureID != 0);
        shader->setFloat("materialAlpha", alpha); // Note: alpha shared for all instances
        shader->setBool("useInstancing", true);   // Tell shader to use instance matrix
    }
    
    if (textureInfo.loaded && textureInfo.textureID != 0) {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textureInfo.textureID);
    }
    
    // Render
    glBindVertexArray(VAO);
    glDrawElementsInstanced(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0, instances.size());
    glBindVertexArray(0);
    
    // Reset shader state just in case
    if (shader) {
        shader->setBool("useInstancing", false);
    }
}

void InstancedMesh::Draw(Shader* shader)
{
    static bool firstFrameLogged = false;
    if (!firstFrameLogged) {
         std::cout << "  [InstancedMesh] Drawing " << instances.size() << " instances. Texture: " << textureInfo.path << std::endl;
         firstFrameLogged = true;
    }
    DrawInstanced(shader);
}
