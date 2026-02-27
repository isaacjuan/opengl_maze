#include "QMLParser.h"
#include "Mesh.h"
#include <iostream>


// ============================================================================
// BÚSQUEDA DE ELEMENTOS
// ============================================================================

// Encontrar elemento por ID (búsqueda recursiva)
QMLElement* QMLElement::findById(const std::string& searchId) {
    // Verificar este elemento
    if (id == searchId) {
        return this;
    }
    
    // Buscar recursivamente en los hijos
    for (auto& child : children) {
        QMLElement* found = child->findById(searchId);
        if (found) {
            return found;
        }
    }
    
    return nullptr;
}

// ============================================================================
// MÉTODOS DE CONSTRUCCIÓN DE BOX
// ============================================================================

// Aplicar orientación: mapear geometría (width, height, length) 
// a dimensiones espaciales (X, Y, Z)
void QMLElement::applyOrientation(float geoWidth, float geoHeight, float geoLength,
                                  float& outWidth, float& outDepth, float& outHeight) {
    // Leer orientation desde properties (puede ser string sin comillas)
    std::string orientationStr = getString("orientation", "horizontal");
    
    if (orientationStr == "vertical") {
        // Columna: length va en Z (altura)
        outWidth = geoWidth;      // X = width (perfil)
        outDepth = geoHeight;     // Y = height (perfil)
        outHeight = geoLength;    // Z = length (longitud)
        
        // std::cout << "  [VERTICAL] " << type;
        // if (!id.empty()) std::cout << " (id: " << id << ")";
        // std::cout << " - Profile: " << geoWidth << "×" << geoHeight 
        //           << ", Length: " << geoLength << "m (vertical)" << std::endl;
    } else {
        // Viga: length va en Y (profundidad)
        outWidth = geoWidth;      // X = width (perfil)
        outDepth = geoLength;     // Y = length (longitud)
        outHeight = geoHeight;    // Z = height (perfil)
        
        if (orientationStr != "horizontal" && !orientationStr.empty()) {
            std::cout << "  WARNING: Unknown orientation '" << orientationStr 
                      << "', using 'horizontal'" << std::endl;
        }
        
        // std::cout << "  [HORIZONTAL] " << type;
        // if (!id.empty()) std::cout << " (id: " << id << ")";
        // std::cout << " - Profile: " << geoWidth << "×" << geoHeight 
        //           << ", Length: " << geoLength << "m" << std::endl;
    }
}

