#include "Camera.h"
#include <vector>
#include <cmath>
#include <iostream>

// Constantes de cámara
namespace CameraDefaults {
    constexpr float CAMERA_HEIGHT = 1.6f;       // Altura de la cámara (nivel de ojos)
    constexpr float MOVEMENT_SPEED = 2.5f;      // Velocidad de movimiento
    constexpr float MOUSE_SENSITIVITY = 0.1f;   // Sensibilidad del ratón
    constexpr float PITCH_LIMIT = 89.0f;        // Límite de inclinación
}

Camera::Camera(glm::vec3 position, glm::vec3 up, float yaw, float pitch)
    : Front(glm::vec3(0.0f, 1.0f, 0.0f)),  // NEW: Initial front direction (Y forward)
      MovementSpeed(CameraDefaults::MOVEMENT_SPEED),
      MouseSensitivity(CameraDefaults::MOUSE_SENSITIVITY)
{
    Position = position;
    WorldUp = up;  // Should be (0, 0, 1) for Z-up system
    Yaw = yaw;
    Pitch = pitch;
    updateCameraVectors();
}

glm::mat4 Camera::GetViewMatrix() const
{
    return glm::lookAt(Position, Position + Front, Up);
}

void Camera::ProcessKeyboard(int direction, float deltaTime)
{
    float velocity = MovementSpeed * deltaTime;
    glm::vec3 newPosition = Position;
    
    if (direction == FORWARD)
        newPosition += Front * velocity;
    if (direction == BACKWARD)
        newPosition -= Front * velocity;
    if (direction == LEFT)
        newPosition -= Right * velocity;
    if (direction == RIGHT)
        newPosition += Right * velocity;
    
    // Keep camera at ground level (disabled for free vertical movement)
    // newPosition.y = 1.6f;
    
    // Only update position if no collision
    // Collision detection disabled - allows free movement outside maze
    // if (!CheckCollision(newPosition)) {
        Position = newPosition;
    // }
}

void Camera::ProcessMouseMovement(float xoffset, float yoffset, bool constrainPitch)
{
    xoffset *= MouseSensitivity;
    yoffset *= MouseSensitivity;
    
    Yaw += xoffset;
    Pitch += yoffset;
    
    // Constrain pitch to avoid screen flip
    if (constrainPitch) {
        if (Pitch > CameraDefaults::PITCH_LIMIT)
            Pitch = CameraDefaults::PITCH_LIMIT;
        if (Pitch < -CameraDefaults::PITCH_LIMIT)
            Pitch = -CameraDefaults::PITCH_LIMIT;
    }
    
    updateCameraVectors();
}

void Camera::updateCameraVectors()
{
    // NEW COORDINATE SYSTEM: X,Y horizontal, Z vertical (up)
    // Calculate new Front vector
    glm::vec3 front;
    front.x = cos(glm::radians(Yaw)) * cos(glm::radians(Pitch));  // X component (horizontal)
    front.y = sin(glm::radians(Yaw)) * cos(glm::radians(Pitch));  // Y component (horizontal)
    front.z = sin(glm::radians(Pitch));                            // Z component (vertical)
    Front = glm::normalize(front);
    
    // Recalculate Right and Up vectors
    // WorldUp is (0, 0, 1) for Z-up system
    Right = glm::normalize(glm::cross(Front, WorldUp));
    Up = glm::normalize(glm::cross(Right, Front));
}

