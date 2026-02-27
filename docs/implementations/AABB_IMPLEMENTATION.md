# AABB (Axis-Aligned Bounding Box) Implementation

## ✅ Estado: FUNCIONANDO CORRECTAMENTE

**Fecha de implementación**: 20 de diciembre de 2025  
**Última actualización**: 20 de diciembre de 2025  
**Estado**: ✅ Producción ready

## Descripción

El sistema de bounding box ahora implementa **AABB (Axis-Aligned Bounding Box)**, que es un cubo cuyos bordes están siempre alineados con los ejes del sistema de coordenadas del mundo (X, Y, Z globales), independientemente de la rotación del objeto contenido.

## Diferencia entre AABB y OBB

### AABB (Axis-Aligned Bounding Box)
- **Bordes paralelos a los ejes del mundo** (X, Y, Z)
- Más simple de calcular y renderizar
- Útil para colisiones rápidas y visualización de espacio ocupado
- El tamaño del AABB cambia cuando el objeto rota

### OBB (Oriented Bounding Box) - versión anterior
- Bordes siguen la rotación del objeto
- Más complejo de calcular
- Tamaño constante independiente de la rotación
- Útil para colisiones precisas

## Cómo funciona

### 1. Cálculo del AABB

El proceso es el siguiente:

```cpp
// 1. Transformar los 8 vértices del objeto rotado
for (int i = 0; i < 8; ++i) {
    // Rotar el vértice local
    glm::vec4 rotated = rotation * glm::vec4(localVertices[i], 1.0f);
    
    // Trasladar a posición global
    transformedVertices[i] = position + rotated;
    
    // 2. Encontrar min/max en cada eje
    minX = std::min(minX, transformedVertices[i].x);
    maxX = std::max(maxX, transformedVertices[i].x);
    // ... mismo para Y y Z
}

// 3. Crear los 8 vértices del AABB
vertices[0] = (minX, minY, minZ);  // esquina inferior-izquierda-atrás
vertices[1] = (maxX, minY, minZ);  // esquina inferior-derecha-atrás
// ... resto de esquinas
```

### 2. Renderizado del Wireframe

Se crean 12 aristas conectando los 8 vértices del AABB:

- **4 aristas en la base** (plano Z mínimo) - paralelas a X e Y
- **4 aristas en el techo** (plano Z máximo) - paralelas a X e Y  
- **4 aristas verticales** - paralelas a Z

Todas las aristas están **perfectamente alineadas** con los ejes del mundo.

## Uso en QML

```qml
Box {
    id: "cubo_rotado"
    x: 10
    y: 10
    baseZ: 0.1
    width: 2
    depth: 2
    height: 2
    rotY: 45              // Rota el objeto
    texture: "wall.jpg"
    showBoundingBox: true // ← Muestra AABB alineado a ejes del mundo
}
```

## Características visuales

- **Grosor de línea**: 0.05 unidades (bien visible)
- **Opacidad**: 100% (líneas sólidas negras)
- **Sin textura**: Las aristas son negro puro para máxima visibilidad

## Archivos modificados

1. **src/QMLParser.h**
   - Función `calculateBoundingBoxVertices()` ahora calcula AABB
   - Encuentra min/max en cada eje después de la transformación
   - Crea vértices alineados a los ejes del mundo

2. **src/StructureBuilder.cpp**
   - Función `createBoundingBoxWireframe()` actualizada
   - Comentarios clarificados indicando que son aristas AABB
   - Mensaje de log: "Created AABB wireframe (axis-aligned)"

## Ventajas del AABB

✅ **Simple y directo**: Bordes siempre paralelos a X, Y, Z  
✅ **Fácil de visualizar**: Se ve claramente el espacio ocupado en el mundo  
✅ **Útil para layout**: Muestra el área rectangular que ocupa el objeto  
✅ **Optimización de colisiones**: Test de colisión AABB es muy rápido  
✅ **Estándar de la industria**: Usado en la mayoría de motores 3D  

## Ejemplo visual

```
Objeto sin rotar:          Objeto rotado 45° en Y:
AABB = tamaño original     AABB = más grande (diagonal)

     +-----+                    +-------+
    /     /|                   /       /|
   +-----+ |                  +-------+ |
   |     | +                  |       | +
   |     |/                   |       |/
   +-----+                    +-------+

   width = 2                  AABB width ≈ 2.83
```

## Testing

Archivos de prueba:
- `test_bbox_simple.qml` - 3 cubos rotados con AABB
- `bbox_visible_demo.qml` - Múltiples ejemplos de rotaciones
- `bbox_example_simple.qml` - Ejemplo básico

Para probar:
```bash
cd build
./opengl_maze ../test_bbox_simple.qml
```

## Fecha de implementación

20 de diciembre de 2025

## Estado de pruebas

✅ **test_bbox_simple.qml** - Funcionando correctamente  
✅ **bbox_visible_demo.qml** - Funcionando correctamente  
✅ **bbox_example_simple.qml** - Funcionando correctamente  

### Pruebas realizadas
- ✅ Cubo rotado 45° en Y - AABB correcto
- ✅ Cubo rotado 30° en X - AABB correcto  
- ✅ Cubo rotado en X e Y - AABB correcto
- ✅ Aristas perfectamente alineadas a ejes X, Y, Z
- ✅ 12 aristas formando cubo perfecto
- ✅ Sin rotaciones innecesarias en las aristas
