#ifndef QML_PARSER_H
#define QML_PARSER_H

#include <string>
#include <vector>
#include <map>
#include <memory>
#include <variant>
#include <functional>
#include <fstream>
#include <sstream>
#include <iostream>
#include <cctype>
#include <cmath>
#include <algorithm>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <limits>
#include "ReactiveProperty.h"

// Forward declarations
class Mesh;

// Tipos de valores que puede tener una propiedad
using PropertyValue = std::variant<int, float, std::string, std::vector<float>>;

// Estructura para almacenar el bounding box calculado
struct BoundingBox {
    float minX, maxX;
    float minY, maxY;
    float minZ, maxZ;
    
    BoundingBox() : minX(0), maxX(0), minY(0), maxY(0), minZ(0), maxZ(0) {}
    
    float width() const { return maxX - minX; }
    float depth() const { return maxY - minY; }
    float height() const { return maxZ - minZ; }
    float centerX() const { return (minX + maxX) * 0.5f; }
    float centerY() const { return (minY + maxY) * 0.5f; }
    float centerZ() const { return (minZ + maxZ) * 0.5f; }
};

// Estructura para los 8 vértices transformados del bounding box
struct BoundingBoxVertices {
    glm::vec3 vertices[8];
    
    BoundingBoxVertices() {
        for (int i = 0; i < 8; ++i) {
            vertices[i] = glm::vec3(0.0f);
        }
    }
};

// Función para calcular AABB (Axis-Aligned Bounding Box) de un objeto rotado
// Retorna los 8 vértices del AABB alineado a los ejes del mundo
inline BoundingBoxVertices calculateBoundingBoxVertices(float x, float y, float baseZ, 
                                                         float width, float depth, float height,
                                                         float rotX, float rotY, float rotZ) {
    BoundingBoxVertices result;
    
    // Centro del objeto (z está a baseZ + height/2)
    float centerZ = baseZ + height * 0.5f;
    
    // Los 8 vértices del cubo sin rotar (centrado en el origen local)
    float hw = width * 0.5f;
    float hh = height * 0.5f;
    float hd = depth * 0.5f;
    
    glm::vec3 localVertices[8] = {
        {-hw, -hd, -hh},  // 0: izquierda-atrás-abajo
        { hw, -hd, -hh},  // 1: derecha-atrás-abajo
        { hw,  hd, -hh},  // 2: derecha-adelante-abajo
        {-hw,  hd, -hh},  // 3: izquierda-adelante-abajo
        {-hw, -hd,  hh},  // 4: izquierda-atrás-arriba
        { hw, -hd,  hh},  // 5: derecha-atrás-arriba
        { hw,  hd,  hh},  // 6: derecha-adelante-arriba
        {-hw,  hd,  hh}   // 7: izquierda-adelante-arriba
    };
    
    // Crear matriz de rotación (orden: Z -> Y -> X, igual que en OpenGL)
    glm::mat4 rotation = glm::mat4(1.0f);
    if (rotZ != 0.0f) {
        rotation = glm::rotate(rotation, glm::radians(rotZ), glm::vec3(0.0f, 0.0f, 1.0f));
    }
    if (rotY != 0.0f) {
        rotation = glm::rotate(rotation, glm::radians(rotY), glm::vec3(0.0f, 1.0f, 0.0f));
    }
    if (rotX != 0.0f) {
        rotation = glm::rotate(rotation, glm::radians(rotX), glm::vec3(1.0f, 0.0f, 0.0f));
    }
    
    // Transformar todos los vértices y encontrar min/max para AABB
    float minX = std::numeric_limits<float>::max();
    float maxX = std::numeric_limits<float>::lowest();
    float minY = std::numeric_limits<float>::max();
    float maxY = std::numeric_limits<float>::lowest();
    float minZ = std::numeric_limits<float>::max();
    float maxZ = std::numeric_limits<float>::lowest();
    
    glm::vec3 transformedVertices[8];
    for (int i = 0; i < 8; ++i) {
        // Rotar el vértice
        glm::vec4 rotated = rotation * glm::vec4(localVertices[i], 1.0f);
        
        // Trasladar a la posición global
        transformedVertices[i].x = x + rotated.x;
        transformedVertices[i].y = y + rotated.y;
        transformedVertices[i].z = centerZ + rotated.z;
        
        // Actualizar min/max para AABB
        minX = std::min(minX, transformedVertices[i].x);
        maxX = std::max(maxX, transformedVertices[i].x);
        minY = std::min(minY, transformedVertices[i].y);
        maxY = std::max(maxY, transformedVertices[i].y);
        minZ = std::min(minZ, transformedVertices[i].z);
        maxZ = std::max(maxZ, transformedVertices[i].z);
    }
    
    // Crear los 8 vértices del AABB alineado a los ejes del mundo
    result.vertices[0] = glm::vec3(minX, minY, minZ);  // 0: izquierda-atrás-abajo
    result.vertices[1] = glm::vec3(maxX, minY, minZ);  // 1: derecha-atrás-abajo
    result.vertices[2] = glm::vec3(maxX, maxY, minZ);  // 2: derecha-adelante-abajo
    result.vertices[3] = glm::vec3(minX, maxY, minZ);  // 3: izquierda-adelante-abajo
    result.vertices[4] = glm::vec3(minX, minY, maxZ);  // 4: izquierda-atrás-arriba
    result.vertices[5] = glm::vec3(maxX, minY, maxZ);  // 5: derecha-atrás-arriba
    result.vertices[6] = glm::vec3(maxX, maxY, maxZ);  // 6: derecha-adelante-arriba
    result.vertices[7] = glm::vec3(minX, maxY, maxZ);  // 7: izquierda-adelante-arriba
    
    return result;
}

// Función para calcular el offset del punto de anclaje
// Devuelve el offset desde el centro del objeto hasta el punto de anclaje
inline glm::vec3 getAnchorPointOffset(const std::string& anchorPoint, 
                                       float width, float depth, float height) {
    float hw = width * 0.5f;   // half width
    float hd = depth * 0.5f;   // half depth
    float hh = height * 0.5f;  // half height
    
    if (anchorPoint == "center") {
        return glm::vec3(0, 0, 0);
    }
    else if (anchorPoint == "bottom-center") {
        return glm::vec3(0, 0, -hh);
    }
    else if (anchorPoint == "bottom-left") {
        return glm::vec3(-hw, 0, -hh);
    }
    else if (anchorPoint == "bottom-right") {
        return glm::vec3(hw, 0, -hh);
    }
    else if (anchorPoint == "bottom-front") {
        return glm::vec3(0, -hd, -hh);
    }
    else if (anchorPoint == "bottom-back") {
        return glm::vec3(0, hd, -hh);
    }
    else if (anchorPoint == "top-center") {
        return glm::vec3(0, 0, hh);
    }
    else if (anchorPoint == "top-left") {
        return glm::vec3(-hw, 0, hh);
    }
    else if (anchorPoint == "top-right") {
        return glm::vec3(hw, 0, hh);
    }
    else if (anchorPoint == "top-front") {
        return glm::vec3(0, -hd, hh);
    }
    else if (anchorPoint == "top-back") {
        return glm::vec3(0, hd, hh);
    }
    else {
        // Por defecto, centro
        return glm::vec3(0, 0, 0);
    }
}

