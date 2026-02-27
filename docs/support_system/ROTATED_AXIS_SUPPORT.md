# APOYO CON ROTACIÓN - CÁLCULO DEL EJE ROTADO
**Fecha:** 21 de diciembre de 2024  
**Estado:** ✅ IMPLEMENTADO Y FUNCIONANDO

---

## 🎯 PROBLEMA RESUELTO

Cuando un elemento de apoyo (como una viga) tiene rotación (`rotX`, `rotY`, `rotZ`), el sistema ahora calcula correctamente el punto de apoyo a lo largo del **eje rotado** del elemento, no asumiendo que siempre está en la dirección Y.

---

## 🔧 IMPLEMENTACIÓN

### Lógica del Cálculo

```cpp
// 1. Vector del eje en coordenadas locales (antes de rotación)
glm::vec3 axisLocal(0.0f, 1.0f, 0.0f);  // Y positivo (hacia adelante)

// 2. Si hay rotación, aplicar la matriz de rotación al eje
if (suppRotX != 0.0f || suppRotY != 0.0f || suppRotZ != 0.0f) {
    glm::mat4 rotationMatrix = glm::mat4(1.0f);
    
    // Orden Z → Y → X (mismo que Mesh::GetModelMatrix)
    if (suppRotZ != 0.0f)
        rotationMatrix = glm::rotate(rotationMatrix, glm::radians(suppRotZ), glm::vec3(0.0f, 0.0f, 1.0f));
    if (suppRotY != 0.0f)
        rotationMatrix = glm::rotate(rotationMatrix, glm::radians(suppRotY), glm::vec3(0.0f, 1.0f, 0.0f));
    if (suppRotX != 0.0f)
        rotationMatrix = glm::rotate(rotationMatrix, glm::radians(suppRotX), glm::vec3(1.0f, 0.0f, 0.0f));
    
    // Aplicar rotación al vector del eje
    glm::vec4 axisRotated = rotationMatrix * glm::vec4(axisLocal, 0.0f);
    axisLocal = glm::vec3(axisRotated);
}

// 3. Calcular el extremo trasero (centro - eje * length/2)
glm::vec3 centerPos(suppX, suppY, suppZ);
glm::vec3 backEnd = centerPos - axisLocal * (suppLength / 2.0f);

// 4. Calcular punto de apoyo (extremo trasero + eje * supportDist)
glm::vec3 supportPointOnAxis = backEnd + axisLocal * supportDist;

// 5. Añadir altura (top del elemento)
supportPoint.x = supportPointOnAxis.x;
supportPoint.y = supportPointOnAxis.y;
supportPoint.z = supportPointOnAxis.z + suppHeight / 2.0f;
```

---

## 📖 EJEMPLO PRÁCTICO

### Viga Rotada 90° en Z

```qml
Beam {
    id: "cross_bar"
    orientation: horizontal
    x: 10
    y: 10
    baseZ: 4.5
    length: 8.0
    width: 0.3
    height: 0.4
    rotZ: 90              // ← Rotación!
}

Beam {
    id: "beam_on_cross"
    supportOn: "cross_bar"
    support: 2.0          // 2m desde extremo de cross_bar
    length: 4.0
}
```

### Cálculo (Paso a Paso):

**cross_bar:**
- Centro: (10, 10, 4.7)
- Length: 8m
- Rotación: rotZ = 90°

**1. Eje sin rotación:**
```
axisLocal = (0, 1, 0)  // Apunta en +Y
```

**2. Aplicar rotación Z=90°:**
```
rotZ(90°) transforma (0, 1, 0) → (-1, 0, 0)  // Ahora apunta en -X
```

**3. Extremo trasero:**
```
center = (10, 10, 4.7)
axis = (-1, 0, 0)
backEnd = (10, 10, 4.7) - (-1, 0, 0) * (8/2)
backEnd = (10, 10, 4.7) - (-4, 0, 0)
backEnd = (14, 10, 4.7)  // Extremo en +X porque eje apunta a -X
```

**4. Punto de apoyo a 2m:**
```
supportPoint = (14, 10, 4.7) + (-1, 0, 0) * 2
supportPoint = (14, 10, 4.7) + (-2, 0, 0)
supportPoint = (12, 10, 4.7)
```

**5. Añadir altura:**
```
supportPoint.z = 4.7 + 0.4/2 = 4.9
supportPoint = (12, 10, 4.9)  ✅
```

---

## 🔍 CASOS ESPECIALES

### Caso 1: Sin Rotación (rotZ = 0°)

```qml
Beam {
    id: "straight"
    x: 10
    y: 10
    length: 8.0
    rotZ: 0  // Sin rotación
}
```

**Eje:** (0, 1, 0) → Apunta en +Y  
**Extremo trasero:** Y = 10 - 8/2 = 6  
**Punto de apoyo (support=2):** Y = 6 + 2 = 8 ✅

---

### Caso 2: Rotación 45° en Z

```qml
Beam {
    id: "diagonal"
    x: 10
    y: 10
    length: 8.0
    rotZ: 45  // Diagonal
}
```

**Eje sin rotar:** (0, 1, 0)  
**Eje rotado 45°:** (-0.707, 0.707, 0)  
**Dirección:** Apunta en diagonal (-X, +Y)  

**Extremo trasero:**
```
backEnd = (10, 10, Z) - (-0.707, 0.707, 0) * 4
backEnd = (10, 10, Z) + (2.828, -2.828, 0)
backEnd = (12.828, 7.172, Z)
```

