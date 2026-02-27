#include "Maze.h"
#include "StructureBuilder.h"
#include "Shader.h"
#include <GLFW/glfw3.h> // Ensure GLFW is available for keys
#include <iostream>
#include <cmath>
#include <sstream>

Maze::Maze() : Maze("structure_grid.qml")
{
}

Maze::Maze(const std::string& qmlFile)
{
    // Cargar estructura 3D desde archivo QML
    StructureBuilder builder;
    auto qmlMeshes = builder.buildFromQML(qmlFile);
    
    if (qmlMeshes.empty()) {
        std::cerr << "ERROR: No se pudo cargar la estructura desde " << qmlFile << std::endl;
        std::cerr << "Asegúrate de que el archivo QML existe y tiene elementos válidos." << std::endl;
        return;
    }
    
    std::cout << "Estructura cargada desde " << qmlFile << std::endl;
    walls = std::move(qmlMeshes);
    qmlRoot = builder.getRootElement(); // Store root for animations
    
    // Obtener configuración solar si existe
    if (builder.hasSunConfig()) {
        sunConfig = builder.getSunConfig();
        hasSun = true;
    }
    
    // Obtener configuración de ambiente si existe
    if (builder.hasEnvironmentConfig()) {
        envConfig = builder.getEnvironmentConfig();
        hasEnvironment = true;
    }

    // Initialize interactive elements lookup
    crossBar = qmlRoot->findById("cross_bar");
    endBox = qmlRoot->findById("end_1");
    
    if (crossBar) std::cout << "Interactive Mode: 'cross_bar' found (Left/Right to rotate)" << std::endl;
    if (endBox) std::cout << "Interactive Mode: 'end_1' found (Up/Down to move)" << std::endl;
}

Maze::~Maze()
{
}

void Maze::Draw(Shader* shader)
{
    static bool firstFrameLogged = false;
    if (!firstFrameLogged) {
        // std::cout << "--- START RENDER LOG (First Frame) ---" << std::endl;
        // std::cout << "Maze::Draw iterating over " << walls.size() << " meshes." << std::endl;
    }

    int meshIndex = 0;
    for (auto& wall : walls) {
        if (shader) {
            shader->setBool("hasTexture", wall->textureInfo.loaded);
            // Set the model matrix for this specific mesh
            shader->setMat4("model", wall->GetModelMatrix());
        }
        
        wall->Draw(shader);
        meshIndex++;
    }
    
    if (!firstFrameLogged) {
        // std::cout << "--- END RENDER LOG ---" << std::endl;
        firstFrameLogged = true;
    }
}

// ==================== INPUT PROCESSING ====================

void Maze::ProcessInput(GLFWwindow* window, float deltaTime) {
    if (!qmlRoot) return;
    
    // Use cached member pointers
    if (!qmlRoot) return;
    
    // Check if pointers are valid (they should be if qmlRoot is valid and they were found)

    
    // Control Rotation (Arrow Left/Right)
    if (crossBar) {
        float speed = 90.0f; // degrees per second
        float currentRot = crossBar->getFloat("rotZ");
        
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
            crossBar->set("rotZ", currentRot - speed * deltaTime);
        }
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
            crossBar->set("rotZ", currentRot + speed * deltaTime);
        }
    }
    
    // Control Position (Arrow Up/Down)
    if (endBox) {
        float speed = 5.0f; // Increased speed for visibility
        float currentZ = endBox->getFloat("z");
        
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
            endBox->set("z", currentZ + speed * deltaTime);
        }
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
            endBox->set("z", currentZ - speed * deltaTime);
        }
    }
}

Maze::CameraConfig Maze::getCameraConfig() const {
    CameraConfig config;
    config.found = false;
    
    if (!qmlRoot) return config;
    
    // Find Camera element (DFS)
    std::function<QMLElement*(QMLElement*)> findCamera = [&](QMLElement* el) -> QMLElement* {
        if (!el) return nullptr;
        if (el->type == "Camera") return el;
        
        for (auto& child : el->children) {
            QMLElement* res = findCamera(child.get());
            if (res) return res;
        }
        return nullptr;
    };
    
    QMLElement* camEl = findCamera(qmlRoot.get());
    if (camEl) {
        config.found = true;
        // Default values match Camera constructor defaults if not specified
        config.position.x = camEl->getFloat("x", 0.0f);
        config.position.y = camEl->getFloat("y", 0.0f);
        config.position.z = camEl->getFloat("z", 0.0f);
        config.yaw = camEl->getFloat("yaw", -90.0f);
        config.pitch = camEl->getFloat("pitch", 0.0f);
        std::cout << "Found Camera in QML: Pos(" << config.position.x << "," << config.position.y << "," << config.position.z 
                  << ") Yaw:" << config.yaw << " Pitch:" << config.pitch << std::endl;
    }
    
    return config;
}