// Función auxiliar para calcular el bounding box de un Box rotado
inline BoundingBox calculateRotatedBoundingBox(float x, float y, float baseZ, 
                                                float width, float depth, float height,
                                                float rotX, float rotY, float rotZ) {
    BoundingBox bbox;
    
    // Centro del objeto (z está a baseZ + height/2)
    float centerZ = baseZ + height * 0.5f;
    
    // Si no hay rotación, el bounding box es trivial
    if (rotX == 0.0f && rotY == 0.0f && rotZ == 0.0f) {
        float hw = width * 0.5f;
        float hd = depth * 0.5f;
        bbox.minX = x - hw;
        bbox.maxX = x + hw;
        bbox.minY = y - hd;
        bbox.maxY = y + hd;
        bbox.minZ = baseZ;
        bbox.maxZ = baseZ + height;
        return bbox;
    }
    
    // Los 8 vértices del cubo sin rotar (centrado en el origen local)
    float hw = width * 0.5f;
    float hh = height * 0.5f;
    float hd = depth * 0.5f;
    
    glm::vec3 vertices[8] = {
        {-hw, -hd, -hh},  // 0: izquierda-atrás-abajo
        { hw, -hd, -hh},  // 1: derecha-atrás-abajo
        { hw,  hd, -hh},  // 2: derecha-adelante-abajo
        {-hw,  hd, -hh},  // 3: izquierda-adelante-abajo
        {-hw, -hd,  hh},  // 4: izquierda-atrás-arriba
        { hw, -hd,  hh},  // 5: derecha-atrás-arriba
        { hw,  hd,  hh},  // 6: derecha-adelante-arriba
        {-hw,  hd,  hh}   // 7: izquierda-adelante-arriba
    };
    
    // Crear matriz de rotación (orden: Z -> Y -> X, igual que en OpenGL)
    glm::mat4 rotation = glm::mat4(1.0f);
    if (rotZ != 0.0f) {
        rotation = glm::rotate(rotation, glm::radians(rotZ), glm::vec3(0.0f, 0.0f, 1.0f));
    }
    if (rotY != 0.0f) {
        rotation = glm::rotate(rotation, glm::radians(rotY), glm::vec3(0.0f, 1.0f, 0.0f));
    }
    if (rotX != 0.0f) {
        rotation = glm::rotate(rotation, glm::radians(rotX), glm::vec3(1.0f, 0.0f, 0.0f));
    }
    
    // Rotar todos los vértices y encontrar min/max
    bbox.minX = bbox.minY = bbox.minZ = std::numeric_limits<float>::max();
    bbox.maxX = bbox.maxY = bbox.maxZ = std::numeric_limits<float>::lowest();
    
    for (int i = 0; i < 8; ++i) {
        // Rotar el vértice
        glm::vec4 rotated = rotation * glm::vec4(vertices[i], 1.0f);
        
        // Trasladar a la posición global
        float globalX = x + rotated.x;
        float globalY = y + rotated.y;
        float globalZ = centerZ + rotated.z;
        
        // Actualizar min/max
        bbox.minX = std::min(bbox.minX, globalX);
        bbox.maxX = std::max(bbox.maxX, globalX);
        bbox.minY = std::min(bbox.minY, globalY);
        bbox.maxY = std::max(bbox.maxY, globalY);
        bbox.minZ = std::min(bbox.minZ, globalZ);
        bbox.maxZ = std::max(bbox.maxZ, globalZ);
    }
    
    return bbox;
}

// Estructura para representar un binding (Legacy/Transition)
struct PropertyBinding {
    std::string targetId;      // ID del objeto referenciado (ej: "base")
    std::string targetProperty; // Propiedad referenciada (ej: "height")
    
    PropertyBinding() = default;
    PropertyBinding(const std::string& id, const std::string& prop) 
        : targetId(id), targetProperty(prop) {}
};

// Clase base para todos los elementos
class QMLElement {
public:
    std::string type;
    std::string id;
    
    // REACTIVE STORAGE: Map of property names to Observable objects
    std::map<std::string, std::shared_ptr<Observable<PropertyValue>>> properties;
    
    std::map<std::string, PropertyBinding> bindings;  // Legacy Bindings (kept for parsing)
    std::vector<std::shared_ptr<QMLElement>> children;
    QMLElement* parent = nullptr;
    
    // Bounding box ajustado (se calcula después del ajuste por rotación)
    BoundingBox adjustedBBox;
    bool hasAdjustedBBox = false;
    
    // Sistema de orientación y apoyo
    std::string orientation = "horizontal";  // "horizontal" (default) o "vertical"
    std::string supportOn = "";              // ID del elemento sobre el que apoya
    float support = 0.0f;                    // Distancia desde el extremo del eje del elemento de apoyo (metros)
    float supportOffset = 0.0f;              // Distancia desde el extremo del eje del propio elemento (metros)
    bool showAxis = false;                   // Visualizar eje del elemento
    bool showSupportPoint = false;           // Visualizar punto de apoyo
    std::string axisColor = "#00FF00";       // Color del eje (verde)
    std::string supportPointColor = "#FF0000"; // Color del punto de apoyo (rojo)
    float supportPointSize = 0.08f;          // Tamaño del indicador de apoyo
    
    // Posición calculada del punto de apoyo (en coordenadas mundiales)
    glm::vec3 worldSupportPoint = glm::vec3(0.0f);
    bool hasSupportPoint = false;
    
    // Posición y dimensiones finales del elemento construido (para visualizaciones)
    glm::vec3 worldPosition = glm::vec3(0.0f);
    glm::vec3 worldRotation = glm::vec3(0.0f); // Stored as Euler angles (degrees)
    glm::vec3 worldScale = glm::vec3(1.0f);    // Stored global scale
    float finalWidth = 0.0f;
    float finalDepth = 0.0f;
    float finalHeight = 0.0f;
    bool hasWorldPosition = false;
    
    QMLElement(const std::string& t) : type(t) {
        initializeComputedProperties();
    }
    