// Calcular posición del punto de apoyo en el espacio mundial
glm::vec3 QMLElement::calculateSupportPoint(QMLElement* root, glm::vec3 parentRotation, glm::vec3 parentScale) {
    // Leer supportOn desde properties
    std::string supportOnStr = getString("supportOn", "");
    
    if (supportOnStr.empty()) {
        // Sin apoyo especificado: usar coordenadas legacy (x, y, baseZ)
        float x = getFloatResolved("x", 0.0f, root);
        float y = getFloatResolved("y", 0.0f, root);
        float baseZ = getFloatResolved("baseZ", 0.0f, root);
        
        return glm::vec3(x, y, baseZ);
    }
    
    // Buscar elemento de apoyo
    QMLElement* supportElement = root->findById(supportOnStr);
    if (!supportElement) {
        std::cerr << "  [ERROR] Element '" << id << "': supportOn='" << supportOnStr 
                  << "' not found!" << std::endl;
        return glm::vec3(0.0f);
    }
    
    // Leer distancia de apoyo (desde el extremo del eje)
    float supportDist = getFloatResolved("support", 0.0f, root);
    
    // Obtener orientación del elemento de apoyo
    std::string supportOrientation = supportElement->getString("orientation", "horizontal");
    
    // Obtener dimensiones del elemento de apoyo (necesarias para todos los casos)
    float suppWidth = supportElement->getFloatResolved("width", 0.2f, root);
    float suppHeight = supportElement->getFloatResolved("height", 0.2f, root);
    float suppLength = supportElement->getFloatResolved("length", -1.0f, root);
    if (suppLength < 0) {
        suppLength = supportElement->getFloatResolved("depth", 1.0f, root);
    }
    
    // Intentar usar la posición mundial ya calculada (si existe)
    float suppX, suppY, suppZ;
    
    if (supportElement->hasWorldPosition) {
        // El elemento de apoyo ya fue construido, usar su posición mundial
        suppX = supportElement->worldPosition.x;
        suppY = supportElement->worldPosition.y;
        suppZ = supportElement->worldPosition.z;
        
        std::cout << "  [SUPPORT] Using world position of '" << supportOnStr 
                  << "': (" << suppX << ", " << suppY << ", " << suppZ << ")" << std::endl;
    } else {
        // El elemento de apoyo aún no fue construido, usar coordenadas legacy
        suppX = supportElement->getFloatResolved("x", 0.0f, root);
        suppY = supportElement->getFloatResolved("y", 0.0f, root);
        float suppBaseZ = supportElement->getFloatResolved("baseZ", 0.0f, root);
        
        // Calcular Z del centro (legacy)
        if (supportOrientation == "vertical") {
            suppZ = suppBaseZ + suppLength / 2.0f;
        } else {
            suppZ = suppBaseZ + suppHeight / 2.0f;
        }
        
        std::cout << "  [SUPPORT] Using legacy position of '" << supportOnStr 
                  << "': (" << suppX << ", " << suppY << ", " << suppZ << ")" << std::endl;
    }
    
    // Obtener rotación del elemento de apoyo (si existe)
    float suppRotX = supportElement->getFloatResolved("rotX", 0.0f, root);
    float suppRotY = supportElement->getFloatResolved("rotY", 0.0f, root);
    float suppRotZ = supportElement->getFloatResolved("rotZ", 0.0f, root);
    
    // Calcular punto de apoyo según orientación
    glm::vec3 supportPoint;
    
    if (supportOrientation == "vertical") {
        // Columna vertical: eje en Z, support mide desde abajo
        // El centro está en suppZ, la base está en (suppZ - suppLength/2)
        float baseZ = suppZ - suppLength / 2.0f;
        supportPoint.x = suppX;
        supportPoint.y = suppY;
        supportPoint.z = baseZ + supportDist;
        
        // std::cout << "  [SUPPORT] '" << id << "' → '" << supportOnStr 
        //           << "' (VERTICAL) at Z=" << supportPoint.z 
        //           << " (+" << supportDist << "m from base)" << std::endl;
    } else {
        // Viga horizontal: eje en Y (en coordenadas locales), support mide desde atrás
        // PERO si hay rotación, el eje puede estar en cualquier dirección
        
        // Vector del eje en coordenadas locales (antes de rotación)
        glm::vec3 axisLocal(0.0f, 1.0f, 0.0f);  // Y positivo (hacia adelante)
        
        // Si hay rotación, calcular el eje rotado
        if (suppRotX != 0.0f || suppRotY != 0.0f || suppRotZ != 0.0f || parentRotation != glm::vec3(0.0f)) {
            // 1. Local Rotation
            glm::mat4 localRotMat = glm::mat4(1.0f);
            if (suppRotZ != 0.0f) localRotMat = glm::rotate(localRotMat, glm::radians(suppRotZ), glm::vec3(0.0f, 0.0f, 1.0f));
            if (suppRotY != 0.0f) localRotMat = glm::rotate(localRotMat, glm::radians(suppRotY), glm::vec3(0.0f, 1.0f, 0.0f));
            if (suppRotX != 0.0f) localRotMat = glm::rotate(localRotMat, glm::radians(suppRotX), glm::vec3(1.0f, 0.0f, 0.0f));
            
            glm::vec3 localRotAxis = glm::vec3(localRotMat * glm::vec4(axisLocal, 0.0f));
            
            // 2. Parent Scale (Mirroring)
            glm::vec3 scaledAxis = localRotAxis * parentScale;
            // No normalization if we want to scale distance?
            // But usually axis is direction.
            // If scale is (-1,1,1), direction flips. Length stays 1 provided orthogonal axis?
            // If scale is (2,1,1), direction skews.
            // SupportDist is usually "along the element".
            // Let's assume scaledAxis is the direction vector in Parent-Scaled-Space.
            
            // 3. Parent Rotation
            glm::vec3 finalAxis = scaledAxis;
            if (parentRotation != glm::vec3(0.0f)) {
                glm::mat4 parentRotMat = glm::mat4(1.0f);
                if (parentRotation.z != 0.0f) parentRotMat = glm::rotate(parentRotMat, glm::radians(parentRotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
                if (parentRotation.y != 0.0f) parentRotMat = glm::rotate(parentRotMat, glm::radians(parentRotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
                if (parentRotation.x != 0.0f) parentRotMat = glm::rotate(parentRotMat, glm::radians(parentRotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
                
                finalAxis = glm::vec3(parentRotMat * glm::vec4(scaledAxis, 0.0f));
            }
            
            axisLocal = finalAxis;
            
            std::cout << "  [SUPPORT] Element '" << supportOnStr << "' axis dir: (" << axisLocal.x << ", " << axisLocal.y << ", " << axisLocal.z << ")" << std::endl;
        }
        
        // Calcular el extremo trasero (centro - eje * length/2)
        glm::vec3 centerPos(suppX, suppY, suppZ);
        glm::vec3 backEnd = centerPos - axisLocal * (suppLength / 2.0f);
        
        // Calcular punto de apoyo (extremo trasero + eje * supportDist)
        glm::vec3 supportPointOnAxis = backEnd + axisLocal * supportDist;
        
        supportPoint.x = supportPointOnAxis.x;
        supportPoint.y = supportPointOnAxis.y;
        supportPoint.z = supportPointOnAxis.z + suppHeight / 2.0f;  // Top del elemento
        
        // std::cout << "  [SUPPORT] '" << id << "' → '" << supportOnStr 
        //           << "' (HORIZONTAL) at (" << supportPoint.x << ", " << supportPoint.y << ", " << supportPoint.z 
        //           << ") [+" << supportDist << "m from back along axis]" << std::endl;
    }
    
    return supportPoint;
}

// Calcular posición final del centro del objeto
glm::vec3 QMLElement::calculatePosition(QMLElement* root, float width, float depth, float height, glm::vec3 parentRotation, glm::vec3 parentScale) {
    // Leer rotaciones (necesarias para ajuste de bbox y rotación alrededor de punto de apoyo)
    float rotX = getFloatResolved("rotX", 0.0f, root);
    float rotY = getFloatResolved("rotY", 0.0f, root);
    float rotZ = getFloatResolved("rotZ", 0.0f, root);
    
    // Obtener punto de apoyo (puede ser legacy x,y,baseZ o calculado desde supportOn)
    glm::vec3 supportPoint = calculateSupportPoint(root, parentRotation, parentScale);
    
    // Este es el punto de apoyo REAL en el espacio
    float pivotX = supportPoint.x;
    float pivotY = supportPoint.y;
    float pivotZ = supportPoint.z;
    
    // Aplicar supportOffset: calcular offset del centro respecto al punto de apoyo
    float supportOffsetValue = getFloatResolved("supportOffset", 0.0f, root);
    std::string orientationStr = getString("orientation", "horizontal");
    
    // Offset del centro respecto al punto de apoyo (en coordenadas locales, sin rotación)
    glm::vec3 centerOffset(0.0f);
    
    if (supportOffsetValue != 0.0f) {
        if (orientationStr == "vertical") {
            // Columna vertical: eje en Z
            // El punto de apoyo está a supportOffset m del extremo inferior
            // El centro está a height/2 del extremo inferior
            // Offset = (height/2 - supportOffset) en Z
            
            std::cout << "  [OFFSET] supportOffset=" << supportOffsetValue 
                      << "m from bottom of vertical element" << std::endl;
            
            centerOffset.z = (height / 2.0f) - supportOffsetValue;
            
        } else {
            // Viga horizontal: eje en Y
            // El punto de apoyo está a supportOffset m del extremo trasero
            // El centro está a depth/2 del extremo trasero
            // Offset = (supportOffset - depth/2) en Y
            
            std::cout << "  [OFFSET] supportOffset=" << supportOffsetValue 
                      << "m from back of horizontal element" << std::endl;
            
            centerOffset.y = supportOffsetValue - (depth / 2.0f);
            centerOffset.z = height / 2.0f;  // Centro siempre está a height/2 arriba del apoyo
        }
    } else {
        // Sin supportOffset: comportamiento legacy
        if (orientationStr == "vertical") {
            centerOffset.z = height / 2.0f;
        } else {
            centerOffset.z = height / 2.0f;
        }
    }
    
    // Si hay rotación, aplicar la rotación al offset ANTES de sumarlo al pivot
    float x, y, z;
    
    if (rotX != 0.0f || rotY != 0.0f || rotZ != 0.0f) {
        std::cout << "  [ROTATION] Rotating around support point: (" 
                  << pivotX << ", " << pivotY << ", " << pivotZ << ")" << std::endl;
        
        // Crear matriz de rotación (mismo orden que en Mesh::GetModelMatrix)
        glm::mat4 rotationMatrix = glm::mat4(1.0f);
        
        // 2. Local Rotation
        // We calculate Local Rotated Offset first.
        glm::vec3 localRotOffset = centerOffset;
        if (rotX != 0.0f || rotY != 0.0f || rotZ != 0.0f) {
             glm::mat4 localRotMat = glm::mat4(1.0f);
             if (rotZ != 0.0f) localRotMat = glm::rotate(localRotMat, glm::radians(rotZ), glm::vec3(0.0f, 0.0f, 1.0f));
             if (rotY != 0.0f) localRotMat = glm::rotate(localRotMat, glm::radians(rotY), glm::vec3(0.0f, 1.0f, 0.0f));
             if (rotX != 0.0f) localRotMat = glm::rotate(localRotMat, glm::radians(rotX), glm::vec3(1.0f, 0.0f, 0.0f));
             localRotOffset = glm::vec3(localRotMat * glm::vec4(centerOffset, 1.0f));
        }

        // 3. Apply Parent Scale (Mirroring)
        // Transform the local offset by parent scale.
        glm::vec3 scaledOffset = localRotOffset * parentScale;

        // 4. Apply Parent Rotation
        // Rotate the Scaled Offset by Parent Scale.
        glm::vec3 finalOffset = scaledOffset;
        if (parentRotation != glm::vec3(0.0f)) {
             glm::mat4 parentRotMat = glm::mat4(1.0f);
             if (parentRotation.z != 0.0f) parentRotMat = glm::rotate(parentRotMat, glm::radians(parentRotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
             if (parentRotation.y != 0.0f) parentRotMat = glm::rotate(parentRotMat, glm::radians(parentRotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
             if (parentRotation.x != 0.0f) parentRotMat = glm::rotate(parentRotMat, glm::radians(parentRotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
             finalOffset = glm::vec3(parentRotMat * glm::vec4(scaledOffset, 1.0f));
        }

        // Posición final del centro = pivot + offset transformado
        x = pivotX + finalOffset.x;
        y = pivotY + finalOffset.y;
        z = pivotZ + finalOffset.z;
        
        std::cout << "  [ROTATION] Original offset: (" << centerOffset.x << ", " << centerOffset.y << ", " << centerOffset.z << ")" << std::endl;
        std::cout << "  [SCALE]    Scaled offset: (" << scaledOffset.x << ", " << scaledOffset.y << ", " << scaledOffset.z << ")" << std::endl;
        std::cout << "  [PARENT]   Final offset: (" << finalOffset.x << ", " << finalOffset.y << ", " << finalOffset.z << ")" << std::endl;
        std::cout << "  [POS]      Final center: (" << x << ", " << y << ", " << z << ")" << std::endl;
        
        // Calcular bbox con la rotación
        float refZ = 0.0f;
        BoundingBox bbox = calculateRotatedBoundingBox(x, y, refZ, width, depth, height, rotX, rotY, rotZ);
        float centerZ = refZ + height * 0.5f;
        float vertexOffset = bbox.minZ - centerZ;
        
        // Ajustar z para que el punto más bajo del bbox toque el suelo si es necesario
        // (solo si no hay supportOffset, ya que con supportOffset el pivote es el punto de contacto)
        if (supportOffsetValue == 0.0f) {
            z = pivotZ - vertexOffset;
        }
        
        // Calcular y almacenar bbox ajustado
        float finalBaseZ = z - height * 0.5f;
        adjustedBBox = calculateRotatedBoundingBox(x, y, finalBaseZ, width, depth, height, rotX, rotY, rotZ);
        hasAdjustedBBox = true;
        
        std::cout << "  [POSITION] Center: (" << x << ", " << y << ", " << z 
                  << "), BBox: [" << adjustedBBox.minZ << " → " << adjustedBBox.maxZ << "]" << std::endl;
    } else if (parentRotation != glm::vec3(0.0f)) {
        // Even if local rotation is 0, we must apply Parent Rotation to the offset if exists
        std::cout << "  [ROTATION-PARENT] Rotating offset by parent: (" 
                  << parentRotation.x << ", " << parentRotation.y << ", " << parentRotation.z << ")" << std::endl;

        glm::mat4 rotationMatrix = glm::mat4(1.0f);
        if (parentRotation.z != 0.0f) rotationMatrix = glm::rotate(rotationMatrix, glm::radians(parentRotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
        if (parentRotation.y != 0.0f) rotationMatrix = glm::rotate(rotationMatrix, glm::radians(parentRotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
        if (parentRotation.x != 0.0f) rotationMatrix = glm::rotate(rotationMatrix, glm::radians(parentRotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
        
        glm::vec4 rotatedOffset = rotationMatrix * glm::vec4(centerOffset, 1.0f);
        
        // Apply Scale
        glm::vec3 finalOffset = glm::vec3(rotatedOffset) * parentScale;
        
        x = pivotX + finalOffset.x;
        y = pivotY + finalOffset.y;
        z = pivotZ + finalOffset.z;
        
        // BBox needs full rotation
        float rotX_full = rotX + parentRotation.x;
        float rotY_full = rotY + parentRotation.y;
        float rotZ_full = rotZ + parentRotation.z;
        
        float refZ = 0.0f;
        BoundingBox bbox = calculateRotatedBoundingBox(x, y, refZ, width, depth, height, rotX_full, rotY_full, rotZ_full);
        float centerZ = refZ + height * 0.5f;
        float vertexOffset = bbox.minZ - centerZ;
        if (supportOffsetValue == 0.0f) {
            z = pivotZ - vertexOffset;
        }
        float finalBaseZ = z - height * 0.5f;
        adjustedBBox = calculateRotatedBoundingBox(x, y, finalBaseZ, width, depth, height, rotX_full, rotY_full, rotZ_full);
        hasAdjustedBBox = true;

    } else {
        // Sin rotación: sumar offset directamente al pivot
        x = pivotX + centerOffset.x;
        y = pivotY + centerOffset.y;
        z = pivotZ + centerOffset.z;
        
        // Almacenar bbox (para consistencia)
        adjustedBBox.minX = x - width * 0.5f;
        adjustedBBox.maxX = x + width * 0.5f;
        adjustedBBox.minY = y - depth * 0.5f;
        adjustedBBox.maxY = y + depth * 0.5f;
        adjustedBBox.minZ = z - height * 0.5f;
        adjustedBBox.maxZ = z + height * 0.5f;
        hasAdjustedBBox = true;
    }
    
    // Almacenar punto de apoyo calculado (el pivot real)
    worldSupportPoint = glm::vec3(pivotX, pivotY, pivotZ);
    hasSupportPoint = true;
    
    return glm::vec3(x, y, z);
}

// Calcular rotación final
// Calcular rotación final
glm::vec3 QMLElement::calculateRotation(QMLElement* root, glm::vec3 parentRotation, glm::vec3 parentScale) {
    float rotX = getFloatResolved("rotX", 0.0f, root);
    float rotY = getFloatResolved("rotY", 0.0f, root);
    float rotZ = getFloatResolved("rotZ", 0.0f, root);
    
    // Conjugate Local Rotations based on Parent Scale (Mirroring)
    // S * R * S logic for Mirroring usually means inverting axes perpendicular to the mirror plane.
    // For Mirror X (ScaleX < 0): Invert Y and Z rotations. Keep X.
    
    float signX = (parentScale.x < 0) ? -1.0f : 1.0f;
    float signY = (parentScale.y < 0) ? -1.0f : 1.0f;
    float signZ = (parentScale.z < 0) ? -1.0f : 1.0f;
    
    // Apply logic cumulatively (this handles multiple axis mirroring, S_xyz = S_z S_y S_x)
    // EXPERIMENTAL: Inverting rotX for MirrorX to flip Y-slope?
    // User expects "Mirror" to flip the slant.
    if (signX < 0) { rotY = -rotY; rotZ = -rotZ; rotX = -rotX; }
    // Apply conjugation to local rotations
    // For Mirroring, we invert rotations to achieve visual symmetry.
    // Specifically for MirrorX, inverting RotX ensures Y-axis slopes flip (creating roof/gable symmetry).
    if (signX < 0) { rotX = -rotX; rotY = -rotY; rotZ = -rotZ; }
    if (signY < 0) { rotX = -rotX; rotZ = -rotZ; }
    if (signZ < 0) { rotX = -rotX; rotY = -rotY; }

    // Final Rotation is Parent + Conjugated Local
    // We sum Euler angles as an approximation for typical scene graph composition.
    float totalRotX = parentRotation.x + rotX;
    float totalRotY = parentRotation.y + rotY;
    float totalRotZ = parentRotation.z + rotZ;

    return glm::vec3(totalRotX, totalRotY, totalRotZ);
}



// Método principal: construir el Box y retornar sus meshes
std::vector<Mesh*> QMLElement::build(QMLElement* root, 
                                      std::function<Mesh*(float, float, float, float, float, float)> meshCreator,
                                      glm::vec3 parentRotation,
                                      glm::vec3 parentScale) {
    std::vector<Mesh*> meshes;
    
    try {
        // 1. Leer geometría básica
        float geoWidth = getFloatResolved("width", 0.2f, root);
        float geoHeight = getFloatResolved("height", 0.2f, root);
        
        // Leer length (nueva propiedad), fallback a depth (legacy)
        float geoLength = getFloatResolved("length", -1.0f, root);
        if (geoLength < 0) {
            geoLength = getFloatResolved("depth", 1.0f, root);
        }
        
        // Soportar "thickness" como alias de "height" para Floor
        if (type == "Floor" && (properties.count("thickness") > 0 || bindings.count("thickness") > 0)) {
            geoHeight = getFloatResolved("thickness", 0.05f, root);
        }
        
        // 2. Aplicar orientación
        float width, depth, height;
        applyOrientation(geoWidth, geoHeight, geoLength, width, depth, height);
        
        // 3. Calcular posición
        glm::vec3 position = calculatePosition(root, width, depth, height, parentRotation, parentScale);
        
        // Calcular rotación final
    glm::vec3 rotation = calculateRotation(root, parentRotation, parentScale);
    
    // Store global transform properties for Raycasting/Interaction
    this->worldRotation = rotation;
    this->worldScale = parentScale;
    this->worldPosition = position;
    this->hasWorldPosition = true;
    
    // 5. Guardar información para visualizaciones posteriores
    // (finalWidth, finalDepth, finalHeight are already set by calculatePosition's internal logic
    // or applyOrientation, and are used for mesh creation below)
    finalWidth = width;
    finalDepth = depth;
    finalHeight = height;
        
        // 6. Crear mesh principal usando el creador provisto
        Mesh* mesh = meshCreator(0, 0, 0, width, height, depth);
        if (mesh) {
            mesh->SetPosition(position.x, position.y, position.z);
            mesh->SetRotation(rotation.x, rotation.y, rotation.z);
            // Apply scale (combine element dimensions with parent scale)
            // createCubeMesh sets initial scale to (width, depth, height).
            // We must preserve these dimensions while applying the parent's scale (e.g. mirroring).
            mesh->SetScale(width * parentScale.x, depth * parentScale.y, height * parentScale.z);
            
            // Aplicar transparencia
            float alpha = getFloatResolved("alpha", 1.0f, root);
            if (alpha != 1.0f) {
                mesh->SetAlpha(alpha);
            }
            
            float opacity = getFloatResolved("opacity", -1.0f, root);
            if (opacity >= 0.0f) {
                mesh->SetAlpha(opacity);
            }
            
            meshes.push_back(mesh);
        }
        
        // 6. Visualizaciones de debug se manejan en StructureBuilder por ahora
        // (showBoundingBox, showAxis, showSupportPoint)
        
    } catch (const std::exception& e) {
        std::cerr << "ERROR building " << type << " (id: " << id << "): " << e.what() << std::endl;
    }
    
    return meshes;
}