// ==================== MOUSE INTERACTION ====================

QMLElement* Maze::FindClosestElement(const Ray& ray) {
    if (!qmlRoot) return nullptr;
    
    QMLElement* closestElement = nullptr;
    float minDistance = std::numeric_limits<float>::max();
    
    // Recursive search function
    std::function<void(QMLElement*)> checkIntersection = [&](QMLElement* element) {
        if (!element) return;
        
        if (element->hasWorldPosition) {
             // 1. Construct Model Matrix (Translate * Rotate * Scale)
             // Using stored Global Transforms to correctly handle Mirroring and Parent Rotation
             glm::mat4 model = glm::mat4(1.0f);
             model = glm::translate(model, element->worldPosition);
             
             // Rotation (Z -> Y -> X order matching Mesh::GetModelMatrix and build logic)
             if (element->worldRotation.z != 0.0f) model = glm::rotate(model, glm::radians(element->worldRotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
             if (element->worldRotation.y != 0.0f) model = glm::rotate(model, glm::radians(element->worldRotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
             if (element->worldRotation.x != 0.0f) model = glm::rotate(model, glm::radians(element->worldRotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
             
             // Scale (Applied mainly for Mirroring/ParentScale, intrinsic dimensions are in AABB)
             // If we used Mesh::SetScale(pScale.x * width...), the Mesh vertices are scaled.
             // Our AABB starts as (width, height, depth).
             // If we apply worldScale to the Matrix, we scale the AABB.
             // But Mesh::SetScale() multiplies the *intrinsic* size.
             // Wait. QMLElement::build calls mesh->SetScale(width*sx, depth*sy, height*sz).
             // And SetDimensions(1,1,1) (Unit Cube).
             // So the Mesh Model Matrix has Scale(width*sx, depth*sy, ...).
             // Here, our AABB is size (width, depth, height).
             // So we should scale by (sx, sy, sz).
             model = glm::scale(model, element->worldScale);
             
             // 2. Transform Ray to Local Space (Inverse Model Matrix)
             glm::mat4 invModel = glm::inverse(model);
             
             glm::vec4 rayOriginLocalV4 = invModel * glm::vec4(ray.origin, 1.0f);
             glm::vec3 rayOriginLocal = glm::vec3(rayOriginLocalV4) / rayOriginLocalV4.w; // Perspective divide (usually w=1 for affine)
             
             glm::vec4 rayDirLocalV4 = invModel * glm::vec4(ray.direction, 0.0f); // Direction has w=0
             glm::vec3 rayDirLocal = glm::normalize(glm::vec3(rayDirLocalV4));
             
             // 3. Define Local AABB (centered at 0,0,0)
             // Using final dimensions which represent the Unrotated Object size
             float w = element->finalWidth;
             float d = element->finalDepth;
             float h = element->finalHeight;
             
             glm::vec3 min = glm::vec3(-w/2.0f, -d/2.0f, -h/2.0f);
             glm::vec3 max = glm::vec3(w/2.0f, d/2.0f, h/2.0f);
             
             // 4. Intersect Local Ray with Local AABB
             Ray localRay;
             localRay.origin = rayOriginLocal;
             localRay.direction = rayDirLocal;
             
             float t = 0;
             if (Raycaster::IntersectAABB(localRay, min, max, t)) {
                 // t is distance in Local Space. 
                 // We need World Space distance for comparison?
                 // Wait, if scale is 1, distance is preserved.
                 // If scale != 1, t is deeper.
                 // Assuming scale=1 (dimensions handled by AABB size).
                 
                 // However, we want the closest object in WORLD space.
                 // t_world roughly equals t_local if no scaling.
                 // Correct logic: Calculate intersection point in Local, transform to World, check distance.
                 
                 glm::vec3 hitPointLocal = localRay.origin + localRay.direction * t;
                 glm::vec4 hitPointWorldV4 = model * glm::vec4(hitPointLocal, 1.0f);
                 glm::vec3 hitPointWorld = glm::vec3(hitPointWorldV4);
                 
                 float distWorld = glm::distance(ray.origin, hitPointWorld);
                 
                 if (distWorld < minDistance && distWorld > 0) {
                     minDistance = distWorld;
                     closestElement = element;
                 }
             }
        }
        
        for (auto& child : element->children) {
            checkIntersection(child.get());
        }
    };
    
    checkIntersection(qmlRoot.get());
    return closestElement;
}

void Maze::ProcessMouseMove(float mouseX, float mouseY, float screenWidth, float screenHeight, 
                            const glm::mat4& view, const glm::mat4& proj) {
    if (!qmlRoot) return;

    Ray ray = Raycaster::ScreenPosToWorldRay(mouseX, mouseY, screenWidth, screenHeight, view, proj);
    QMLElement* target = FindClosestElement(ray);
    
    HandleHoverEffect(target);
}

void Maze::HandleHoverEffect(QMLElement* newHover) {
    if (newHover == hoveredElement) return;

    // 1. Restore previous
    if (hoveredElement) {
        // Only if it's the stored one
        if (!originalColorStr.empty()) {
            hoveredElement->set("color", originalColorStr);
        }
    }

    // 2. Set new
    if (newHover) {
        // Filter types? User said Box or Prism.
        // Assuming all geometry is interactable.
        
        if (newHover->type != "Floor" && newHover->type != "Environment" && newHover->type != "Structure") {
             originalColorStr = newHover->getString("color", "white");
             // Set highlight
             newHover->set("color", "yellow"); // Highlight
             hoveredElement = newHover;
        } else {
             // If floor, we might not want to highlight it?
             // Reset hovered to null if we don't want to highlight floor
             hoveredElement = nullptr;
             originalColorStr = "";
        }
    } else {
        hoveredElement = nullptr;
        originalColorStr = "";
    }
}

void Maze::ProcessMouseClick(float mouseX, float mouseY, float screenWidth, float screenHeight, 
                             const glm::mat4& view, const glm::mat4& proj) {
    if (!qmlRoot) return;

    Ray ray = Raycaster::ScreenPosToWorldRay(mouseX, mouseY, screenWidth, screenHeight, view, proj);
    QMLElement* closestElement = FindClosestElement(ray);
    
    if (closestElement) {
        // Execute Script
        QMLElement* mouseArea = nullptr;
        for (auto& child : closestElement->children) {
             if (child->type == "MouseArea") {
                 mouseArea = child.get();
                 break;
             }
        }
        
        if (mouseArea) {
             std::string script = mouseArea->getString("onClicked", "");
             if (!script.empty()) {
                 std::cout << "Executing script: " << script << std::endl;
                 
                 size_t eqPos = script.find('=');
                 if (eqPos != std::string::npos) {
                      std::string left = script.substr(0, eqPos);
                      std::string right = script.substr(eqPos + 1);
                      
                      auto trim = [](std::string& s) {
                         if (s.empty()) return;
                         size_t first = s.find_first_not_of(" \t\r\n");
                         if (first == std::string::npos) { s.clear(); return; }
                         s.erase(0, first);
                         s.erase(s.find_last_not_of(" \t\r\n") + 1);
                      };
                      trim(left);
                      trim(right);
                      
                      size_t dotPos = left.find('.');
                      if (dotPos != std::string::npos) {
                          std::string targetId = left.substr(0, dotPos);
                          std::string targetProp = left.substr(dotPos + 1);
                          
                          QMLElement* target = qmlRoot->findById(targetId);
                          
                          if (!target) target = qmlRoot->findById("\"" + targetId + "\"");
                          if (!target && targetId.size() >= 2 && targetId.front() == '"') 
                                target = qmlRoot->findById(targetId.substr(1, targetId.size()-2));

                          if (target) {
                              try {
                                  float fVal = std::stof(right);
                                  target->set(targetProp, fVal);
                                  std::cout << "  SUCCESS: Set " << targetId << "." << targetProp << " to " << fVal << std::endl;
                              } catch (...) {
                                  if (right.size() >= 2 && (right.front() == '\'' || right.front() == '"')) {
                                      right = right.substr(1, right.size()-2);
                                  }
                                  target->set(targetProp, right);
                                  std::cout << "  SUCCESS: Set " << targetId << "." << targetProp << " to " << right << std::endl;
                                  
                                  // Update stored color if we just clicked the hovered element and changed its color!
                                  if (target == hoveredElement && targetProp == "color") {
                                      // Logic: we changed the base color.
                                      // But currently it's "yellow" (highlighted).
                                      // If we leave, it will restore "originalColorStr".
                                      // We should update "originalColorStr" to the new color.
                                      originalColorStr = right;
                                      
                                      // Re-apply highlight (optional, or just let it be yellow)
                                      target->set("color", "yellow");
                                  }
                              }
                          } else {
                              std::cerr << "  ERROR: Target ID '" << targetId << "' not found." << std::endl;
                          }
                      }
                 }
             }
        }
    }
}