    // Copy constructor for deep copying Observables
    QMLElement(const QMLElement& other) 
        : type(other.type), id(other.id), 
          bindings(other.bindings), children(other.children),
          parent(other.parent),
          adjustedBBox(other.adjustedBBox), hasAdjustedBBox(other.hasAdjustedBBox),
          orientation(other.orientation), supportOn(other.supportOn),
          support(other.support), supportOffset(other.supportOffset),
          showAxis(other.showAxis), showSupportPoint(other.showSupportPoint),
          axisColor(other.axisColor), supportPointColor(other.supportPointColor),
          supportPointSize(other.supportPointSize),
          worldSupportPoint(other.worldSupportPoint), hasSupportPoint(other.hasSupportPoint),
          worldPosition(other.worldPosition), finalWidth(other.finalWidth),
          finalDepth(other.finalDepth), finalHeight(other.finalHeight), hasWorldPosition(other.hasWorldPosition)
    {
        initializeComputedProperties(); // Initialize computed props first
        // Deep copy properties (this will update values of computed props too)
        copyPropertiesFrom(other);
    }
    
    virtual ~QMLElement() = default;

    void initializeComputedProperties() {
        // Helper to extract float
        auto toFloat = [](const PropertyValue& v) -> float {
            return std::visit([](auto&& arg) -> float {
                using T = std::decay_t<decltype(arg)>;
                if constexpr (std::is_same_v<T, float>) return arg;
                if constexpr (std::is_same_v<T, int>) return static_cast<float>(arg);
                return 0.0f;
            }, v);
        };

        // centerX = x + width / 2
        auto xObs = getObservable("x");
        auto wObs = getObservable("width");
        auto centerX = std::make_shared<Computed<PropertyValue>>([xObs, wObs, toFloat]() -> PropertyValue {
            return toFloat(xObs->get()) + toFloat(wObs->get()) * 0.5f;
        }, std::initializer_list<IReadonlyObservable<PropertyValue>*>{xObs.get(), wObs.get()});
        properties["centerX"] = centerX;

        // centerY = y + height / 2 (Using "y" as depth/height in 2D layout usually)
        auto yObs = getObservable("y");
        auto hObs = getObservable("height"); // In 3D Maze, "height" might be "depth" or "z-height"? 
        // Based on StructureBuilder: "y = grid->getFloat('y')" and "x = grid->getFloat('x')" for horizontal.
        // And "height" usually refers to Z. 
        // BUT resolveBinding previously used "y + height/2" for centerY. Let's stick to that 2D plane logic.
        auto centerY = std::make_shared<Computed<PropertyValue>>([yObs, hObs, toFloat]() -> PropertyValue {
            return toFloat(yObs->get()) + toFloat(hObs->get()) * 0.5f;
        }, std::initializer_list<IReadonlyObservable<PropertyValue>*>{yObs.get(), hObs.get()});
        properties["centerY"] = centerY;

        // right = x + width
        auto right = std::make_shared<Computed<PropertyValue>>([xObs, wObs, toFloat]() -> PropertyValue {
            return toFloat(xObs->get()) + toFloat(wObs->get());
        }, std::initializer_list<IReadonlyObservable<PropertyValue>*>{xObs.get(), wObs.get()});
        properties["right"] = right;

        // bottom = y + height
        auto bottom = std::make_shared<Computed<PropertyValue>>([yObs, hObs, toFloat]() -> PropertyValue {
            return toFloat(yObs->get()) + toFloat(hObs->get());
        }, std::initializer_list<IReadonlyObservable<PropertyValue>*>{yObs.get(), hObs.get()});
        properties["bottom"] = bottom;
        
        // topZ = z + height (Assuming Z is vertical up)
        auto zObs = getObservable("z");
        // Reuse hObs (height)
        auto topZ = std::make_shared<Computed<PropertyValue>>([zObs, hObs, toFloat]() -> PropertyValue {
             return toFloat(zObs->get()) + toFloat(hObs->get());
        }, std::initializer_list<IReadonlyObservable<PropertyValue>*>{zObs.get(), hObs.get()});
        properties["topZ"] = topZ;
    }
    
    // Helper to get or create an observable property
    std::shared_ptr<Observable<PropertyValue>> getObservable(const std::string& name) {
        if (properties.find(name) == properties.end()) {
            // Default initialize with 0.0f or empty variant if not exists
            properties[name] = std::make_shared<Observable<PropertyValue>>(PropertyValue(0.0f));
        }
        return properties[name];
    }

    // Helper to set a value (creating the observable if needed)
    void set(const std::string& name, const PropertyValue& val) {
        getObservable(name)->set(val);
    }

    // Helper to deeply copy properties from another element
    // Creates independent Observables initialized with the source's current values
    void copyPropertiesFrom(const QMLElement& other) {
        for (const auto& [key, obs] : other.properties) {
            set(key, obs->get());
        }
        // Also copy bindings? For now, yes, legacy bindings needed
        bindings = other.bindings; 
    }
    
    // Obtener propiedad con valor por defecto
    template<typename T>
    T getProperty(const std::string& name, T defaultValue) const {
        auto it = properties.find(name);
        if (it != properties.end()) {
            PropertyValue val = it->second->get(); // Dereference Observable
            if (std::holds_alternative<T>(val)) {
                return std::get<T>(val);
            }
        }
        return defaultValue;
    }
    
    float getFloat(const std::string& name, float defaultValue = 0.0f) const {
        auto it = properties.find(name);
        if (it != properties.end()) {
            PropertyValue val = it->second->get();
            if (std::holds_alternative<float>(val)) {
                return std::get<float>(val);
            } else if (std::holds_alternative<int>(val)) {
                return static_cast<float>(std::get<int>(val));
            }
        }
        return defaultValue;
    }
    
    int getInt(const std::string& name, int defaultValue = 0) const {
        auto it = properties.find(name);
        if (it != properties.end()) {
            PropertyValue val = it->second->get();
            if (std::holds_alternative<int>(val)) {
                return std::get<int>(val);
            } else if (std::holds_alternative<float>(val)) {
                return static_cast<int>(std::get<float>(val));
            }
        }
        return defaultValue;
    }
    
    std::string getString(const std::string& name, const std::string& defaultValue = "") const {
        return getProperty<std::string>(name, defaultValue);
    }
    
    std::vector<float> getArray(const std::string& name) const {
        auto it = properties.find(name);
        if (it != properties.end()) {
            PropertyValue val = it->second->get();
            if (std::holds_alternative<std::vector<float>>(val)) {
                return std::get<std::vector<float>>(val);
            }
        }
        return {};
    }
    
    bool getBool(const std::string& name, bool defaultValue = false) const {
        auto it = properties.find(name);
        if (it != properties.end()) {
            PropertyValue val = it->second->get();
            if (std::holds_alternative<int>(val)) {
                return std::get<int>(val) != 0;
            } else if (std::holds_alternative<std::string>(val)) {
                std::string s = std::get<std::string>(val);
                return s == "true" || s == "TRUE";
            }
        }
        return defaultValue;
    }
    
