# Ejemplo: Cubos Rotados Apilados

**Archivo**: `structure_rotated_cubes_stacked.qml`  
**Fecha**: 20 de diciembre de 2024

## 📋 Descripción

Ejemplo simple que demuestra el sistema de bindings con bounding box usando dos cubos rotados 45° en el eje X, apilados uno sobre otro.

## 🎯 Objetivos del Ejemplo

1. **Demostrar rotación en eje X**: Cubos rotados 45 grados
2. **Mostrar apilamiento correcto**: Usar binding `top` con bounding box
3. **Visualizar bounding boxes**: Ver el espacio real ocupado por objetos rotados
4. **Comparación**: Incluir un cubo sin rotar como referencia

## 📦 Elementos de la Escena

### 1. Base Plana (20x20)

```qml
Box {
    id: base
    x: 10
    y: 10
    baseZ: 0
    width: 20
    depth: 20
    height: 0.2
    texture: "textures/wood.jpg"
}
```

**Propósito**: Superficie base sobre la cual se apilan los cubos.

### 2. Primer Cubo Rotado

```qml
Box {
    id: cube1
    x: 10
    y: 10
    baseZ: base.top  // ← Binding: posicionado sobre la base
    width: 2
    depth: 2
    height: 2
    rotX: 45  // ← Rotación de 45° en eje X
    texture: "textures/brick.jpg"
    showBoundingBox: true  // ← Mostrar bounding box
}
```

**Propósito**: 
- Demostrar rotación en eje X
- Mostrar cómo el bounding box se expande con la rotación
- Base para el segundo cubo

**Bounding Box**:
- Dimensiones originales: 2x2x2
- Con rotación 45° en X: ~2.0 x 2.83 x 2.83
- Altura máxima (bbox.maxZ): ~3.03 desde baseZ

### 3. Segundo Cubo Rotado (Apilado)

```qml
Box {
    id: cube2
    x: 10
    y: 10
    baseZ: cube1.top  // ← Binding: usa bbox.maxZ del primer cubo
    width: 2
    depth: 2
    height: 2
    rotX: 45
    texture: "textures/metal.jpg"
    showBoundingBox: true
}
```

**Propósito**:
- Demostrar apilamiento correcto usando binding `top`
- El binding `cube1.top` automáticamente usa `bbox.maxZ`
- **SIN superposición** gracias al sistema de bounding box

**Resultado**:
- Se posiciona EXACTAMENTE sobre el punto más alto del primer cubo
- No hay interferencia entre los bounding boxes
- Apilamiento físicamente correcto

### 4. Cubo de Referencia

```qml
Box {
    id: reference
    x: 14  // Desplazado 4 unidades en X
    y: 10
    baseZ: base.top
    width: 2
    depth: 2
    height: 2
    texture: "textures/brick.jpg"
    alpha: 0.5  // Semi-transparente
}
```

**Propósito**:
- Comparación visual con un cubo sin rotar
- Muestra cómo las dimensiones cambian con la rotación
- Semi-transparente para no obstruir la vista

## 🎨 Configuración Visual

### Iluminación

```qml
Sun {
    elevation: 50  // 50° sobre el horizonte
    azimuth: 135   // Desde el sureste
}

Environment {
    ambientBaseStrength: 0.3
    skyLightBase: 0.2
    shadowStrength: 0.6
}
```

**Configuración optimizada** para ver claramente:
- Las caras de los cubos rotados
- Las sombras que definen la geometría
- Los bounding boxes (wireframe blanco)

## 🔍 Qué Observar

### Vista Normal (Perspectiva)

1. **Cubos rotados**: Forma de diamante al rotar 45° en X
2. **Bounding boxes**: Rectángulos blancos alineados a ejes del mundo
3. **Apilamiento**: Segundo cubo perfectamente sobre el primero
4. **Sombras**: Ayudan a ver la rotación y separación

### Vista en Planta (Tecla V)

1. **Proyección XY**: Ver la disposición horizontal
2. **Separación en Z**: Los cubos están claramente separados
3. **Bounding boxes**: Coinciden exactamente con los límites reales
4. **Sin superposición**: Espaciado correcto entre objetos

## 📐 Cálculos Matemáticos

### Sin Rotación
```
Cubo 2x2x2 sin rotar:
  width:  2.0
  depth:  2.0
  height: 2.0
  bbox = dimensiones originales
```

### Con Rotación 45° en X
```
Cubo 2x2x2 rotado 45° en X:
  bbox.width:  2.0 (sin cambio en X)
  bbox.depth:  2.0 × √2 ≈ 2.83
  bbox.height: 2.0 × √2 ≈ 2.83
  
Altura desde baseZ al punto más alto:
  Δz = 1.0 + (√2 - 1) ≈ 1.414
  Punto más alto ≈ baseZ + 2.83
```

