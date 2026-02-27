#ifndef STRUCTURE_BUILDER_H
#define STRUCTURE_BUILDER_H

#include "QMLParser.h"
#include "Mesh.h"
#include "SunCalculator.h"
#include <memory>
#include <vector>
#include <map>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

// Constantes de dimensiones por defecto
namespace StructureDefaults {
    constexpr float FLOOR_WIDTH = 22.0f;
    constexpr float FLOOR_DEPTH = 22.0f;
    constexpr float FLOOR_THICKNESS = 0.05f;
    constexpr float FLOOR_CENTER_X = 10.0f;
    constexpr float FLOOR_CENTER_Y = 10.0f;
    
    constexpr float COLUMN_DEFAULT_WIDTH = 0.3f;
    constexpr float COLUMN_DEFAULT_DEPTH = 0.3f;
    constexpr float COLUMN_DEFAULT_HEIGHT = 2.0f;
    
    constexpr float GIZMO_LENGTH = 0.5f;
    constexpr float GIZMO_THICKNESS = 0.05f;
    
    constexpr float TEXTURE_SCALE = 2.0f;
}

// Estructura para mantener el contexto de transformación local
struct LocalTransform {
    glm::vec3 position = glm::vec3(0.0f);     // Posición del padre en mundo
    glm::vec3 rotation = glm::vec3(0.0f);     // Rotación del padre
    glm::vec3 scale = glm::vec3(1.0f);        // Escala del padre
    glm::vec3 size = glm::vec3(1.0f);         // Dimensiones del padre (width, depth, height)
    
    // Transformar coordenadas locales del hijo a coordenadas globales
    glm::vec3 toGlobal(const glm::vec3& localPos) const;
    glm::vec3 toGlobalRotation(const glm::vec3& localRot) const;
};

class StructureBuilder {
public:
    std::vector<std::unique_ptr<Mesh>> buildFromQML(const std::string& filename);
    
    // Obtener configuración del sol si está definida
    const SunConfig& getSunConfig() const { return sunConfig; }
    bool hasSunConfig() const { return hasSun; }
    
    // Obtener configuración del ambiente
    const EnvironmentConfig& getEnvironmentConfig() const { return envConfig; }
    bool hasEnvironmentConfig() const { return hasEnvironment; }

    // Obtener la raíz del árbol QML para acceso externo (animaciones)
    std::shared_ptr<QMLElement> getRootElement() { return rootElement; }
    
private:
    std::vector<std::unique_ptr<Mesh>> meshes;
    // Map of texture_path -> InstancedMesh
    std::map<std::string, class InstancedMesh*> instancedMeshes;
    
    InstancedMesh* getOrCreateInstancedMesh(const std::string& texturePath, float alpha);
    
    std::map<std::string, glm::vec3> anchors;
    
    // Configuración de iluminación solar
    SunConfig sunConfig;
    bool hasSun = false;
    
    // Configuración del ambiente
    EnvironmentConfig envConfig;
    bool hasEnvironment = false;
    
    // Procesar elementos con contexto de transformación local
    void processElement(QMLElement* element, QMLElement* root, const LocalTransform& parentTransform = LocalTransform());
    void processRepeater(QMLElement* repeater, QMLElement* root, const LocalTransform& parentTransform);
    void processGrid(QMLElement* grid, QMLElement* root, const LocalTransform& parentTransform);
    
    // Método unificado para todos los prismas rectangulares (cajas)
    // Soporta: Box (también acepta los nombres legacy Floor/Column/Beam por compatibilidad)
    void processRectangularPrism(QMLElement* element, QMLElement* root, const LocalTransform& globalTransform, const LocalTransform& parentTransform);
    
    void processRafter(QMLElement* rafter, const LocalTransform& parentTransform);
    void processTextureForElement(QMLElement* element, Mesh* mesh);
    void processSun(QMLElement* sun);
    void processEnvironment(QMLElement* environment);
    
    // Calcular transformación local de un elemento prisma
    LocalTransform calculateLocalTransform(QMLElement* element, const LocalTransform& parentTransform);
    
    Mesh* createCubeMesh(float x, float y, float z, float width, float height, float depth);
    Mesh* createRafterMesh(float x, float startY, float startZ, float endY, float endZ, 
                          float width, float depth);
    
    // Helper para crear gizmos de ejes
    void createAxisGizmo(const glm::vec3& position, const glm::vec3& rotation);
    
    // Helper para crear wireframe del bounding box
    void createBoundingBoxWireframe(float x, float y, float baseZ,
                                    float width, float depth, float height,
                                    float rotX, float rotY, float rotZ);
    
    // Helper para crear indicador del punto de anclaje
    void createAnchorPointIndicator(float x, float y, float z, float size, const std::string& color);
    
    // Helper para visualizar el eje de un elemento
    void createAxisIndicator(float x, float y, float z, 
                            float width, float depth, float height,
                            const std::string& orientation,
                            const std::string& color);
    
    // Helper para crear una arista entre dos vértices
    void createEdge(const glm::vec3& start, const glm::vec3& end, 
                    float thickness, float alpha, const glm::vec3& color = glm::vec3(1.0f));
    
    // Helper para validar dimensiones
    bool validateDimension(float value, const std::string& name, float minVal, float maxVal, float defaultVal, float& outValue);
    
    // Resolver anchors
    glm::vec3 resolvePosition(QMLElement* element, QMLElement* root);

private:
    std::shared_ptr<QMLElement> rootElement;
    std::string baseDir;
};

#endif // STRUCTURE_BUILDER_H