    // Obtener dimensiones efectivas según orientación
    // Mapea las dimensiones geométricas (width, height, length) a las dimensiones
    // del espacio mundial (X, Y, Z) según si es horizontal o vertical
    float getEffectiveWidth() const {
        // width siempre va en X (independiente de orientación)
        float w = getFloat("width", 0.2f);
        return w;
    }
    
    float getEffectiveDepth() const {
        // Para horizontal: length va en Y (depth)
        // Para vertical: height va en Y (depth del perfil)
        float len = getFloat("length", -1.0f);
        if (len < 0) {
            len = getFloat("depth", 1.0f);  // Fallback a depth (legacy)
        }
        
        if (orientation == "vertical") {
            return getFloat("height", 0.2f);  // Perfil en Y
        }
        return len;  // Longitud en Y
    }
    
    float getEffectiveHeight() const {
        // Para horizontal: height va en Z (perfil)
        // Para vertical: length va en Z (longitud)
        float len = getFloat("length", -1.0f);
        if (len < 0) {
            len = getFloat("depth", 1.0f);  // Fallback a depth (legacy)
        }
        
        if (orientation == "vertical") {
            return len;  // Longitud en Z
        }
        return getFloat("height", 0.2f);  // Perfil en Z
    }
    
    // Encontrar hijo por ID
    QMLElement* findById(const std::string& searchId);
    
    // ============================================================================
    // MÉTODOS DE CONSTRUCCIÓN (implementados en QMLParser.cpp)
    // ============================================================================
    
    // Construir el Box y retornar sus meshes
    // meshCreator: función para crear el mesh del cubo (provista por StructureBuilder)
    std::vector<Mesh*> build(QMLElement* root, 
                             std::function<Mesh*(float, float, float, float, float, float)> meshCreator,
                             glm::vec3 parentRotation = glm::vec3(0.0f),
                             glm::vec3 parentScale = glm::vec3(1.0f));
    
private:
    // Aplicar orientación: mapear geometría a dimensiones espaciales
    void applyOrientation(float geoWidth, float geoHeight, float geoLength,
                         float& outWidth, float& outDepth, float& outHeight);
    
    // Calcular posición del punto de apoyo en el espacio mundial
    glm::vec3 calculateSupportPoint(QMLElement* root, glm::vec3 parentRotation, glm::vec3 parentScale);
    
    // Calcular posición final del centro del objeto
    glm::vec3 calculatePosition(QMLElement* root, float width, float depth, float height, glm::vec3 parentRotation, glm::vec3 parentScale);
    
    // Calcular rotación final
    glm::vec3 calculateRotation(QMLElement* root, glm::vec3 parentRotation, glm::vec3 parentScale);
    

    
public:
    
