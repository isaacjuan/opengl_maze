# VISUALIZACIÓN DE BOUNDING BOX

## Implementación Completada ✅

Se ha implementado un sistema completo para visualizar los bounding boxes de objetos Box rotados en el espacio 3D.

## Características

### Propiedad `showBoundingBox`

Agrega la propiedad `showBoundingBox: true` a cualquier objeto Box para visualizar automáticamente su bounding box.

```qml
Box {
    id: "rotated_cube"
    x: 10
    y: 10
    baseZ: 0.1
    width: 2
    depth: 2
    height: 2
    rotY: 45
    showBoundingBox: true  // ← Activa la visualización
}
```

### Características del Wireframe

- **12 aristas** del bounding box (4 base + 4 techo + 4 verticales)
- **Líneas delgadas** (0.015 unidades de grosor)
- **Semi-transparente** (alpha=0.7)
- **Alineado con ejes** (AABB - Axis-Aligned Bounding Box)
- **Color heredado** de la textura por defecto

### Condiciones de Visualización

El bounding box **solo se muestra** si:
1. La propiedad `showBoundingBox: true` está presente
2. El objeto tiene **al menos una rotación** (rotX, rotY o rotZ diferente de 0)

**Nota**: Los objetos sin rotación no muestran bounding box porque el bounding box sería idéntico al objeto mismo.

## Implementación Técnica

### Archivos Modificados

1. **src/StructureBuilder.h**
   - Agregada función: `createBoundingBoxWireframe()`

2. **src/StructureBuilder.cpp**
   - Implementada función de generación de wireframe con 12 aristas
   - Integrada en `processRectangularPrism()`

### Algoritmo de Generación

```cpp
void StructureBuilder::createBoundingBoxWireframe(
    float x, float y, float baseZ,
    float width, float depth, float height,
    float rotX, float rotY, float rotZ)
{
    // 1. Calcular bounding box exacto usando transformaciones matriciales
    BoundingBox bbox = calculateRotatedBoundingBox(
        x, y, baseZ, width, depth, height, rotX, rotY, rotZ
    );
    
    // 2. Extraer dimensiones y centros
    float bboxWidth = bbox.width();
    float bboxDepth = bbox.depth();
    float bboxHeight = bbox.height();
    float centerX = bbox.centerX();
    float centerY = bbox.centerY();
    float centerZ = bbox.centerZ();
    
    // 3. Crear 12 meshes para las aristas
    //    - 4 aristas base (en minZ)
    //    - 4 aristas techo (en maxZ)
    //    - 4 aristas verticales (esquinas)
}
```

### Estructura de las Aristas

#### Aristas Base (Z mínimo)
- Frontal: Conecta (minX,minY,minZ) → (maxX,minY,minZ)
- Trasera: Conecta (minX,maxY,minZ) → (maxX,maxY,minZ)
- Izquierda: Conecta (minX,minY,minZ) → (minX,maxY,minZ)
- Derecha: Conecta (maxX,minY,minZ) → (maxX,maxY,minZ)

#### Aristas Techo (Z máximo)
- Frontal: Conecta (minX,minY,maxZ) → (maxX,minY,maxZ)
- Trasera: Conecta (minX,maxY,maxZ) → (maxX,maxY,maxZ)
- Izquierda: Conecta (minX,minY,maxZ) → (minX,maxY,maxZ)
- Derecha: Conecta (maxX,minY,maxZ) → (maxX,maxY,maxZ)

#### Aristas Verticales (Esquinas)
- Frontal-Izquierda: Conecta (minX,minY,minZ) → (minX,minY,maxZ)
- Frontal-Derecha: Conecta (maxX,minY,minZ) → (maxX,minY,maxZ)
- Trasera-Izquierda: Conecta (minX,maxY,minZ) → (minX,maxY,maxZ)
- Trasera-Derecha: Conecta (maxX,maxY,minZ) → (maxX,maxY,maxZ)

## Ejemplos de Uso

### Ejemplo 1: Cubo Rotado Simple

```qml
Box {
    x: 10
    y: 10
    baseZ: 0.1
    width: 2
    depth: 2
    height: 2
    rotY: 45
    texture: "wall.jpg"
    showBoundingBox: true
}
```

**Resultado**: Bounding box de dimensiones 2.828 × 2.000 × 2.828

### Ejemplo 2: Rotación Múltiple

```qml
Box {
    x: 10
    y: 10
    baseZ: 0.1
    width: 1.5
    depth: 1.5
    height: 1.5
    rotX: 30
    rotY: 45
    rotZ: 15
    texture: "wall.jpg"
    showBoundingBox: true
}
```

