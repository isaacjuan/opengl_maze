#pragma once
#include <glm/glm.hpp>

struct Ray {
    glm::vec3 origin;
    glm::vec3 direction;
};

class Raycaster {
public:
    // Convierte coordenadas de pantalla (mouse x, y) a un Rayo en espacio mundial
    static Ray ScreenPosToWorldRay(
        float mouseX, float mouseY,
        float screenWidth, float screenHeight,
        const glm::mat4& viewMatrix,
        const glm::mat4& projectionMatrix
    );

    // Test de intersección Rayo vs AABB (Axis Aligned Bounding Box)
    // Retorna true si hay intersección y llena 't' con la distancia
    static bool IntersectAABB(
        const Ray& ray,
        const glm::vec3& min,
        const glm::vec3& max,
        float& t
    );
};