    // Resolver un binding: obtener el valor de la propiedad referenciada
    PropertyValue resolveBinding(const PropertyBinding& binding, QMLElement* root) {
        if (!root) root = this;
        
        // Buscar el elemento por ID desde la raíz
        QMLElement* target = root->findById(binding.targetId);
        if (!target) {
            std::cerr << "Warning: Could not find element with id '" << binding.targetId << "'" << std::endl;
            return 0.0f;
        }
        
        // Verificar si es una propiedad calculada
        if (binding.targetProperty == "centerX") {
            // centerX = x (el centro ya es x en nuestro sistema)
            float x = target->getFloat("x", 0.0f);
            return x;
        } else if (binding.targetProperty == "centerY") {
            // centerY = y (el centro ya es y en nuestro sistema)
            float y = target->getFloat("y", 0.0f);
            return y;
        } else if (binding.targetProperty == "centerZ") {
            // centerZ = z (posición del centro en Z)
            // Si tiene baseZ, calcular z = baseZ + height/2
            if (target->properties.count("baseZ") > 0) {
                float baseZ = target->getFloat("baseZ", 0.0f);
                float height = target->getFloat("height", 0.0f);
                return baseZ + height * 0.5f;
            } else {
                return target->getFloat("z", 0.0f);
            }
        } else if (binding.targetProperty == "topZ" || binding.targetProperty == "top") {
            // topZ/top = máximo Z del bounding box (considerando rotación)
            // USAR EL BBOX AJUSTADO si está disponible (calculado después del ajuste por rotación)
            if (target->hasAdjustedBBox) {
                std::cout << "  [BINDING] Using adjusted bbox for " << target->id << ".top = " << target->adjustedBBox.maxZ << std::endl;
                return target->adjustedBBox.maxZ;
            }
            
            // Fallback: calcular bbox (para elementos sin ajuste)
            float x = target->getFloat("x", 0.0f);
            float y = target->getFloat("y", 0.0f);
            float baseZ = target->getFloat("baseZ", 0.0f);
            float width = target->getFloat("width", 0.0f);
            float depth = target->getFloat("depth", 0.0f);
            float height = target->getFloat("height", 0.0f);
            float rotX = target->getFloat("rotX", 0.0f);
            float rotY = target->getFloat("rotY", 0.0f);
            float rotZ = target->getFloat("rotZ", 0.0f);
            
            BoundingBox bbox = calculateRotatedBoundingBox(x, y, baseZ, width, depth, height, rotX, rotY, rotZ);
            std::cout << "  [BINDING] Calculated bbox for " << target->id << ".top = " << bbox.maxZ << std::endl;
            return bbox.maxZ;
        } else if (binding.targetProperty == "bottomZ" || binding.targetProperty == "baseZ" || binding.targetProperty == "bottom") {
            // bottomZ/bottom = mínimo Z del bounding box (considerando rotación)
            // USAR EL BBOX AJUSTADO si está disponible (calculado después del ajuste por rotación)
            if (target->hasAdjustedBBox) {
                return target->adjustedBBox.minZ;
            }
            
            // Fallback: calcular bbox (para elementos sin ajuste)
            float x = target->getFloat("x", 0.0f);
            float y = target->getFloat("y", 0.0f);
            float baseZ = target->getFloat("baseZ", 0.0f);
            float width = target->getFloat("width", 0.0f);
            float depth = target->getFloat("depth", 0.0f);
            float height = target->getFloat("height", 0.0f);
            float rotX = target->getFloat("rotX", 0.0f);
            float rotY = target->getFloat("rotY", 0.0f);
            float rotZ = target->getFloat("rotZ", 0.0f);
            
            BoundingBox bbox = calculateRotatedBoundingBox(x, y, baseZ, width, depth, height, rotX, rotY, rotZ);
            return bbox.minZ;
        } else if (binding.targetProperty == "left") {
            // left = bounding box mínimo X (considerando rotación)
            float x = target->getFloat("x", 0.0f);
            float y = target->getFloat("y", 0.0f);
            float baseZ = target->getFloat("baseZ", 0.0f);
            float width = target->getFloat("width", 0.0f);
            float depth = target->getFloat("depth", 0.0f);
            float height = target->getFloat("height", 0.0f);
            float rotX = target->getFloat("rotX", 0.0f);
            float rotY = target->getFloat("rotY", 0.0f);
            float rotZ = target->getFloat("rotZ", 0.0f);
            
            BoundingBox bbox = calculateRotatedBoundingBox(x, y, baseZ, width, depth, height, rotX, rotY, rotZ);
            return bbox.minX;
        } else if (binding.targetProperty == "right") {
            // right = bounding box máximo X (considerando rotación)
            float x = target->getFloat("x", 0.0f);
            float y = target->getFloat("y", 0.0f);
            float baseZ = target->getFloat("baseZ", 0.0f);
            float width = target->getFloat("width", 0.0f);
            float depth = target->getFloat("depth", 0.0f);
            float height = target->getFloat("height", 0.0f);
            float rotX = target->getFloat("rotX", 0.0f);
            float rotY = target->getFloat("rotY", 0.0f);
            float rotZ = target->getFloat("rotZ", 0.0f);
            
            BoundingBox bbox = calculateRotatedBoundingBox(x, y, baseZ, width, depth, height, rotX, rotY, rotZ);
            return bbox.maxX;
        } else if (binding.targetProperty == "front") {
            // front = bounding box mínimo Y (considerando rotación)
            float x = target->getFloat("x", 0.0f);
            float y = target->getFloat("y", 0.0f);
            float baseZ = target->getFloat("baseZ", 0.0f);
            float width = target->getFloat("width", 0.0f);
            float depth = target->getFloat("depth", 0.0f);
            float height = target->getFloat("height", 0.0f);
            float rotX = target->getFloat("rotX", 0.0f);
            float rotY = target->getFloat("rotY", 0.0f);
            float rotZ = target->getFloat("rotZ", 0.0f);
            
            BoundingBox bbox = calculateRotatedBoundingBox(x, y, baseZ, width, depth, height, rotX, rotY, rotZ);
            return bbox.minY;
        } else if (binding.targetProperty == "back") {
            // back = bounding box máximo Y (considerando rotación)
            float x = target->getFloat("x", 0.0f);
            float y = target->getFloat("y", 0.0f);
            float baseZ = target->getFloat("baseZ", 0.0f);
            float width = target->getFloat("width", 0.0f);
            float depth = target->getFloat("depth", 0.0f);
            float height = target->getFloat("height", 0.0f);
            float rotX = target->getFloat("rotX", 0.0f);
            float rotY = target->getFloat("rotY", 0.0f);
            float rotZ = target->getFloat("rotZ", 0.0f);
            
            BoundingBox bbox = calculateRotatedBoundingBox(x, y, baseZ, width, depth, height, rotX, rotY, rotZ);
            return bbox.maxY;
        } else if (binding.targetProperty == "lowestPoint" || binding.targetProperty == "lowestZ") {
            // lowestPoint: punto más bajo considerando rotación exacta
            float x = target->getFloat("x", 0.0f);
            float y = target->getFloat("y", 0.0f);
            float baseZ = target->getFloat("baseZ", 0.0f);
            float width = target->getFloat("width", 1.0f);
            float depth = target->getFloat("depth", 1.0f);
            float height = target->getFloat("height", 1.0f);
            float rotY = target->getFloat("rotY", 0.0f);
            float rotX = target->getFloat("rotX", 0.0f);
            float rotZ = target->getFloat("rotZ", 0.0f);
            
            BoundingBox bbox = calculateRotatedBoundingBox(x, y, baseZ, width, depth, height, rotX, rotY, rotZ);
            return bbox.minZ;
        } else if (binding.targetProperty == "highestPoint" || binding.targetProperty == "highestZ") {
            // highestPoint: punto más alto considerando rotación exacta
            float x = target->getFloat("x", 0.0f);
            float y = target->getFloat("y", 0.0f);
            float baseZ = target->getFloat("baseZ", 0.0f);
            float width = target->getFloat("width", 1.0f);
            float depth = target->getFloat("depth", 1.0f);
            float height = target->getFloat("height", 1.0f);
            float rotY = target->getFloat("rotY", 0.0f);
            float rotX = target->getFloat("rotX", 0.0f);
            float rotZ = target->getFloat("rotZ", 0.0f);
            
            BoundingBox bbox = calculateRotatedBoundingBox(x, y, baseZ, width, depth, height, rotX, rotY, rotZ);
            return bbox.maxZ;
        } else if (binding.targetProperty == "vertexOffset" || binding.targetProperty == "lowestOffset") {
            // vertexOffset: distancia desde baseZ hasta el punto más bajo
            float x = target->getFloat("x", 0.0f);
            float y = target->getFloat("y", 0.0f);
            float baseZ = target->getFloat("baseZ", 0.0f);
            float width = target->getFloat("width", 1.0f);
            float depth = target->getFloat("depth", 1.0f);
            float height = target->getFloat("height", 1.0f);
            float rotY = target->getFloat("rotY", 0.0f);
            float rotX = target->getFloat("rotX", 0.0f);
            float rotZ = target->getFloat("rotZ", 0.0f);
            
            BoundingBox bbox = calculateRotatedBoundingBox(x, y, baseZ, width, depth, height, rotX, rotY, rotZ);
            return bbox.minZ - baseZ;  // distancia desde baseZ al punto más bajo
        } else if (binding.targetProperty == "stackBaseZ" || binding.targetProperty == "stackOnTop") {
            // stackBaseZ: baseZ que debe usar un objeto para apilarse sobre este sin superposición
            // Retorna: bbox.maxZ (el punto más alto de este objeto)
            // El objeto que se apila debe tener su propio vertexOffset ajustado internamente
            // Uso en QML: baseZ: objeto.stackBaseZ
            float x = target->getFloat("x", 0.0f);
            float y = target->getFloat("y", 0.0f);
            float baseZ = target->getFloat("baseZ", 0.0f);
            float width = target->getFloat("width", 1.0f);
            float depth = target->getFloat("depth", 1.0f);
            float height = target->getFloat("height", 1.0f);
            float rotX = target->getFloat("rotX", 0.0f);
            float rotY = target->getFloat("rotY", 0.0f);
            float rotZ = target->getFloat("rotZ", 0.0f);
            
            BoundingBox bbox = calculateRotatedBoundingBox(x, y, baseZ, width, depth, height, rotX, rotY, rotZ);
            // Retornar el punto más alto (top) del bounding box
            // Esto es donde debe empezar el baseZ del siguiente objeto
            return bbox.maxZ;
        } else if (binding.targetProperty == "stackingOffset") {
            // stackingOffset: offset a SUMAR a top de otro objeto para apilar sin superposición
            // Si quieres apilar obj2 sobre obj1: baseZ: obj1.top + obj2.stackingOffset
            // Esto compensa el hecho de que baseZ es el centro conceptual, no el punto más bajo del bbox
            float width = target->getFloat("width", 1.0f);
            float depth = target->getFloat("depth", 1.0f);
            float height = target->getFloat("height", 1.0f);
            float rotX = target->getFloat("rotX", 0.0f);
            float rotY = target->getFloat("rotY", 0.0f);
            float rotZ = target->getFloat("rotZ", 0.0f);
            
            // Necesitamos calcular cuánto se desplaza el punto más bajo del bbox
            // desde el centro (que es donde baseZ + height/2 apunta)
            // Calculamos con baseZ temporal = 0 para obtener solo el offset relativo
            float tempBaseZ = 0.0f;
            float tempX = 0.0f;
            float tempY = 0.0f;
            BoundingBox bbox = calculateRotatedBoundingBox(tempX, tempY, tempBaseZ, width, depth, height, rotX, rotY, rotZ);
            
            // El offset de stacking es la distancia desde baseZ hasta el punto más bajo
            // negativizado (porque lo sumamos a la posición de destino)
            float centerZ = tempBaseZ + height * 0.5f;
            float minZOffset = bbox.minZ - centerZ;  // típicamente negativo para rotaciones
            
            // Para apilar correctamente: baseZ_nuevo = top_anterior - minZOffset
            // Pero como el usuario hará: baseZ: obj.top + stackingOffset
            // stackingOffset debe ser: -minZOffset
            return -minZOffset;
        } else if (binding.targetProperty == "boundWidth" || binding.targetProperty == "maxWidth") {
            // boundWidth: ancho máximo del bounding box considerando rotación exacta
            float x = target->getFloat("x", 0.0f);
            float y = target->getFloat("y", 0.0f);
            float baseZ = target->getFloat("baseZ", 0.0f);
            float width = target->getFloat("width", 1.0f);
            float depth = target->getFloat("depth", 1.0f);
            float height = target->getFloat("height", 1.0f);
            float rotY = target->getFloat("rotY", 0.0f);
            float rotX = target->getFloat("rotX", 0.0f);
            float rotZ = target->getFloat("rotZ", 0.0f);
            
            BoundingBox bbox = calculateRotatedBoundingBox(x, y, baseZ, width, depth, height, rotX, rotY, rotZ);
            return bbox.width();
        } else if (binding.targetProperty == "boundDepth" || binding.targetProperty == "maxDepth") {
            // boundDepth: profundidad máxima del bounding box considerando rotación exacta
            float x = target->getFloat("x", 0.0f);
            float y = target->getFloat("y", 0.0f);
            float baseZ = target->getFloat("baseZ", 0.0f);
            float width = target->getFloat("width", 1.0f);
            float depth = target->getFloat("depth", 1.0f);
            float height = target->getFloat("height", 1.0f);
            float rotY = target->getFloat("rotY", 0.0f);
            float rotX = target->getFloat("rotX", 0.0f);
            float rotZ = target->getFloat("rotZ", 0.0f);
            
            BoundingBox bbox = calculateRotatedBoundingBox(x, y, baseZ, width, depth, height, rotX, rotY, rotZ);
            return bbox.minX;
        } else if (binding.targetProperty == "boundRight") {
            // boundRight: borde derecho del bounding box (máximo X)
            float x = target->getFloat("x", 0.0f);
            float y = target->getFloat("y", 0.0f);
            float baseZ = target->getFloat("baseZ", 0.0f);
            float width = target->getFloat("width", 1.0f);
            float depth = target->getFloat("depth", 1.0f);
            float height = target->getFloat("height", 1.0f);
            float rotY = target->getFloat("rotY", 0.0f);
            float rotX = target->getFloat("rotX", 0.0f);
            float rotZ = target->getFloat("rotZ", 0.0f);
            
            BoundingBox bbox = calculateRotatedBoundingBox(x, y, baseZ, width, depth, height, rotX, rotY, rotZ);
            return bbox.maxX;
        } else if (binding.targetProperty == "boundFront") {
            // boundFront: borde frontal del bounding box (mínimo Y)
            float x = target->getFloat("x", 0.0f);
            float y = target->getFloat("y", 0.0f);
            float baseZ = target->getFloat("baseZ", 0.0f);
            float width = target->getFloat("width", 1.0f);
            float depth = target->getFloat("depth", 1.0f);
            float height = target->getFloat("height", 1.0f);
        }
        
        // Special cases were removed as they are now Computed properties!
        // centerX, centerY, right, bottom, etc. are now in the properties map.
        
        // Si la propiedad existe en las propiedades del objeto target (includes Computed)
        auto obs = target->getObservable(binding.targetProperty);
        if (obs) { // Check if observable was found
            return obs->get(); // Dereference Observable
        }
        
        std::cerr << "Warning: Element '" << binding.targetId << "' has no property '" 
                  << binding.targetProperty << "'" << std::endl;
        return 0.0f;
    }
    
