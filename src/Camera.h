#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera
{
public:
    glm::vec3 Position;
    glm::vec3 Front;
    glm::vec3 Up;
    glm::vec3 Right;
    glm::vec3 WorldUp;
    
    float Yaw;
    float Pitch;
    float MovementSpeed;
    float MouseSensitivity;
    
    Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f),
           glm::vec3 up = glm::vec3(0.0f, 0.0f, 1.0f),  // NEW: Z is up
           float yaw = -90.0f, float pitch = 0.0f);
    
    glm::mat4 GetViewMatrix() const;
    void ProcessKeyboard(int direction, float deltaTime);
    void ProcessMouseMovement(float xoffset, float yoffset, bool constrainPitch = true);
    
    // Auto tour
    void UpdateAutoTour(float deltaTime);
    void SetAutoTourEnabled(bool enabled) { autoTourEnabled = enabled; }
    bool IsAutoTourEnabled() const { return autoTourEnabled; }
    
    // Top-down view (vista en planta)
    void SetTopDownView(float height = 20.0f);
    void RestorePreviousView();
    bool IsTopDownView() const { return isTopDownView; }
    
    // Collision detection
    bool CheckCollision(glm::vec3 position);
    
    void updateCameraVectors();

private:
    // void updateCameraVectors(); // Moved to public
    
    // Auto tour variables
    bool autoTourEnabled = false;
    float tourTime = 0.0f;
    int currentWaypoint = 0;
    
    // Top-down view state
    bool isTopDownView = false;
    glm::vec3 savedPosition;
    float savedYaw;
    float savedPitch;
};

// Camera movement directions
enum Camera_Movement {
    FORWARD = 0,
    BACKWARD = 1,
    LEFT = 2,
    RIGHT = 3
};