### Posicionamiento del Segundo Cubo
```
cube1.baseZ = base.top = 0.2
cube1.top = bbox.maxZ ≈ 0.2 + 2.83 = 3.03

cube2.baseZ = cube1.top = 3.03
cube2.top ≈ 3.03 + 2.83 = 5.86
```

**Sin el sistema de bounding box** (antiguo):
```
❌ cube1.top = baseZ + height = 0.2 + 2.0 = 2.2
   cube2.baseZ = 2.2
   ❌ SUPERPOSICIÓN de ~0.83 unidades!
```

**Con el sistema de bounding box** (nuevo):
```
✅ cube1.top = bbox.maxZ = 3.03
   cube2.baseZ = 3.03
   ✅ SIN SUPERPOSICIÓN
```

## 🧪 Verificación

### Checklist Visual

- [ ] **Base plana visible**: Piso de madera 20x20
- [ ] **Dos cubos apilados**: Uno sobre otro sin superposición
- [ ] **Rotación 45°**: Forma de diamante en vista lateral
- [ ] **Bounding boxes blancos**: Wireframe visible alrededor de cada cubo
- [ ] **Cubo de referencia**: Semi-transparente a la derecha
- [ ] **Sombras**: Proyectadas correctamente en el suelo

### Tests Interactivos

1. **Vista en planta (V)**:
   - Los cubos están centrados en (10, 10)
   - Los bounding boxes no se superponen
   - El cubo de referencia está en (14, 10)

2. **Wireframe (F)**:
   - Ver la malla de los cubos rotados
   - Confirmar la rotación 45°

3. **Sin sombras (L)**:
   - Ver mejor los bounding boxes
   - Observar la geometría sin distracciones

## 🎮 Controles

```
Vista:
  V - Toggle vista en planta (útil para verificar posiciones)
  F - Toggle wireframe (ver geometría)
  L - Toggle sombras (simplificar vista)

Navegación:
  WASD - Mover cámara
  Mouse - Mirar alrededor (Alt+Mouse)
  
Otros:
  P - Screenshot
  ESC - Salir
```

## 📊 Comparación: Antes vs Ahora

### Antes (Sin Bounding Box)

```qml
Box {
    id: cube1
    rotX: 45
    height: 2
}
Box {
    baseZ: cube1.top  // Usaba: baseZ + height = incorrecto
}
```

**Resultado**: ❌ Superposición de ~0.83 unidades

### Ahora (Con Bounding Box)

```qml
Box {
    id: cube1
    rotX: 45
    height: 2
}
Box {
    baseZ: cube1.top  // Usa: bbox.maxZ = correcto
}
```

**Resultado**: ✅ Sin superposición, posicionamiento físicamente correcto

## 💡 Aprendizajes Clave

1. **Bindings automáticos**: `cube1.top` automáticamente usa el bounding box
2. **Sin cálculos manuales**: No necesitas calcular manualmente el efecto de rotaciones
3. **Consistencia**: Mismo código funciona con o sin rotación
4. **Visualización**: `showBoundingBox: true` ayuda a debuggear

## 🚀 Ejecución

### Comando Directo

```bash
cd /home/juan/Sync/opengl_maze/build
./opengl_maze ../structure_rotated_cubes_stacked.qml
```

### Script Helper

```bash
cd /home/juan/Sync/opengl_maze
./test_rotated_stacked.sh
```

## 📝 Extensiones Posibles

### Múltiples Cubos
```qml
Box { id: c1; baseZ: base.top; rotX: 45 }
Box { id: c2; baseZ: c1.top; rotX: 45 }
Box { id: c3; baseZ: c2.top; rotX: 45 }
Box { id: c4; baseZ: c3.top; rotX: 45 }
// Torre de cubos rotados sin superposición
```

### Diferentes Rotaciones
```qml
Box { id: c1; rotX: 30 }
Box { id: c2; baseZ: c1.top; rotY: 45 }
Box { id: c3; baseZ: c2.top; rotZ: 60 }
// Cada cubo con rotación diferente
```

### Rotaciones Múltiples
```qml
Box {
    rotX: 30
    rotY: 45
    rotZ: 60  // Rotación en los 3 ejes
    showBoundingBox: true
}
Box {
    baseZ: above.top  // Funciona perfectamente
}
```

## ✅ Resultado

Este ejemplo demuestra de manera clara y simple cómo el sistema de bindings con bounding box permite:

1. ✅ **Apilar objetos rotados** sin cálculos manuales
2. ✅ **Evitar superposiciones** automáticamente
3. ✅ **Visualizar el espacio real** ocupado por objetos rotados
4. ✅ **Simplificar el código QML** usando bindings simples

---

**Archivo**: `structure_rotated_cubes_stacked.qml`  
**Script**: `test_rotated_stacked.sh`  
**Estado**: ✅ Funcionando correctamente