    // Obtener float resolviendo bindings si es necesario
    float getFloatResolved(const std::string& name, float defaultValue, QMLElement* root) {
        // Primero verificar si hay un binding
        auto bindIt = bindings.find(name);
        if (bindIt != bindings.end()) {
            PropertyValue value = resolveBinding(bindIt->second, root);
            if (std::holds_alternative<float>(value)) {
                return std::get<float>(value);
            } else if (std::holds_alternative<int>(value)) {
                return static_cast<float>(std::get<int>(value));
            }
        }
        
        // Si no hay binding, usar el valor normal
        return getFloat(name, defaultValue);
    }
    
    // Obtener int resolviendo bindings si es necesario
    int getIntResolved(const std::string& name, int defaultValue, QMLElement* root) {
        // Primero verificar si hay un binding
        auto bindIt = bindings.find(name);
        if (bindIt != bindings.end()) {
            PropertyValue value = resolveBinding(bindIt->second, root);
            if (std::holds_alternative<int>(value)) {
                return std::get<int>(value);
            } else if (std::holds_alternative<float>(value)) {
                return static_cast<int>(std::get<float>(value));
            }
        }
        
        // Si no hay binding, usar el valor normal
        return getInt(name, defaultValue);
    }
    
    // Encontrar hijos por tipo
    std::vector<QMLElement*> findByType(const std::string& searchType) {
        std::vector<QMLElement*> results;
        if (type == searchType) results.push_back(this);
        for (auto& child : children) {
            auto childResults = child->findByType(searchType);
            results.insert(results.end(), childResults.begin(), childResults.end());
        }
        return results;
    }
    
