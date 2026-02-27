#include "Raycaster.h"
#include <limits>
#include <algorithm>
#include <iostream>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

Ray Raycaster::ScreenPosToWorldRay(
    float mouseX, float mouseY,
    float screenWidth, float screenHeight,
    const glm::mat4& viewMatrix,
    const glm::mat4& projectionMatrix
) {
    // Invert Y for OpenGL (bottom-left origin)
    float glY = screenHeight - mouseY;
    
    glm::vec3 near = glm::unProject(glm::vec3(mouseX, glY, 0.0f), viewMatrix, projectionMatrix, glm::vec4(0, 0, screenWidth, screenHeight));
    glm::vec3 far = glm::unProject(glm::vec3(mouseX, glY, 1.0f), viewMatrix, projectionMatrix, glm::vec4(0, 0, screenWidth, screenHeight));
    
    Ray ray;
    ray.origin = near;
    ray.direction = glm::normalize(far - near);
    return ray;
}

bool Raycaster::IntersectAABB(
    const Ray& ray,
    const glm::vec3& min,
    const glm::vec3& max,
    float& t
) {
    // Algoritmo "Slab method" (tmin/tmax)
    
    float t1 = (min.x - ray.origin.x) / ray.direction.x;
    float t2 = (max.x - ray.origin.x) / ray.direction.x;
    float t3 = (min.y - ray.origin.y) / ray.direction.y;
    float t4 = (max.y - ray.origin.y) / ray.direction.y;
    float t5 = (min.z - ray.origin.z) / ray.direction.z;
    float t6 = (max.z - ray.origin.z) / ray.direction.z;

    float tmin = std::max(std::max(std::min(t1, t2), std::min(t3, t4)), std::min(t5, t6));
    float tmax = std::min(std::min(std::max(t1, t2), std::max(t3, t4)), std::max(t5, t6));

    // Si tmax < 0, la intersección es detrás del rayo
    if (tmax < 0) {
        t = tmax;
        return false;
    }

    // Si tmin > tmax, el rayo no intersecta el volumen
    if (tmin > tmax) {
        t = tmax;
        return false;
    }

    t = tmin; // Distancia al punto de impacto más cercano
    return true;
}
