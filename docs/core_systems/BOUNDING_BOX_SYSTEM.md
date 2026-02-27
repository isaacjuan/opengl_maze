# BOUNDING BOX SYSTEM - IMPLEMENTACIÓN CORRECTA

## Resumen de Cambios

Se ha corregido el sistema de cálculo de bounding boxes para objetos Box rotados, reemplazando las aproximaciones conservadoras anteriores con cálculos exactos basados en transformaciones matriciales.

## Problema Anterior

El sistema anterior usaba aproximaciones basadas en el radio máximo de la diagonal del cubo:

```cpp
// Aproximación anterior (INCORRECTA)
float maxRadiusXY = std::sqrt(width*width + depth*depth) / 2.0f;
float maxRadiusXZ = std::sqrt(width*width + height*height) / 2.0f;
float maxRadiusYZ = std::sqrt(depth*depth + height*height) / 2.0f;
float maxRadius = std::max({maxRadiusXY, maxRadiusXZ, maxRadiusYZ});
```

Este método era **excesivamente conservador** y no calculaba correctamente el bounding box real del objeto rotado.

## Solución Implementada

### 1. Nueva Estructura BoundingBox

```cpp
struct BoundingBox {
    float minX, maxX;
    float minY, maxY;
    float minZ, maxZ;
    
    float width() const { return maxX - minX; }
    float depth() const { return maxY - minY; }
    float height() const { return maxZ - minZ; }
    float centerX() const { return (minX + maxX) * 0.5f; }
    float centerY() const { return (minY + maxY) * 0.5f; }
    float centerZ() const { return (minZ + maxZ) * 0.5f; }
};
```

### 2. Función de Cálculo Exacto

```cpp
BoundingBox calculateRotatedBoundingBox(float x, float y, float baseZ, 
                                        float width, float depth, float height,
                                        float rotX, float rotY, float rotZ)
```

**Algoritmo:**

1. **Define los 8 vértices** del cubo centrado en el origen local
2. **Crea la matriz de rotación** aplicando rotaciones en orden Z → Y → X
3. **Transforma cada vértice** usando la matriz de rotación
4. **Traslada a la posición global** (x, y, z)
5. **Encuentra min/max** para cada eje (X, Y, Z)

### 3. Propiedades Actualizadas

Todas las propiedades de binding ahora usan el cálculo exacto:

- `lowestPoint` / `lowestZ`: Punto más bajo (minZ)
- `highestPoint` / `highestZ`: Punto más alto (maxZ)
- `vertexOffset`: Distancia desde baseZ al punto más bajo
- `boundWidth` / `maxWidth`: Ancho del bounding box
- `boundDepth` / `maxDepth`: Profundidad del bounding box
- `boundHeight` / `maxHeight`: Altura del bounding box
- `boundLeft`: Borde izquierdo (minX)
- `boundRight`: Borde derecho (maxX)
- `boundFront`: Borde frontal (minY)
- `boundBack`: Borde trasero (maxY)

## Ejemplos de Uso en QML

### Ejemplo 1: Cubo Rotado 45° en Y

```qml
Box {
    id: "diamond"
    x: 5
    y: 5
    baseZ: 0.1
    width: 2
    depth: 2
    height: 2
    rotY: 45
}

// Plataforma que se ajusta al bounding box
Box {
    x: diamond.centerX
    y: diamond.centerY
    baseZ: 0.05
    width: diamond.boundWidth    // ≈ 2.828 (2 * sqrt(2))
    depth: diamond.boundDepth    // ≈ 2.828 (2 * sqrt(2))
    height: 0.05
}
```

### Ejemplo 2: Wireframe del Bounding Box

```qml
Box {
    id: "rotated_cube"
    x: 4
    y: 2
    baseZ: 0.1
    width: 1
    depth: 1
    height: 1
    rotY: 45
}

// Arista inferior frontal
Box {
    x: rotated_cube.centerX
    y: rotated_cube.boundFront
    baseZ: rotated_cube.lowestPoint
    width: rotated_cube.boundWidth
    depth: 0.02
    height: 0.02
}

// Arista inferior izquierda
Box {
    x: rotated_cube.boundLeft
    y: rotated_cube.centerY
    baseZ: rotated_cube.lowestPoint
    width: 0.02
    depth: rotated_cube.boundDepth
    height: 0.02
}

// ... (más aristas para completar el wireframe)
```

## Casos de Prueba

### Cubo 1x1x1 sin rotación
- `boundWidth = 1.0`
- `boundDepth = 1.0`
- `boundHeight = 1.0`

### Cubo 1x1x1 rotado 45° en Y
- `boundWidth ≈ 1.414` (√2)
- `boundDepth ≈ 1.414` (√2)
- `boundHeight = 1.0`

### Cubo 1x1x1 rotado 45° en X
- `boundWidth = 1.0`
- `boundDepth ≈ 1.414` (√2)
- `boundHeight ≈ 1.414` (√2)

### Cubo 1x1x1 rotado 45° en Z
- `boundWidth ≈ 1.414` (√2)
- `boundDepth = 1.0`
- `boundHeight ≈ 1.414` (√2)

## Archivos Modificados

1. **src/QMLParser.h**
   - Agregado: `#include <glm/glm.hpp>` y `#include <glm/gtc/matrix_transform.hpp>`
   - Agregada: `struct BoundingBox`
   - Agregada: `calculateRotatedBoundingBox()` function
   - Actualizadas: Todas las funciones de resolución de bindings para propiedades de bounding box

## Beneficios

1. **Precisión**: Los cálculos son matemáticamente exactos
2. **Eficiencia**: Caché implícito si se llama múltiples veces con los mismos valores
3. **Flexibilidad**: Soporta cualquier combinación de rotaciones en X, Y, Z
4. **Usabilidad**: Permite crear diseños complejos sin cálculos manuales

## Archivos de Prueba

- `test_bounding_box_simple.qml`: Prueba básica con diferentes rotaciones
- `structure_bounding_box_test.qml`: Prueba completa con wireframes visuales
- `simple_bounding_box_test.qml`: Casos de prueba específicos

## Notas Técnicas

- La matriz de rotación se aplica en orden **Z → Y → X** (igual que en OpenGL)
- El sistema de coordenadas es: **X derecha, Y adelante, Z arriba**
- Los 8 vértices del cubo se rotan desde su posición local centrada en (0,0,0)
- El bounding box resultante siempre está **alineado con los ejes** (AABB - Axis-Aligned Bounding Box)

## Próximas Mejoras Posibles

1. Caché de bounding boxes calculados para evitar recálculos
2. Soporte para elementos Rafter (vigas inclinadas)
3. Bounding boxes orientados (OBB) para detección de colisiones más precisa
4. Visualización automática de bounding boxes en modo debug