    virtual void print(int indent = 0) const {
        std::string indentStr(indent * 2, ' ');
        std::cout << indentStr << type;
        if (!id.empty()) std::cout << " (id: " << id << ")";
        std::cout << " {" << std::endl;
        
        for (const auto& [key, obs] : properties) {
            std::cout << indentStr << "  " << key << ": ";
            const auto& value = obs->get();
            std::visit([](auto&& arg) {
                using T = std::decay_t<decltype(arg)>;
                if constexpr (std::is_same_v<T, int>) {
                    std::cout << arg;
                } else if constexpr (std::is_same_v<T, float>) {
                    std::cout << arg;
                } else if constexpr (std::is_same_v<T, std::string>) {
                    std::cout << "\"" << arg << "\"";
                } else if constexpr (std::is_same_v<T, std::vector<float>>) {
                    std::cout << "[";
                    for (size_t i = 0; i < arg.size(); ++i) {
                        if (i > 0) std::cout << ", ";
                        std::cout << arg[i];
                    }
                    std::cout << "]";
                }
            }, value);
            std::cout << std::endl;
        }
        
        for (const auto& child : children) {
            child->print(indent + 1);
        }
        
        std::cout << indentStr << "}" << std::endl;
    }
};

// Parser QML simplificado
class QMLParser {
public:
    std::shared_ptr<QMLElement> parse(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Error: No se pudo abrir " << filename << std::endl;
            return nullptr;
        }
        
        std::string content((std::istreambuf_iterator<char>(file)),
                           std::istreambuf_iterator<char>());
        file.close();
        
        pos = 0;
        text = content;
        currentLine = 1;
        currentFile = filename;
        hasErrors = false;
        
        skipWhitespace();
        
        try {
            auto result = parseElement();
            if (hasErrors) {
                std::cerr << "\n=== Parser terminó con errores ===" << std::endl;
                std::cerr << "Se intentará continuar, pero puede haber problemas visuales\n" << std::endl;
            }
            return result;
        } catch (const std::exception& e) {
            std::cerr << "Error fatal de parsing: " << e.what() << std::endl;
            return nullptr;
        } catch (...) {
            std::cerr << "Error desconocido durante el parsing" << std::endl;
            return nullptr;
        }
    }
    
