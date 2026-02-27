# Sistema de Anclajes Simplificado (Gravity-Based)

## Fecha
2024-12-21

## Filosofía de Diseño

**Principio Fundamental**: En construcción real, trabajas desde los **puntos de apoyo**, no desde centroides. La gravedad define todo.

### Cambio Conceptual

#### ANTES (Centroide)
```
   x,y = centro
      ↓
   [  BOX  ]
   ---------
   
```

#### AHORA (Punto de Apoyo)
```
   x,y = apoyo
      ↓
   ---------
   [  BOX  ]
```

## Implementación

### 1. Propiedad `anchorPoint`

Define dónde está el punto de referencia (x,y) del objeto:

```qml
Box {
    id: viga
    x: 10
    y: 10
    baseZ: 2
    width: 4
    depth: 0.2
    height: 0.3
    
    anchorPoint: "bottom-center"  // Punto de referencia
    // Opciones: 
    //   - "center" (default, comportamiento actual)
    //   - "bottom-center" (apoyo en el centro de la base)
    //   - "bottom-left" (esquina inferior izquierda)
    //   - "bottom-right"
    //   - "top-center"
    //   - "custom" (con anchorOffset)
}
```

### 2. Offset de Anclaje

Para posiciones precisas:

```qml
Box {
    anchorPoint: "custom"
    anchorOffset: { x: 0.1, y: -0.05, z: 0 }  // offset desde el centro
}
```

### 3. Anclajes Entre Elementos

```qml
Box {
    id: columna
    x: 10
    y: 10
    anchorPoint: "bottom-center"
}

Box {
    id: viga
    // Ancla al punto específico de la columna
    anchorTo: columna
    anchorAt: "top-center"     // dónde conecta en la columna
    anchorPoint: "bottom-left" // desde dónde conecta esta viga
    
    // Offset adicional si es necesario
    anchorOffset: { x: 0.1, y: 0, z: 0 }
}
```

### 4. Visualización de Anclajes

```qml
Box {
    showAnchorPoint: true      // Mostrar punto de anclaje (esfera pequeña)
    anchorPointColor: "#FF0000"
    anchorPointSize: 0.05
}
```

## Casos de Uso

### Caso 1: Columna Apoyada en Suelo
```qml
Box {
    id: columna
    x: 10              // coordenada del apoyo
    y: 10              // coordenada del apoyo
    baseZ: 0           // suelo
    width: 0.2
    depth: 0.2
    height: 3
    
    anchorPoint: "bottom-center"  // x,y es el centro de la base
}
```

### Caso 2: Viga Entre Dos Columnas
```qml
Box {
    id: columna1
    x: 8, y: 10
    anchorPoint: "bottom-center"
}

Box {
    id: columna2
    x: 12, y: 10
    anchorPoint: "bottom-center"
}

Box {
    id: viga
    // La viga apoya en la esquina izquierda sobre columna1
    anchorTo: columna1
    anchorAt: "top-center"
    anchorPoint: "bottom-left"
    
    width: 4.2  // llega hasta columna2 (aproximadamente)
    depth: 0.2
    height: 0.3
    
    showAnchorPoint: true
}
```

### Caso 3: Viga Inclinada (Pendiente de Techo)
```qml
Box {
    id: viga_inclinada
    anchorTo: columna
    anchorAt: "top-center"
    anchorPoint: "bottom-left"
    
    rotX: 30  // pendiente
    
    // El punto de anclaje se mantiene fijo en la rotación
}
```

## Implementación Técnica

### En QMLParser.h

```cpp
struct QMLElement {
    // ...existing fields...
    
    // Anchor system
    std::string anchorPoint = "center";  // punto de referencia
    std::string anchorTo = "";           // ID del elemento al que se ancla
    std::string anchorAt = "";           // punto en el elemento target
    bool showAnchorPoint = false;
    std::string anchorPointColor = "#FF0000";
    float anchorPointSize = 0.05f;
    
    // Offset personalizado
    struct AnchorOffset {
        float x = 0, y = 0, z = 0;
    } anchorOffset;
};
```

### Puntos de Anclaje Predefinidos

```cpp
enum class AnchorPoint {
    CENTER,
    BOTTOM_CENTER,
    BOTTOM_LEFT,
    BOTTOM_RIGHT,
    BOTTOM_FRONT,
    BOTTOM_BACK,
    TOP_CENTER,
    TOP_LEFT,
    TOP_RIGHT,
    TOP_FRONT,
    TOP_BACK,
    CUSTOM
};

glm::vec3 getAnchorOffset(AnchorPoint point, float width, float depth, float height) {
    float hw = width * 0.5f;
    float hd = depth * 0.5f;
    float hh = height * 0.5f;
    
    switch(point) {
        case AnchorPoint::CENTER:        return {0, 0, 0};
        case AnchorPoint::BOTTOM_CENTER: return {0, 0, -hh};
        case AnchorPoint::BOTTOM_LEFT:   return {-hw, 0, -hh};
        case AnchorPoint::BOTTOM_RIGHT:  return {hw, 0, -hh};
        case AnchorPoint::TOP_CENTER:    return {0, 0, hh};
        // ... más casos
        default: return {0, 0, 0};
    }
}
```

