# Sistema de Estructura y Anclajes para Construcciones de Madera

## Fecha
2024-12-21

## Objetivo
Implementar un sistema de modelado estructural para construcciones de madera que incluya:
- Puntos de apoyo entre elementos
- Anclajes y conexiones
- Validación estructural básica
- Visualización de conexiones

## Conceptos Estructurales

### 1. Puntos de Apoyo (Support Points)

#### Tipos de Apoyo
```qml
// Apoyo simple - permite rotación
Box {
    id: viga
    support: {
        type: "simple"           // simple, fixed, pinned, roller
        element: columna         // elemento sobre el que apoya
        position: "center"       // center, left, right, front, back
        offset: 0.0              // offset desde la posición
    }
}

// Apoyo fijo - no permite rotación
Box {
    id: viga_empotrada
    support: {
        type: "fixed"
        element: muro
        position: "end"
    }
}

// Apoyo articulado - permite rotación en un eje
Box {
    id: viga_articulada
    support: {
        type: "pinned"
        element: columna
        axis: "y"                // eje de rotación permitido
    }
}
```

#### Propiedades de Apoyo
- **type**: Tipo de apoyo estructural
  - `simple`: Apoyo simple (permite rotación)
  - `fixed`: Empotramiento (no permite movimiento ni rotación)
  - `pinned`: Articulado (permite rotación en un eje)
  - `roller`: Apoyo con rodillo (permite desplazamiento horizontal)
  
- **element**: Elemento sobre el que apoya (referencia por ID)
- **position**: Posición del apoyo en el elemento
- **contact**: Área de contacto (para cálculo de tensiones)

### 2. Anclajes (Anchors/Connections)

#### Tipos de Anclaje
```qml
// Mortaja y espiga
Box {
    id: travesaño
    anchor: {
        type: "mortise_tenon"    // mortaja-espiga
        to: poste
        strength: "high"         // low, medium, high
        depth: 0.05              // profundidad del ensamble
    }
}

// Clavado
Box {
    id: tablón
    anchor: {
        type: "nailed"
        to: viga
        nailCount: 4
        nailType: "16d"          // tipo de clavo
    }
}

// Atornillado
Box {
    id: refuerzo
    anchor: {
        type: "screwed"
        to: estructura
        screwCount: 6
        screwSize: "3/8"
    }
}

// Encolado
Box {
    id: laminado
    anchor: {
        type: "glued"
        to: capa_anterior
        glueType: "polyurethane"
        coverage: "full"         // full, partial
    }
}

// Conector metálico
Box {
    id: viga_principal
    anchor: {
        type: "metal_connector"
        to: columna
        connectorType: "angle_bracket"
        capacity: 500            // kg
    }
}
```

#### Propiedades de Anclaje
- **type**: Tipo de conexión
- **to**: Elemento al que se conecta
- **strength**: Resistencia de la conexión
- **visible**: Mostrar visualización del anclaje
- **color**: Color de visualización

### 3. Sintaxis QML Propuesta

#### Opción 1: Propiedad Simple
```qml
Box {
    id: viga
    baseZ: columna.top
    
    // Apoyo simple en el centro de la columna
    supportOn: columna
    supportType: "simple"
    
    // Anclaje con tornillos
    anchorTo: columna
    anchorType: "screwed"
    anchorStrength: "medium"
}
```

#### Opción 2: Objeto Anidado (más detallado)
```qml
Box {
    id: viga
    
    Support {
        on: columna
        type: "pinned"
        position: "top"
        contact: {
            area: 0.04           // m²
            pressure: 120        // kg/m²
        }
    }
    
    Anchor {
        to: muro
        type: "mortise_tenon"
        depth: 0.05
        width: 0.1
        visible: true
        color: "#FF0000"
    }
}
```

#### Opción 3: Lista de Conexiones (múltiples apoyos)
```qml
Box {
    id: viga_continua
    
    supports: [
        { on: columna1, type: "simple", position: 0.2 },
        { on: columna2, type: "simple", position: 0.8 }
    ]
    
    anchors: [
        { to: muro_izq, type: "fixed", end: "left" },
        { to: muro_der, type: "fixed", end: "right" }
    ]
}
```

### 4. Visualización

#### Indicadores Visuales
- **Apoyos**: Símbolos en los puntos de apoyo
  - Simple: Triángulo
  - Fijo: Rectángulo relleno
  - Articulado: Círculo
  - Rodillo: Círculo con ruedas

