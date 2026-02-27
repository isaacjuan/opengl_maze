# Corrección de Bindings con Bounding Box

**Fecha**: 20 de diciembre de 2024  
**Estado**: ✅ IMPLEMENTADO Y FUNCIONANDO

## 🎯 Problema Resuelto

**Problema anterior**: Cuando se usaban bindings de posición relativa (`left`, `right`, `front`, `back`, `top`, `bottom`), el sistema calculaba las posiciones usando las dimensiones originales del objeto (width, depth, height), **sin considerar las rotaciones**.

**Resultado**: Los objetos se superponían cuando un objeto rotado tenía un bounding box más grande que sus dimensiones originales.

### Ejemplo del problema

```qml
Box {
    id: base
    width: 2
    depth: 2
    height: 1
    rotZ: 45  // Rotación de 45 grados
}

Box {
    x: base.right  // ❌ ANTES: usaba x + width/2 = 11
                   // ✅ AHORA: usa bbox.maxX = 11.414
    // Este box se superponía con el bounding box de 'base'
}
```

## ✅ Solución Implementada

Se modificó el sistema de bindings para que **SIEMPRE use el bounding box calculado** considerando todas las rotaciones (rotX, rotY, rotZ).

### Cambios en el código

**Archivo**: `src/QMLParser.h`  
**Función**: `resolveBinding()`

#### Bindings horizontales (X, Y)

| Binding | Antes | Ahora |
|---------|-------|-------|
| `left` | `x - width/2` | `bbox.minX` (considera rotación) |
| `right` | `x + width/2` | `bbox.maxX` (considera rotación) |
| `front` | `y - depth/2` | `bbox.minY` (considera rotación) |
| `back` | `y + depth/2` | `bbox.maxY` (considera rotación) |

#### Bindings verticales (Z)

Los bindings `top` y `bottom` **ya usaban el bounding box** correctamente desde antes:
- `top` → `bbox.maxZ`
- `bottom` → `bbox.minZ`

## 📊 Propiedades disponibles

### Bindings básicos (ahora con bounding box)

```qml
Box {
    id: obj
    // ...con rotación...
}

Box {
    x: obj.left    // Borde izquierdo del bbox (minX)
    x: obj.right   // Borde derecho del bbox (maxX)
    y: obj.front   // Borde frontal del bbox (minY)
    y: obj.back    // Borde trasero del bbox (maxY)
    baseZ: obj.top     // Parte superior del bbox (maxZ)
    baseZ: obj.bottom  // Parte inferior del bbox (minZ)
}
```

### Bindings explícitos de bounding box (también disponibles)

Si quieres ser más explícito, puedes usar los nombres alternativos:

```qml
Box {
    x: obj.boundLeft    // Igual que obj.left
    x: obj.boundRight   // Igual que obj.right
    y: obj.boundFront   // Igual que obj.front
    y: obj.boundBack    // Igual que obj.back
}
```

### Otras propiedades útiles

```qml
// Dimensiones del bounding box
width: obj.boundWidth    // Ancho del bbox
depth: obj.boundDepth    // Profundidad del bbox
height: obj.boundHeight  // Altura del bbox

// Puntos extremos
baseZ: obj.lowestPoint   // Punto más bajo (igual que bottom)
baseZ: obj.highestPoint  // Punto más alto (igual que top)

// Centros
x: obj.centerX    // Centro en X
y: obj.centerY    // Centro en Y
z: obj.centerZ    // Centro en Z
```

## 🧪 Archivo de prueba

**Archivo**: `structure_bbox_bindings_test.qml`

### Escena de prueba

1. **Caja base rotada 45°** (muestra bounding box)
2. **4 cajas posicionadas** en los bordes del bounding box:
   - `leftBox` → `x: base.left`
   - `rightBox` → `x: base.right`
   - `frontBox` → `y: base.front`
   - `backBox` → `y: base.back`
3. **Caja superior** → `baseZ: base.top`
4. **Caja compleja** con rotación en 3 ejes
5. **Caja sobre la compleja** sin interferencia

### Cómo verificar

```bash
cd /home/juan/Sync/opengl_maze/build
./opengl_maze ../structure_bbox_bindings_test.qml

# Durante la ejecución:
# 1. Presiona 'V' para vista en planta
# 2. Observa que las cajas pequeñas están EXACTAMENTE
#    en los bordes del bounding box (cuadrados blancos)
# 3. NO hay superposición entre bounding boxes
```

## 💡 Casos de uso

### 1. Apilar objetos rotados

```qml
Box {
    id: rotatedBase
    rotX: 30
    rotY: 20
    rotZ: 45
}

Box {
    baseZ: rotatedBase.top  // Se coloca SOBRE el punto más alto
    // No hay superposición, sin importar las rotaciones
}
```

### 2. Alinear objetos rotados

```qml
Box {
    id: rotated
    rotZ: 60
}

Box {
    x: rotated.right  // Se alinea al borde derecho del bbox
    // Respeta el espacio real ocupado por el objeto rotado
}
```

