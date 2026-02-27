#pragma once

#include <vector>
#include <memory>
#include "QMLParser.h"
#include "Mesh.h"
#include "Raycaster.h" // Needed for Ray struct
#include "RoofConfig.h"
#include "SunCalculator.h"
#include <glm/glm.hpp>

class Maze
{
public:
    Maze();
    Maze(const std::string& qmlFile);
    ~Maze();
    
    void Draw(class Shader* shader = nullptr);
    void ProcessInput(struct GLFWwindow* window, float deltaTime);
    void ProcessMouseClick(float mouseX, float mouseY, float screenWidth, float screenHeight, 
                           const glm::mat4& view, const glm::mat4& proj);
    void ProcessMouseMove(float mouseX, float mouseY, float screenWidth, float screenHeight, 
                          const glm::mat4& view, const glm::mat4& proj);

    std::vector<std::unique_ptr<Mesh>>& GetWalls() { return walls; }
    const std::vector<std::vector<int>>& GetLayout() const { return layout; }
    
    // Obtener configuración solar si está definida
    bool hasSunConfig() const { return hasSun; }
    const SunConfig& getSunConfig() const { return sunConfig; }
    
    // Obtener configuración del ambiente
    bool hasEnvironmentConfig() const { return hasEnvironment; }
    const EnvironmentConfig& getEnvironmentConfig() const { return envConfig; }

    // Camera Configuration
    struct CameraConfig {
        bool found = false;
        glm::vec3 position;
        float yaw;
        float pitch;
    };
    CameraConfig getCameraConfig() const;
    
private:
    std::vector<std::unique_ptr<Mesh>> walls;
    std::shared_ptr<QMLElement> qmlRoot; // Raíz del árbol QML para animaciones
    std::vector<std::vector<int>> layout;
    RoofConfig roofConfig;
    
    // Interaction State
    QMLElement* hoveredElement = nullptr;
    QMLElement* crossBar = nullptr; // For keyboard interaction
    QMLElement* endBox = nullptr;   // For keyboard interaction
    std::string originalColorStr;
    void HandleHoverEffect(QMLElement* newHover);
    QMLElement* FindClosestElement(const struct Ray& ray);

    
    // Configuración de iluminación solar
    SunConfig sunConfig;
    bool hasSun = false;
    
    // Configuración del ambiente
    EnvironmentConfig envConfig;
    bool hasEnvironment = false;

    // Camera Configuration

    
};