**Resultado**: Bounding box con dimensiones calculadas exactamente según las rotaciones combinadas.

### Ejemplo 3: Viga Vertical Rotada

```qml
Box {
    x: 5
    y: 5
    baseZ: 0.1
    width: 0.3
    depth: 0.3
    height: 3
    rotX: 20
    rotZ: 15
    texture: "wall.jpg"
    showBoundingBox: true
}
```

**Resultado**: Bounding box más amplio que la viga original debido a la inclinación.

## Valores Calculados (Ejemplos Reales)

Del archivo de prueba `bbox_visible_demo.qml`:

| Objeto        | Rotación      | Width Original | BBox Width Calculado | Ratio   |
|---------------|---------------|----------------|---------------------|---------|
| cube_rot_y45  | rotY: 45°     | 2.0            | 2.828               | ×1.414  |
| cube_rot_x45  | rotX: 45°     | 2.0            | 2.000               | ×1.000  |
| cube_rot_z45  | rotZ: 45°     | 2.0            | 2.828               | ×1.414  |
| multi_rot     | X:30,Y:45,Z:15| 1.5            | 2.282               | ×1.521  |
| rect_rot      | rotY: 30°     | 3.0            | 3.598               | ×1.199  |
| beam_rot      | X:20,Z:15     | 0.3            | 0.628               | ×2.094  |

**Nota**: √2 ≈ 1.414, que es el factor de escala esperado para una rotación de 45° en un plano.

## Visualización en Pantalla

Los wireframes del bounding box:
- Son **semi-transparentes** para no obstruir la vista
- Tienen **líneas delgadas** (1.5cm de grosor)
- Se **ajustan automáticamente** a las rotaciones del objeto
- Muestran el **volumen mínimo alineado con ejes** que contiene el objeto rotado

## Casos de Uso

### 1. Debugging de Rotaciones
Visualiza cómo las rotaciones afectan el espacio ocupado por un objeto.

### 2. Detección de Colisiones
El bounding box muestra el área real que debe considerarse para colisiones.

### 3. Posicionamiento Preciso
Ayuda a entender cómo un objeto rotado interactúa con otros elementos.

### 4. Validación de Bindings
Verifica visualmente que las propiedades `boundWidth`, `boundDepth`, etc. son correctas.

## Archivos de Prueba

- **bbox_visible_demo.qml**: Demostración completa con 8 ejemplos diferentes
- **test_bounding_box_simple.qml**: Casos de prueba específicos
- **structure_bounding_box_test.qml**: Prueba exhaustiva con wireframes manuales

## Comandos de Prueba

```bash
# Ejecutar demostración de bounding boxes
cd build
./opengl_maze bbox_visible_demo.qml

# Verificar meshes generados
./opengl_maze bbox_visible_demo.qml 2>&1 | grep "Total de meshes"

# Ver dimensiones calculadas
./opengl_maze bbox_visible_demo.qml 2>&1 | grep "Created bounding box"
```

## Rendimiento

- **12 meshes adicionales** por objeto con bounding box visible
- **Bajo impacto en rendimiento** (líneas delgadas, sin textura compleja)
- **Generación en tiempo de carga** (no afecta FPS durante ejecución)

## Integración con Sistema de Bindings

El sistema de bounding box visual usa la misma función `calculateRotatedBoundingBox()` que el sistema de bindings, garantizando **consistencia total** entre:

- Valores de propiedades (`boundWidth`, `boundDepth`, etc.)
- Visualización del wireframe
- Cálculos de posicionamiento

## Limitaciones Actuales

1. Solo soporta objetos **Box** (no Rafter ni otros elementos)
2. El color del wireframe es heredado de la textura por defecto
3. No hay opción para personalizar grosor o color del wireframe
4. Solo se muestra para objetos **con rotación** (optimización)

## Próximas Mejoras Posibles

1. ✨ Color personalizable del wireframe
2. ✨ Grosor ajustable de las líneas
3. ✨ Soporte para Rafter y otros elementos
4. ✨ Modo debug global para mostrar todos los bounding boxes
5. ✨ Etiquetas con dimensiones en pantalla
6. ✨ Opción para mostrar también el bounding box sin rotación (comparación)

## Conclusión

El sistema de visualización de bounding box está **completamente funcional** y proporciona una herramienta visual poderosa para:
- Entender rotaciones 3D
- Debugging de posicionamiento
- Validación de cálculos geométricos
- Diseño de escenas complejas

La implementación es **eficiente**, **precisa** y **fácil de usar** con una simple propiedad booleana.