### 3. Crear cercas alrededor de objetos rotados

```qml
Box {
    id: center
    rotX: 15
    rotY: 30
}

// Poste izquierdo
Box { x: center.left; y: center.centerY; baseZ: 0 }

// Poste derecho
Box { x: center.right; y: center.centerY; baseZ: 0 }

// Poste frontal
Box { x: center.centerX; y: center.front; baseZ: 0 }

// Poste trasero
Box { x: center.centerX; y: center.back; baseZ: 0 }
```

## 🔧 Detalles técnicos

### Cálculo del bounding box

El sistema usa la función `calculateRotatedBoundingBox()` que:

1. Crea los 8 vértices del cubo original
2. Aplica las rotaciones (rotZ → rotY → rotX)
3. Encuentra min/max en cada eje (X, Y, Z)
4. Devuelve el AABB (Axis-Aligned Bounding Box)

### Código de ejemplo

```cpp
// En QMLParser.h - resolveBinding()
else if (binding.targetProperty == "left") {
    float x = target->getFloat("x", 0.0f);
    float y = target->getFloat("y", 0.0f);
    float baseZ = target->getFloat("baseZ", 0.0f);
    float width = target->getFloat("width", 0.0f);
    float depth = target->getFloat("depth", 0.0f);
    float height = target->getFloat("height", 0.0f);
    float rotX = target->getFloat("rotX", 0.0f);
    float rotY = target->getFloat("rotY", 0.0f);
    float rotZ = target->getFloat("rotZ", 0.0f);
    
    BoundingBox bbox = calculateRotatedBoundingBox(
        x, y, baseZ, width, depth, height, rotX, rotY, rotZ
    );
    return bbox.minX;  // ← Retorna el borde REAL del objeto rotado
}
```

## 📋 Resumen de cambios

### Archivos modificados

- ✅ `src/QMLParser.h` - Función `resolveBinding()`
  - Propiedades `left`, `right`, `front`, `back` ahora calculan bounding box

### Compilación

```bash
cd /home/juan/Sync/opengl_maze/build
cmake ..
make
```

**Resultado**: ✅ Compilación exitosa sin errores

## 🎯 Resultado

### Antes ❌

```
Objeto rotado con dimensiones 2x2x1
└─ rotZ: 45°
   └─ Bounding box real: ~2.83 x 2.83
      └─ obj.right retornaba: x + 1.0 = 11.0
         └─ ❌ Box posicionada dentro del bounding box (superposición)
```

### Ahora ✅

```
Objeto rotado con dimensiones 2x2x1
└─ rotZ: 45°
   └─ Bounding box real: ~2.83 x 2.83
      └─ obj.right retorna: bbox.maxX = 11.414
         └─ ✅ Box posicionada FUERA del bounding box (sin superposición)
```

## 🔄 Compatibilidad

### Compatibilidad hacia atrás

⚠️ **BREAKING CHANGE**: Si tu código dependía de que `left`, `right`, `front`, `back` usaran las dimensiones sin rotar, necesitarás actualizar las posiciones.

### Migración

Si necesitas el comportamiento anterior (dimensiones sin rotar), puedes calcular manualmente:

```qml
// Antes (automático):
x: obj.right

// Ahora (manual para dimensiones sin rotar):
x: 10 + 1  // centerX + width/2 (pero no soporta expresiones en QML)
```

**Recomendación**: Usa los bindings nuevos con bounding box, son más correctos físicamente.

## 🚀 Beneficios

1. ✅ **Precisión física**: Las posiciones respetan el espacio real ocupado
2. ✅ **Sin superposiciones**: Los objetos no interfieren con bounding boxes
3. ✅ **Consistencia**: Mismo comportamiento para objetos rotados y no rotados
4. ✅ **Facilita el diseño**: No necesitas calcular manualmente el efecto de rotaciones
5. ✅ **Debugging visual**: Activa `showBoundingBox: true` para ver los límites

## 📝 Notas

### Limitaciones del parser QML

El parser actual **NO soporta expresiones aritméticas** en propiedades:

```qml
// ❌ NO FUNCIONA
x: base.right + 0.5

// ✅ FUNCIONA
x: base.right
```

Si necesitas offsets, tendrás que usar valores absolutos o bindings más complejos.

### Performance

El cálculo del bounding box es eficiente:
- Solo se calcula cuando se resuelve un binding
- Usa transformaciones matriciales optimizadas
- Sin impacto perceptible en el rendimiento

---

**Estado final**: ✅ Sistema completamente funcional  
**Pruebas**: ✅ Verificado con `structure_bbox_bindings_test.qml`  
**Documentación**: ✅ Completa

## 🎮 Para probar ahora

```bash
cd /home/juan/Sync/opengl_maze/build
./opengl_maze ../structure_bbox_bindings_test.qml

# Controles:
# V - Vista en planta (ver distribución desde arriba)
# F - Wireframe (ver estructura)
# L - Toggle sombras
```

¡Disfruta del posicionamiento preciso sin superposiciones! 🎉
