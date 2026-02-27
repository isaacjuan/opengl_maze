#pragma once

#include <vector>
#include <string>
#include <memory>
#include <GL/glew.h>
#include <glm/glm.hpp>

struct Vertex {
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoords;
};

struct TextureInfo {
    std::string path;
    float scaleU = 1.0f;
    float scaleV = 1.0f;
    float rotation = 0.0f;  // En grados
    std::shared_ptr<struct TextureData> textureData;
    GLuint textureID = 0;
    bool loaded = false;
};

struct Transform3D {
    glm::vec3 position = glm::vec3(0.0f);    // Posición del centro del objeto
    glm::vec3 rotation = glm::vec3(0.0f);    // Rotación en grados (X, Y, Z)
    glm::vec3 scale = glm::vec3(1.0f);       // Escala
    glm::vec3 centerOfGravity = glm::vec3(0.0f); // Centro de gravedad (offset desde position)
    
    // Cache para optimización
    mutable glm::mat4 cachedModelMatrix = glm::mat4(1.0f);
    mutable bool isDirty = true;  // Indica si el cache necesita recalcularse
};

class Mesh
{
public:
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    GLuint VAO, VBO, EBO;
    TextureInfo textureInfo;
    Transform3D transform;  // Transformación 3D del objeto
    float alpha = 1.0f;     // Transparencia (0.0 = transparente, 1.0 = opaco)
    
    Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices);
    ~Mesh();
    
    virtual void Draw(class Shader* shader = nullptr);
    void SetTexture(const std::string& path, float scaleU = 1.0f, float scaleV = 1.0f, float rotation = 0.0f);
    void LoadTexture();
    void ApplyTextureTransform();
    
    // Métodos para rotación
    void SetRotation(float rotX, float rotY, float rotZ);
    void SetPosition(float x, float y, float z);
    void SetScale(float sx, float sy, float sz);
    void SetAlpha(float a);
    void SetColor(float r, float g, float b);
    glm::mat4 GetModelMatrix() const;
    
    // Color base del objeto (usado si no hay textura)
    glm::vec3 color = glm::vec3(1.0f);
    
private:
    void setupMesh();
    void updateTexCoords();
};