private:
    std::string text;
    size_t pos;
    int currentLine;
    std::string currentFile;
    bool hasErrors;
    
    void reportError(const std::string& message) {
        std::cerr << "Error de sintaxis QML [" << currentFile << ":" << currentLine << "]: " << message << std::endl;
        hasErrors = true;
    }
    
    void updateLineCount(char c) {
        if (c == '\n') {
            currentLine++;
        }
    }
    
    void skipWhitespace() {
        while (pos < text.size() && (std::isspace(text[pos]) || text[pos] == '/' )) {
            // Skip whitespace
            if (std::isspace(text[pos])) {
                updateLineCount(text[pos]);
                pos++;
            }
            // Skip comments
            else if (text[pos] == '/' && pos + 1 < text.size()) {
                if (text[pos + 1] == '/') {
                    // Line comment
                    pos += 2;
                    while (pos < text.size() && text[pos] != '\n') {
                        pos++;
                    }
                    if (pos < text.size()) {
                        updateLineCount(text[pos]);
                        pos++;
                    }
                } else if (text[pos + 1] == '*') {
                    // Block comment
                    pos += 2;
                    while (pos + 1 < text.size() && !(text[pos] == '*' && text[pos + 1] == '/')) {
                        updateLineCount(text[pos]);
                        pos++;
                    }
                    if (pos + 1 < text.size()) {
                        pos += 2; // Skip */
                    }
                } else {
                    break;
                }
            } else {
                break;
            }
        }
    }
    
    std::string parseIdentifier() {
        skipWhitespace();
        std::string id;
        while (pos < text.size() && (std::isalnum(text[pos]) || text[pos] == '_' || text[pos] == '.')) {
            id += text[pos++];
        }
        return id;
    }
    
    std::string parseString() {
        skipWhitespace();
        if (pos >= text.size() || text[pos] != '"') {
            reportError("Se esperaba una comilla de apertura (\")");
            return "";
        }
        
        int startLine = currentLine;
        pos++; // Skip opening "
        
        std::string str;
        while (pos < text.size() && text[pos] != '"') {
            if (text[pos] == '\n') {
                reportError("String sin cerrar (iniciado en línea " + std::to_string(startLine) + ")");
                return str;
            }
            str += text[pos++];
        }
        
        if (pos >= text.size()) {
            reportError("String sin cerrar (iniciado en línea " + std::to_string(startLine) + ")");
            return str;
        }
        
        if (pos < text.size()) pos++; // Skip closing "
        return str;
    }
    
    // Detectar si un valor es un binding (ej: "box1.height")
    bool isBinding(const std::string& token, PropertyBinding& binding) {
        size_t dotPos = token.find('.');
        if (dotPos != std::string::npos && dotPos > 0 && dotPos < token.size() - 1) {
            binding.targetId = token.substr(0, dotPos);
            binding.targetProperty = token.substr(dotPos + 1);
            return true;
        }
        return false;
    }
    
    PropertyValue parseValue() {
        skipWhitespace();
        
        // Array [1.0, 2.0, 3.0]
        if (pos < text.size() && text[pos] == '[') {
            int arrayStartLine = currentLine;
            pos++;
            std::vector<float> arr;
            skipWhitespace();
            
            while (pos < text.size() && text[pos] != ']') {
                skipWhitespace();
                if (pos >= text.size()) {
                    reportError("Array sin cerrar (iniciado en línea " + std::to_string(arrayStartLine) + ")");
                    return arr;
                }
                
                std::string numStr;
                while (pos < text.size() && (std::isdigit(text[pos]) || text[pos] == '.' || text[pos] == '-')) {
                    numStr += text[pos++];
                }
                
                if (!numStr.empty()) {
                    try {
                        arr.push_back(std::stof(numStr));
                    } catch (...) {
                        reportError("Número inválido en array: '" + numStr + "'");
                        arr.push_back(0.0f);
                    }
                }
                
                skipWhitespace();
                if (pos < text.size() && text[pos] == ',') {
                    pos++;
                } else if (pos < text.size() && text[pos] != ']') {
                    reportError("Se esperaba ',' o ']' en array");
                    // Intentar recuperar: buscar siguiente , o ]
                    while (pos < text.size() && text[pos] != ',' && text[pos] != ']') {
                        updateLineCount(text[pos]);
                        pos++;
                    }
                    if (pos < text.size() && text[pos] == ',') pos++;
                }
            }
            
            if (pos < text.size() && text[pos] == ']') {
                pos++; // Skip ]
            } else {
                reportError("Array sin cerrar (iniciado en línea " + std::to_string(arrayStartLine) + ")");
            }
            return arr;
        }
        
        // String
        if (pos < text.size() && text[pos] == '"') {
            return parseString();
        }
        
        // Number, boolean, identifier, or EXPRESSION
        // Read until end of statement (newline, semicolon, or closing brace)
        std::string valueStr;
        int valueStartLine = currentLine;
        
        while (pos < text.size() && text[pos] != '\n' && text[pos] != ';' && text[pos] != '}') {
            // Check for comments
            if (text[pos] == '/' && pos + 1 < text.size()) {
                if (text[pos+1] == '/') break; // Line comment ends parsing
                if (text[pos+1] == '*') {
                    // Block comment inside value?
                    // Complex to handle, let's stop for now or skip
                    // For safety, stop reading value here
                    break;
                }
            }
            valueStr += text[pos++];
        }
        
        // Trim trailing whitespace
        while (!valueStr.empty() && std::isspace(valueStr.back())) {
            valueStr.pop_back();
        }
        
        if (valueStr.empty()) return 0;
        
        if (valueStr == "true") return 1;
        if (valueStr == "false") return 0;
        
        // Try to parse as single number
        bool isNumber = true;
        bool hasDecimal = false;
        // Basic number check (relaxed)
        for (size_t i = 0; i < valueStr.size(); ++i) {
            char c = valueStr[i];
            if (i == 0 && c == '-') continue;
            if (c == '.' && !hasDecimal) {
                hasDecimal = true;
                continue; 
            }
            if (!std::isdigit(c)) {
                isNumber = false;
                break;
            }
        }
        
        if (isNumber) {
            try {
                if (hasDecimal) return std::stof(valueStr);
                return std::stoi(valueStr);
            } catch (...) {
                // If conversion fails (e.g. overflow), return as string
            }
        }
        
        // If it's not a simple number/bool, return the whole string
        // This allows expressions like "modelData == -1 ? 20 : 0" to be passed as string
        return valueStr;
    }
    
    std::shared_ptr<QMLElement> parseElement() {
        skipWhitespace();
        
        std::string elementType = parseIdentifier();
        if (elementType.empty()) {
            if (pos < text.size()) {
                reportError("Se esperaba un identificador de elemento");
            }
            return nullptr;
        }
        
        auto element = std::make_shared<QMLElement>(elementType);
        int elementStartLine = currentLine;
        
        skipWhitespace();
        if (pos >= text.size()) {
            reportError("Elemento '" + elementType + "' sin cerrar (iniciado en línea " + std::to_string(elementStartLine) + ")");
            return element;
        }
        
        if (text[pos] != '{') {
            reportError("Se esperaba '{' después de '" + elementType + "'");
            // Intentar recuperar: buscar siguiente { en la misma línea o línea siguiente
            int recoveryAttempts = 0;
            while (pos < text.size() && text[pos] != '{' && recoveryAttempts < 200) {
                if (text[pos] == '}') {
                    // Encontramos un }, probablemente el cierre de otro elemento
                    // No consumir, dejar que el padre lo maneje
                    return element;
                }
                updateLineCount(text[pos]);
                pos++;
                recoveryAttempts++;
            }
            if (pos >= text.size() || text[pos] != '{') {
                reportError("No se pudo recuperar del error, saltando elemento '" + elementType + "'");
                return nullptr;  // Devolver nullptr para que el padre lo ignore
            }
        }
        
        pos++; // Skip {
        
        while (pos < text.size()) {
            skipWhitespace();
            
            if (pos >= text.size()) {
                reportError("Elemento '" + elementType + "' sin cerrar (iniciado en línea " + std::to_string(elementStartLine) + ")");
                break;
            }
            
            if (text[pos] == '}') {
                pos++;
                break;
            }
            
            // Parse property or child element
            std::string key = parseIdentifier();
            
            if (key.empty()) {
                reportError("Token inesperado: '" + std::string(1, text[pos]) + "'");
                // Intentar recuperar: saltar hasta siguiente línea o propiedad válida
                while (pos < text.size() && text[pos] != '\n' && text[pos] != '}' && text[pos] != ':') {
                    updateLineCount(text[pos]);
                    pos++;
                }
                continue;
            }
            
            skipWhitespace();
            
            if (pos >= text.size()) {
                reportError("Fin inesperado del archivo");
                break;
            }
            
            if (text[pos] == ':') {
                // Property
                pos++;
                
                try {
                    PropertyValue value = parseValue();
                    
                    // Check if it's a binding (e.g., "box1.height")
                    PropertyBinding binding;
                    if (std::holds_alternative<std::string>(value)) {
                        std::string strValue = std::get<std::string>(value);
                        // Only treat as binding if NOT a script/event handler (starts with 'on')
                        bool isScript = (key.rfind("on", 0) == 0); 
                        
                        if (!isScript && isBinding(strValue, binding)) {
                            // Es un binding, guardarlo en el mapa de bindings
                            element->bindings[key] = binding;
                        } else {
                            // Es un string normal o id
                            element->set(key, value);
                            
                            // Handle id specially
                            if (key == "id") {
                                element->id = strValue;
                            }
                        }
                    } else {
                        // No es string, es un valor normal
                        element->set(key, value);
                    }
                } catch (const std::exception& e) {
                    reportError("Error al parsear valor de propiedad '" + key + "': " + e.what());
                }
                
                // Skip optional semicolon after property
                skipWhitespace();
                if (pos < text.size() && text[pos] == ';') {
                    pos++;
                }
            } else if (text[pos] == '{') {
                // Child element (recursive)
                pos--; // Go back before {
                size_t savedPos = pos;
                pos -= key.size();
                
                try {
                    auto child = parseElement();
                    if (child) {
                        child->parent = element.get();
                        element->children.push_back(child);
                    } else {
                        // parseElement retornó nullptr, ya reportó el error
                        // Continuar con el siguiente elemento
                        skipWhitespace();
                    }
                } catch (const std::exception& e) {
                    reportError("Error al parsear elemento hijo '" + key + "': " + std::string(e.what()));
                    // Intentar recuperar: buscar el cierre del elemento hijo
                    int braceCount = 1;
                    if (pos < text.size() && text[pos] == '{') {
                        pos++; // Consumir el {
                    }
                    while (pos < text.size() && braceCount > 0) {
                        if (text[pos] == '{') braceCount++;
                        else if (text[pos] == '}') braceCount--;
                        updateLineCount(text[pos]);
                        pos++;
                    }
                }
            } else {
                reportError("Se esperaba ':' o '{' después de '" + key + "', se encontró '" + std::string(1, text[pos]) + "'");
                // Intentar recuperar: buscar siguiente propiedad o cierre
                while (pos < text.size() && text[pos] != '\n' && text[pos] != '}' && !std::isalpha(text[pos])) {
                    updateLineCount(text[pos]);
                    pos++;
                }
            }
            
            skipWhitespace();
        }
        
        return element;
    }
};

#endif // QML_PARSER_H
