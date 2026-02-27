# Sistema de Bindings con Bounding Box

## Resumen de Cambios

Se modificó el sistema de bindings de propiedades para que **siempre use el bounding box calculado** en lugar de las dimensiones originales del objeto. Esto evita interferencias y superposiciones cuando se usan bindings de posición relativa con objetos rotados.

## Problema Anterior

Antes, cuando un objeto estaba rotado, las propiedades `left`, `right`, `front`, `back`, `top`, `bottom` usaban las dimensiones originales (width, depth, height) sin considerar la rotación:

```qml
Box {
    id: base
    x: 10
    y: 10
    width: 2
    depth: 2
    rotZ: 45  // ⚠️ El bbox real es ~2.83 x 2.83
}

Box {
    x: base.right + 1  // ❌ Usaba: 10 + 2/2 + 1 = 12
                       // ✅ Debería usar: bbox.maxX + 1 ≈ 11.41 + 1 = 12.41
}
```

**Resultado:** Las cajas se superponían porque `base.right` no consideraba la rotación.

## Solución Implementada

Ahora **TODAS** las propiedades de posición relativa calculan el bounding box rotado automáticamente:

### Propiedades Modificadas (en `QMLParser.h`)

#### Ejes Horizontales (X, Y)
- **`left`** → `bbox.minX` (borde izquierdo del bounding box)
- **`right`** → `bbox.maxX` (borde derecho del bounding box)
- **`front`** → `bbox.minY` (borde frontal del bounding box)
- **`back`** → `bbox.maxY` (borde trasero del bounding box)

#### Eje Vertical (Z)
- **`top`** / `topZ` → `bbox.maxZ` (punto más alto del bounding box)
- **`bottom`** / `bottomZ` / `baseZ` → `bbox.minZ` (punto más bajo del bounding box)

### Propiedades Adicionales (ya existían)

También están disponibles propiedades explícitas con el prefijo `bound`:
- `boundLeft`, `boundRight`, `boundFront`, `boundBack`
- `boundWidth`, `boundDepth`, `boundHeight`
- `lowestPoint`, `highestPoint`

## Uso en QML

### Ejemplo Básico: Objeto Rotado

```qml
Box {
    id: base
    x: 10
    y: 10
    baseZ: 0
    width: 2
    depth: 2
    height: 1
    rotZ: 45
    showBoundingBox: true  // Ver el bbox real
}

// Box a la derecha (sin superposición)
Box {
    x: base.right + 0.5  // ✅ Usa bbox.maxX automáticamente
    y: 10
    baseZ: 0
    width: 1
    depth: 1
    height: 1
}
```

### Ejemplo: Apilar Objetos Rotados

```qml
Box {
    id: rotated
    x: 10
    y: 10
    baseZ: 0
    width: 2
    depth: 1
    height: 1.5
    rotX: 30  // Rotación en múltiples ejes
    rotY: 20
    rotZ: 45
}

// Box sobre el objeto rotado (sin interferencia)
Box {
    x: 10
    y: 10
    baseZ: rotated.top  // ✅ Usa el punto más alto del bbox
    width: 1
    depth: 1
    height: 0.5
}
```

### Ejemplo: Posicionamiento Alrededor de un Objeto

```qml
Box {
    id: center
    x: 10
    y: 10
    baseZ: 0
    width: 2
    depth: 2
    height: 2
    rotZ: 45
}

// Box a la izquierda
Box { x: center.left - 1; y: 10; baseZ: 0; width: 0.5; depth: 0.5; height: 1 }

// Box a la derecha
Box { x: center.right + 1; y: 10; baseZ: 0; width: 0.5; depth: 0.5; height: 1 }

// Box al frente
Box { x: 10; y: center.front - 1; baseZ: 0; width: 0.5; depth: 0.5; height: 1 }

// Box atrás
Box { x: 10; y: center.back + 1; baseZ: 0; width: 0.5; depth: 0.5; height: 1 }

// Box arriba
Box { x: 10; y: 10; baseZ: center.top; width: 1; depth: 1; height: 0.5 }
```