void Camera::UpdateAutoTour(float deltaTime)
{
    if (!autoTourEnabled) return;
    
    // Define waypoints for the tour (position + lookAt target)
    // NEW COORDINATE SYSTEM: X,Y horizontal, Z vertical (height=1.6)
    struct Waypoint {
        glm::vec3 position;
        glm::vec3 lookAt;
        float duration;
    };
    
    const float h = CameraDefaults::CAMERA_HEIGHT;  // Altura constante de la cámara
    static std::vector<Waypoint> waypoints = {
        {{2.0f, 2.0f, h}, {10.0f, 2.0f, h}, 3.0f},   // Start, look right along Y
        {{10.0f, 2.0f, h}, {10.0f, 10.0f, h}, 2.0f}, // Turn corner
        {{10.0f, 10.0f, h}, {2.0f, 10.0f, h}, 3.0f}, // Go left
        {{2.0f, 10.0f, h}, {2.0f, 16.0f, h}, 2.0f},  // Continue
        {{2.0f, 16.0f, h}, {10.0f, 16.0f, h}, 3.0f}, // Right corridor
        {{10.0f, 16.0f, h}, {10.0f, 2.0f, h}, 4.0f}, // Return path
        {{10.0f, 2.0f, h}, {2.0f, 2.0f, h}, 2.0f}    // Back to start
    };
    
    tourTime += deltaTime;
    
    // Get current waypoint
    Waypoint current = waypoints[currentWaypoint];
    
    // Check if we should move to next waypoint
    if (tourTime >= current.duration) {
        tourTime = 0.0f;
        currentWaypoint = (currentWaypoint + 1) % waypoints.size();
        current = waypoints[currentWaypoint];
    }
    
    // Interpolation factor (0 to 1)
    float t = tourTime / current.duration;
    
    // Smooth interpolation (ease in-out)
    t = t * t * (3.0f - 2.0f * t);
    
    // Get next waypoint for interpolation
    int nextIdx = (currentWaypoint + 1) % waypoints.size();
    Waypoint next = waypoints[nextIdx];
    
    // Interpolate position
    Position = glm::mix(current.position, next.position, t);
    
    // Interpolate look direction
    glm::vec3 currentDir = glm::normalize(current.lookAt - current.position);
    glm::vec3 nextDir = glm::normalize(next.lookAt - next.position);
    glm::vec3 direction = glm::normalize(glm::mix(currentDir, nextDir, t));
    
    // Update yaw and pitch from direction (NEW: Y is forward, Z is up)
    Yaw = glm::degrees(atan2(direction.y, direction.x));  // Yaw in XY plane
    Pitch = glm::degrees(asin(direction.z));              // Pitch from Z component
    
    updateCameraVectors();
}

bool Camera::CheckCollision(glm::vec3 position)
{
    // Define maze layout (1 = wall, 0 = path) - same as in Maze.cpp
    static std::vector<std::vector<int>> layout = {
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
        {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
        {1, 0, 1, 0, 0, 0, 1, 0, 0, 1},
        {1, 0, 1, 1, 1, 0, 1, 0, 1, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
    };
    
    // Convert world position to grid coordinates
    // Each wall block is 2x2 units centered at (x*2, z*2)
    // Grid position [row][col] corresponds to world position (col*2, row*2)
    int gridX = int(position.x / 2.0f);
    int gridZ = int(position.z / 2.0f);
    
    // Check bounds
    if (gridZ < 0 || gridZ >= (int)layout.size() || gridX < 0 || gridX >= (int)layout[0].size()) {
        return true; // Out of bounds = collision
    }
    
    // Check if current grid cell is a wall
    if (layout[gridZ][gridX] == 1) {
        return true; // Collision with wall
    }
    
    return false; // No collision
}

// ========== Vista en planta (Top-down view) ==========

void Camera::SetTopDownView(float height)
{
    if (!isTopDownView) {
        // Guardar estado actual
        savedPosition = Position;
        savedYaw = Yaw;
        savedPitch = Pitch;
        isTopDownView = true;
        
        // Calcular el centro de la escena (aproximadamente el centro del maze)
        glm::vec3 sceneCenter(10.0f, 10.0f, 0.0f);
        
        // Posicionar cámara directamente arriba mirando hacia abajo
        Position = glm::vec3(sceneCenter.x, sceneCenter.y, height);
        
        // Pitch = -90° (mirando directamente hacia abajo)
        // Yaw = 0° (apuntando hacia +X cuando pitch = 0)
        Pitch = -89.9f;  // Casi -90° (evitar singularidad en updateCameraVectors)
        Yaw = 0.0f;
        
        updateCameraVectors();
        
        std::cout << "Vista en PLANTA activada (mirando hacia abajo desde Z=" << height << ")" << std::endl;
        std::cout << "  Posición: (" << Position.x << ", " << Position.y << ", " << Position.z << ")" << std::endl;
        std::cout << "  Pitch: " << Pitch << "° (hacia abajo)" << std::endl;
    }
}

void Camera::RestorePreviousView()
{
    if (isTopDownView) {
        // Restaurar estado guardado
        Position = savedPosition;
        Yaw = savedYaw;
        Pitch = savedPitch;
        isTopDownView = false;
        
        updateCameraVectors();
        
        std::cout << "Vista NORMAL restaurada" << std::endl;
        std::cout << "  Posición: (" << Position.x << ", " << Position.y << ", " << Position.z << ")" << std::endl;
        std::cout << "  Yaw: " << Yaw << "°, Pitch: " << Pitch << "°" << std::endl;
    }
}
