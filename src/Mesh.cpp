#include "Mesh.h"
#include "Shader.h"
#include "TextureManager.h"
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "stb_image.h"

Mesh::Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices)
{
    this->vertices = vertices;
    this->indices = indices;
    setupMesh();
}

Mesh::~Mesh()
{
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    
    // Texture deletion is now handled by TextureManager
}

void Mesh::setupMesh()
{
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
    
    glBindVertexArray(VAO);
    
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), &vertices[0], GL_STATIC_DRAW);
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), &indices[0], GL_STATIC_DRAW);
    
    // Vertex positions
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    
    // Vertex normals
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Normal));
    
    // Vertex texture coords
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, TexCoords));
    
    glBindVertexArray(0);
}

void Mesh::Draw(Shader* shader)
{
    // Configurar uniform de textura si se proporciona shader
    if (shader) {
        shader->setBool("hasTexture", textureInfo.loaded && textureInfo.textureID != 0);
        shader->setFloat("materialAlpha", alpha);
        
        // Pass texture scale for non-instanced rendering
        shader->setVec2("texScaleUniform", glm::vec2(textureInfo.scaleU, textureInfo.scaleV));
        
        // Pass object color (for non-textured meshes like wireframes/gizmos)
        shader->setVec3("objectColor", color);
    }
    
    // Si tiene textura, activarla
    if (textureInfo.loaded && textureInfo.textureID != 0) {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textureInfo.textureID);
    }
    
    // Para objetos transparentes, activar blending
    // Nota: Mantenemos depth write activo para evitar que desaparezcan objetos
    // Esto puede causar artefactos de orden pero al menos son visibles
    bool isTransparent = (alpha < 0.999f);
    if (isTransparent) {
        glEnable(GL_BLEND);
    } else {
        glDisable(GL_BLEND);
    }
    
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
    
    // Restaurar configuración
    if (isTransparent) {
        glDisable(GL_BLEND);
    }
}

void Mesh::SetTexture(const std::string& path, float scaleU, float scaleV, float rotation)
{
    textureInfo.path = path;
    textureInfo.scaleU = scaleU;
    textureInfo.scaleV = scaleV;
    textureInfo.rotation = rotation;
    textureInfo.loaded = false;
}

void Mesh::ApplyTextureTransform()
{
    // Aplicar escala y rotación a las coordenadas de textura
    float cosRot = cos(glm::radians(textureInfo.rotation));
    float sinRot = sin(glm::radians(textureInfo.rotation));
    
    for (auto& vertex : vertices) {
        // Aplicar escala
        float u = vertex.TexCoords.x * textureInfo.scaleU;
        float v = vertex.TexCoords.y * textureInfo.scaleV;
        
        // Aplicar rotación alrededor del centro (0.5, 0.5)
        float centerU = 0.5f;
        float centerV = 0.5f;
        float du = u - centerU;
        float dv = v - centerV;
        
        u = centerU + (du * cosRot - dv * sinRot);
        v = centerV + (du * sinRot + dv * cosRot);
        
        vertex.TexCoords.x = u;
        vertex.TexCoords.y = v;
    }
    
    // Actualizar buffer de GPU
    updateTexCoords();
}

void Mesh::updateTexCoords()
{
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    
    // Actualizar solo las coordenadas de textura en el buffer
    glBufferSubData(GL_ARRAY_BUFFER, 0, vertices.size() * sizeof(Vertex), &vertices[0]);
    
    glBindVertexArray(0);
}

void Mesh::LoadTexture()
{
    if (textureInfo.path.empty() || textureInfo.loaded) {
        return;
    }
    
    // Use TextureManager to get/load texture
    textureInfo.textureData = TextureManager::getInstance().getTexture(textureInfo.path);
    
    if (textureInfo.textureData) {
        textureInfo.textureID = textureInfo.textureData->id;
        textureInfo.loaded = true;
        
        // Debug info only on first load (TextureManager prints loading info)
        // We can just print that we attached it
        // std::cout << "  Mesh attached to texture: " << textureInfo.path << std::endl;
    } else {
        std::cerr << "ERROR: Failed to assign texture: " << textureInfo.path << std::endl;
        textureInfo.textureID = 0;
    }
}

// ========== Métodos de transformación 3D ==========

void Mesh::SetRotation(float rotX, float rotY, float rotZ)
{
    transform.rotation = glm::vec3(rotX, rotY, rotZ);
    transform.isDirty = true;  // Marcar cache como inválido
}

void Mesh::SetPosition(float x, float y, float z)
{
    // DEBUG LOG
    // if (x != 0 || y != 0) std::cout << "Mesh::SetPosition(" << x << ", " << y << ", " << z << ")" << std::endl;
    transform.position = glm::vec3(x, y, z);
    transform.isDirty = true;  // Marcar cache como inválido
}

void Mesh::SetScale(float sx, float sy, float sz)
{
    transform.scale = glm::vec3(sx, sy, sz);
    transform.isDirty = true;  // Marcar cache como inválido
}

glm::mat4 Mesh::GetModelMatrix() const
{
    // Si el cache es válido, retornar el valor cacheado
    if (!transform.isDirty) {
        return transform.cachedModelMatrix;
    }
    
    // Si no hay transformación, retornar matriz identidad
    bool hasTransform = (transform.position != glm::vec3(0.0f)) ||
                       (transform.rotation != glm::vec3(0.0f)) ||
                       (transform.scale != glm::vec3(1.0f));
    
    if (!hasTransform) {
        transform.cachedModelMatrix = glm::mat4(1.0f);
        transform.isDirty = false;
        return transform.cachedModelMatrix;
    }
    
    glm::mat4 model = glm::mat4(1.0f);
    
    // 1. Trasladar a la posición
    model = glm::translate(model, transform.position);
    
    // 2. Aplicar rotaciones en orden: Z -> Y -> X (Euler angles)
    if (transform.rotation.z != 0.0f)
        model = glm::rotate(model, glm::radians(transform.rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
    if (transform.rotation.y != 0.0f)
        model = glm::rotate(model, glm::radians(transform.rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    if (transform.rotation.x != 0.0f)
        model = glm::rotate(model, glm::radians(transform.rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    
    // 3. Aplicar escala (si es diferente de 1,1,1)
    if (transform.scale != glm::vec3(1.0f))
        model = glm::scale(model, transform.scale);
    
    // Cachear el resultado
    transform.cachedModelMatrix = model;
    transform.isDirty = false;
    
    return model;
}

void Mesh::SetAlpha(float a)
{
    alpha = glm::clamp(a, 0.0f, 1.0f);
}

void Mesh::SetColor(float r, float g, float b)
{
    this->color = glm::vec3(r, g, b);
}