### En StructureBuilder.cpp

```cpp
void StructureBuilder::processRectangularPrism(QMLElement* element, 
                                                const LocalTransform& parentTransform) {
    // Leer punto de anclaje
    std::string anchorPointStr = element->getString("anchorPoint", "center");
    AnchorPoint anchorPoint = parseAnchorPoint(anchorPointStr);
    
    // Calcular offset del anclaje
    glm::vec3 anchorOffset = getAnchorOffset(anchorPoint, width, depth, height);
    
    // Si tiene anchorOffset custom, agregarlo
    if (element->properties.count("anchorOffset") > 0) {
        // parse custom offset
    }
    
    // Ajustar posición del centro del objeto
    // x,y es el punto de anclaje, el centro está offset
    float centerX = x - anchorOffset.x;
    float centerY = y - anchorOffset.y;
    float centerZ = z - anchorOffset.z;
    
    // Si tiene anchorTo, resolver posición desde el elemento target
    if (!element->getString("anchorTo", "").empty()) {
        resolveAnchorConnection(element, centerX, centerY, centerZ);
    }
    
    // Crear geometría en la posición del centro (como siempre)
    Mesh* mesh = createCubeMesh(0, 0, 0, width, height, depth);
    mesh->SetPosition(centerX, centerY, centerZ);
    
    // Visualizar punto de anclaje si está habilitado
    if (element->getBool("showAnchorPoint", false)) {
        createAnchorPointIndicator(x, y, z, element);
    }
}
```

## Ventajas del Sistema

1. 🎯 **Intuitivo**: Piensas en términos de "dónde apoya"
2. 🏗️ **Realista**: Así se construye en la realidad
3. 🔧 **Simple**: No requiere cálculos complejos
4. 📐 **Preciso**: Coordenadas exactas de conexión
5. 🎨 **Visual**: Puedes ver los puntos de anclaje
6. 🔗 **Conectado**: Fácil relacionar elementos
7. ⚖️ **Gravity-aware**: Compatible con cargas futuras

## Retrocompatibilidad

El comportamiento por defecto (`anchorPoint: "center"`) mantiene la compatibilidad con todo el código existente.

## Ejemplo Completo: Estructura Simple

```qml
Structure {
    // Suelo
    Box {
        id: suelo
        x: 10, y: 10, baseZ: 0
        width: 10, depth: 10, height: 0.1
        anchorPoint: "bottom-center"
    }
    
    // Columna 1
    Box {
        id: col1
        x: 8, y: 8
        baseZ: suelo.top
        width: 0.2, depth: 0.2, height: 3
        anchorPoint: "bottom-center"
        showAnchorPoint: true
        texture: "textures/wood.jpg"
    }
    
    // Columna 2
    Box {
        id: col2
        x: 12, y: 8
        baseZ: suelo.top
        width: 0.2, depth: 0.2, height: 3
        anchorPoint: "bottom-center"
        showAnchorPoint: true
        texture: "textures/wood.jpg"
    }
    
    // Viga horizontal
    Box {
        id: viga
        // Ancla su esquina izquierda al tope de col1
        anchorTo: col1
        anchorAt: "top-center"
        anchorPoint: "bottom-left"
        
        width: 4.2
        depth: 0.2
        height: 0.3
        
        showAnchorPoint: true
        anchorPointColor: "#00FF00"
        texture: "textures/wood.jpg"
    }
    
    // Visualización
    Sun { elevation: 50, azimuth: 135 }
    Environment { 
        ambientBaseStrength: 0.3
        shadowStrength: 0.6 
    }
}
```

## Siguientes Pasos

1. ✅ Implementar parsing de `anchorPoint`
2. ✅ Implementar cálculo de offset
3. ✅ Implementar `anchorTo` + `anchorAt`
4. ✅ Visualización de puntos de anclaje
5. ✅ Crear ejemplos de uso
6. ⏭️ Extender con más puntos predefinidos

---

**Estado**: Diseño completado - Listo para implementar
**Complejidad**: Baja (sin física ni cálculos estructurales)
**Impacto**: Alto (cambia la forma de pensar sobre posicionamiento)