- **Anclajes**: Líneas o símbolos entre elementos
  - Mortaja-espiga: Línea verde gruesa
  - Clavado: Puntos rojos
  - Atornillado: Puntos azules
  - Encolado: Línea amarilla continua

```qml
Box {
    id: viga
    showSupports: true      // Mostrar indicadores de apoyo
    showAnchors: true       // Mostrar indicadores de anclaje
    supportColor: "#00FF00"
    anchorColor: "#0000FF"
}
```

### 5. Validación Estructural

#### Checks Automáticos
```cpp
// En StructureBuilder.cpp
void validateStructuralIntegrity(QMLElement* element) {
    // 1. Verificar que tenga apoyo
    if (!hasSupport(element) && !isFoundation(element)) {
        std::cerr << "WARNING: Element " << element->id 
                  << " has no support (floating)" << std::endl;
    }
    
    // 2. Verificar sobrecarga
    float load = calculateLoad(element);
    float capacity = calculateCapacity(element);
    if (load > capacity) {
        std::cerr << "WARNING: Element " << element->id 
                  << " is overloaded (" << load << "/" << capacity << " kg)" 
                  << std::endl;
    }
    
    // 3. Verificar anclajes suficientes
    if (requiresAnchor(element) && !hasAnchor(element)) {
        std::cerr << "WARNING: Element " << element->id 
                  << " requires anchoring for stability" << std::endl;
    }
}
```

## Implementación Propuesta

### Fase 1: Estructura Básica (Inmediata)
1. ✅ Agregar propiedades `supportOn` y `anchorTo` a QMLElement
2. ✅ Implementar parsing de estas propiedades
3. ✅ Almacenar referencias entre elementos
4. ✅ Visualización básica de conexiones

### Fase 2: Validación (Corto Plazo)
1. Calcular cargas (peso propio)
2. Verificar estabilidad básica
3. Warnings de elementos flotantes
4. Warnings de sobrecargas

### Fase 3: Análisis Avanzado (Largo Plazo)
1. Cálculo de momentos y cortantes
2. Deflexiones
3. Factores de seguridad
4. Recomendaciones de refuerzos

## Ejemplo Completo

```qml
Structure {
    // Fundación
    Box {
        id: fundacion
        x: 10, y: 10, baseZ: 0
        width: 8, depth: 8, height: 0.3
        material: "concrete"
    }
    
    // Columnas
    Box {
        id: columna1
        x: 8, y: 8
        baseZ: fundacion.top
        width: 0.2, depth: 0.2, height: 3
        texture: "textures/wood.jpg"
        
        // Apoyo en la fundación
        supportOn: fundacion
        supportType: "fixed"
    }
    
    Box {
        id: columna2
        x: 12, y: 8
        baseZ: fundacion.top
        width: 0.2, depth: 0.2, height: 3
        texture: "textures/wood.jpg"
        
        supportOn: fundacion
        supportType: "fixed"
    }
    
    // Viga entre columnas
    Box {
        id: viga_principal
        x: 10
        y: 8
        baseZ: columna1.top
        width: 4.2
        depth: 0.2
        height: 0.3
        texture: "textures/wood.jpg"
        
        // Apoya en ambas columnas
        supportOn: columna1
        supportType: "simple"
        
        // Anclaje adicional a columna2
        anchorTo: columna2
        anchorType: "metal_connector"
        anchorStrength: "high"
        
        // Mostrar conexiones
        showSupports: true
        showAnchors: true
    }
    
    // Tirante diagonal (refuerzo)
    Box {
        id: tirante
        x: 10
        y: 8
        baseZ: columna1.top - 1
        width: 0.1
        depth: 4.2
        height: 0.1
        rotX: 45
        texture: "textures/wood.jpg"
        
        anchorTo: columna1
        anchorType: "screwed"
        
        anchorTo: viga_principal
        anchorType: "screwed"
    }
}
```

## Siguientes Pasos

1. **Decidir sintaxis preferida** (Opción 1, 2 o 3)
2. **Implementar parsing** en QMLParser.h
3. **Crear sistema de referencias** entre elementos
4. **Implementar visualización** básica de conexiones
5. **Agregar validación** estructural simple
6. **Crear ejemplos** de uso

## Beneficios

- 🏗️ **Modelado realista** de estructuras de madera
- 🔍 **Validación automática** de estabilidad
- 📊 **Visualización clara** de conexiones
- 🎓 **Educativo** - enseña conceptos estructurales
- 🚀 **Extensible** - fácil agregar nuevos tipos de conexión

---

**Estado**: Documento de diseño completado, listo para implementación