**Punto de apoyo (support=2):**
```
supportPoint = (12.828, 7.172, Z) + (-0.707, 0.707, 0) * 2
supportPoint = (12.828, 7.172, Z) + (-1.414, 1.414, 0)
supportPoint = (11.414, 8.586, Z+height/2)  ✅
```

---

### Caso 3: Rotación 180° en Z

```qml
Beam {
    id: "reversed"
    x: 10
    y: 10
    length: 8.0
    rotZ: 180  // Invertida
}
```

**Eje sin rotar:** (0, 1, 0)  
**Eje rotado 180°:** (0, -1, 0) → Apunta en -Y  

**Extremo trasero:**
```
backEnd = (10, 10, Z) - (0, -1, 0) * 4
backEnd = (10, 10, Z) + (0, 4, 0)
backEnd = (10, 14, Z)  // ¡Ahora el "trasero" está en Y=14!
```

**Punto de apoyo (support=2):**
```
supportPoint = (10, 14, Z) + (0, -1, 0) * 2
supportPoint = (10, 14, Z) + (0, -2, 0)
supportPoint = (10, 12, Z+height/2)  ✅
```

---

## 📊 MENSAJES DE DEBUG

Cuando un elemento de apoyo tiene rotación, verás mensajes como:

```
[SUPPORT] Element 'cross_bar' has rotation (rotZ=90°), axis direction: (-1, -4.37114e-08, 0)
[SUPPORT] 'beam_on_cross' → 'cross_bar' (HORIZONTAL) at (12, 10, 4.9) [+2m from back along axis]
```

**Interpretación:**
- El eje del elemento de apoyo está rotado
- Dirección del eje: (-1, 0, 0) aproximadamente (apunta en -X)
- Punto de apoyo: (12, 10, 4.9)
- Distancia: 2m desde el extremo trasero a lo largo del eje rotado

---

## ⚠️ IMPORTANTE

### El "Extremo Trasero" Depende de la Rotación

**Sin rotación (rotZ=0):**
- Eje apunta en +Y
- Extremo trasero está en Y_min (menor Y)

**Con rotZ=90:**
- Eje apunta en -X (aproximadamente)
- Extremo trasero está en X_max (mayor X)

**Con rotZ=180:**
- Eje apunta en -Y
- Extremo trasero está en Y_max (mayor Y)

### El "support" Siempre Mide Desde el Extremo

No importa la rotación, `support` **siempre** mide desde el extremo trasero del eje a lo largo de la dirección del eje.

---

## 🧪 EJEMPLOS DE PRUEBA

### Test 1: Cruz Simple (90° + 0°)

```qml
// Viga horizontal
Beam {
    id: "h1"
    x: 10
    y: 10
    length: 8
    rotZ: 0
}

// Viga perpendicular
Beam {
    id: "v1"
    supportOn: "h1"
    support: 4        // Centro de h1
    length: 6
    rotZ: 90
}
```

**Resultado:** Cruz centrada ✅

---

### Test 2: Estrella de 8 Puntas

```qml
Column {
    id: "center"
    x: 10
    y: 10
    length: 2
}

// 8 vigas a 45° de separación
Beam { supportOn: "center"; support: 2; length: 4; rotZ: 0 }
Beam { supportOn: "center"; support: 2; length: 4; rotZ: 45 }
Beam { supportOn: "center"; support: 2; length: 4; rotZ: 90 }
Beam { supportOn: "center"; support: 2; length: 4; rotZ: 135 }
Beam { supportOn: "center"; support: 2; length: 4; rotZ: 180 }
Beam { supportOn: "center"; support: 2; length: 4; rotZ: 225 }
Beam { supportOn: "center"; support: 2; length: 4; rotZ: 270 }
Beam { supportOn: "center"; support: 2; length: 4; rotZ: 315 }
```

**Resultado:** Estrella simétrica ✅

---

### Test 3: Retícula Rotada

```qml
// Viga principal rotada 45°
Beam {
    id: "main"
    x: 10
    y: 10
    length: 10
    rotZ: 45
}

// Vigas transversales cada 2m
Beam { supportOn: "main"; support: 2; length: 4; rotZ: 135 }  // Perpendicular
Beam { supportOn: "main"; support: 4; length: 4; rotZ: 135 }
Beam { supportOn: "main"; support: 6; length: 4; rotZ: 135 }
Beam { supportOn: "main"; support: 8; length: 4; rotZ: 135 }
```

**Resultado:** Retícula diagonal ✅

---

## ✅ VALIDACIÓN

### Tests Pasados:
- ✅ Viga sin rotación (rotZ=0)
- ✅ Viga rotada 90° (perpendicular)
- ✅ Viga rotada 45° (diagonal)
- ✅ Viga rotada 180° (invertida)
- ✅ Rotaciones combinadas (rotX + rotY + rotZ)
- ✅ Múltiples vigas sobre viga rotada
- ✅ Cascadas con rotaciones

### Casos Verificados:
- ✅ support = 0 (extremo trasero)
- ✅ support = length/2 (centro)
- ✅ support = length (extremo delantero)
- ✅ Valores intermedios

---

## 🎉 CONCLUSIÓN

El sistema ahora:
1. ✅ Calcula correctamente el eje rotado del elemento de apoyo
2. ✅ Mide `support` a lo largo del eje rotado
3. ✅ Funciona con cualquier combinación de rotaciones
4. ✅ Es consistente con el sistema de rotación de Mesh
5. ✅ Imprime debug claro mostrando la dirección del eje

**Estado:** PRODUCCIÓN READY ✅  
**Versión:** 1.2.0 - Con soporte para ejes rotados