## Cálculo del Bounding Box

El bounding box se calcula usando la función `calculateRotatedBoundingBox()`:

1. **Transformación de vértices:** Rota los 8 vértices del cubo usando las rotaciones rotX, rotY, rotZ
2. **AABB (Axis-Aligned Bounding Box):** Encuentra min/max en cada eje (X, Y, Z)
3. **Resultado:** Un cubo alineado a los ejes del mundo que contiene todo el objeto rotado

### Ejemplo de Cálculo

```
Objeto original:
- width: 2, depth: 2, height: 1
- Sin rotación: bbox = 2 x 2 x 1

Objeto rotado 45° en Z:
- Los vértices se rotan
- bbox.width = 2√2 ≈ 2.83
- bbox.depth = 2√2 ≈ 2.83
- bbox.height = 1 (sin cambio)
```

## Ventajas

1. **Sin superposiciones:** Los objetos siempre se posicionan considerando el espacio real ocupado
2. **Consistencia:** El comportamiento es el mismo para objetos rotados y no rotados
3. **Simplicidad:** No es necesario usar propiedades especiales (`boundLeft`, etc.), las propiedades estándar ya funcionan correctamente
4. **Compatibilidad:** El código QML existente sigue funcionando, solo que ahora es más preciso

## Compatibilidad con Código Existente

Los archivos QML existentes seguirán funcionando, pero ahora los bindings serán más precisos:

- **Objetos sin rotación:** El resultado es idéntico (el bbox coincide con las dimensiones)
- **Objetos rotados:** Ahora se posicionan correctamente sin superposiciones

## Archivo de Prueba

Ver `structure_bbox_bindings_test.qml` para ejemplos prácticos de:
- Bindings left, right, front, back
- Binding top para apilar objetos
- Objetos con rotaciones múltiples
- Visualización de bounding boxes

## Archivos Modificados

### `/home/juan/Sync/opengl_maze/src/QMLParser.h`

**Cambios en `resolveBinding()`:**

#### Propiedades `left`, `right`, `front`, `back`
```cpp
// ANTES: Usaba dimensiones originales
return x - width * 0.5f;  // left
return x + width * 0.5f;  // right
return y - depth * 0.5f;  // front
return y + depth * 0.5f;  // back

// AHORA: Usa bounding box
BoundingBox bbox = calculateRotatedBoundingBox(x, y, baseZ, width, depth, height, rotX, rotY, rotZ);
return bbox.minX;  // left
return bbox.maxX;  // right
return bbox.minY;  // front
return bbox.maxY;  // back
```

#### Propiedades `top`, `bottom`
```cpp
// ANTES: Usaba baseZ + height
return baseZ + height;  // top
return baseZ;           // bottom

// AHORA: Usa bounding box
BoundingBox bbox = calculateRotatedBoundingBox(x, y, baseZ, width, depth, height, rotX, rotY, rotZ);
return bbox.maxZ;  // top
return bbox.minZ;  // bottom
```

## Testing

```bash
# Compilar
cd /home/juan/Sync/opengl_maze/build
cmake .. && make

# Ejecutar test
./opengl_maze ../structure_bbox_bindings_test.qml
```

**Qué observar:**
1. Bounding boxes visibles en cajas rotadas
2. Cajas posicionadas en left/right/front/back sin superposición
3. Caja superior apilada sobre el punto más alto del bbox
4. Objeto con rotación múltiple con caja encima sin interferencia

## Notas Técnicas

- El cálculo del bounding box se hace **en tiempo de binding resolution**
- No hay overhead si no se usan bindings
- El cálculo es eficiente (solo 8 transformaciones de vértices)
- Funciona con cualquier combinación de rotX, rotY, rotZ

## Conclusión

Ahora el sistema de bindings es **consistente y predecible**: siempre usa el espacio real ocupado por el objeto, independientemente de su rotación. Esto hace que sea mucho más fácil crear estructuras complejas sin preocuparse por superposiciones.
