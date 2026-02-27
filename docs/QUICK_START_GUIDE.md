# GUÍA RÁPIDA - SISTEMA DE ESTRUCTURAS CON SUPPORTOFFSET

## 🚀 Inicio Rápido

### Sintaxis Básica

```qml
Structure {
    // Elemento de apoyo
    Column {
        id: columna
        orientation: vertical
        x: 10
        y: 10
        baseZ: 0
        length: 5.0
        width: 0.4
        height: 0.4
    }
    
    // Elemento apoyado
    Beam {
        id: viga
        orientation: horizontal
        supportOn: columna      // Sin comillas!
        support: 3.0            // 3m desde la base
        supportOffset: 2.0      // 2m desde el extremo trasero
        length: 6.0             // Total: 2m atrás, 4m adelante
        width: 0.3
        height: 0.4
    }
}
```

---

## 📐 Propiedades Clave

### `orientation`
Define la orientación del elemento:
- `vertical`: length va en Z (columnas)
- `horizontal`: length va en Y (vigas)

### `supportOn`
ID del elemento sobre el que se apoya (sin comillas).

### `support`
Distancia desde el extremo del elemento de apoyo:
- **Vertical**: mide desde la base hacia arriba (eje Z)
- **Horizontal**: mide desde atrás hacia adelante (eje Y)

### `supportOffset`
Distancia desde el extremo **del propio elemento** hasta el punto de apoyo:
- `0`: apoyo en extremo trasero
- `length/2`: apoyo central (doble voladizo)
- `length`: apoyo en extremo delantero

---

## 🎯 Casos de Uso Comunes

### 1. Viga Centrada
```qml
Beam {
    supportOn: columna
    support: 3.0
    supportOffset: 2.0      // Centro de viga de 4m
    length: 4.0
}
```
**Resultado:** 2m hacia atrás, 2m hacia adelante

### 2. Viga en Voladizo
```qml
Beam {
    supportOn: columna
    support: 3.0
    supportOffset: 1.0      // 1m desde extremo
    length: 4.0
}
```
**Resultado:** 1m hacia atrás, 3m hacia adelante

### 3. Estructura Tipo "T"
```qml
Column {
    id: poste
    length: 5.0
}

Beam {
    supportOn: poste
    support: 5.0            // En el tope
    supportOffset: 4.0      // Centro de viga de 8m
    length: 8.0
    rotX: 20                // Rota sobre el punto de apoyo
}
```

### 4. Vigas Perpendiculares
```qml
Beam {
    id: viga1
    supportOn: columna
    support: 3.0
    length: 6.0
}

Beam {
    id: viga2
    supportOn: viga1        // Apoyo sobre otra viga
    support: 3.0
    supportOffset: 1.5      // Centro
    length: 3.0
    rotZ: 90                // Perpendicular
}
```

---

## 🔄 Rotaciones

### Rotación Simple
```qml
Beam {
    supportOn: columna
    support: 3.0
    supportOffset: 2.0
    length: 4.0
    rotZ: 45                // Rota alrededor del punto de apoyo
}
```

### Rotación Compuesta
```qml
Beam {
    supportOn: columna
    support: 3.0
    supportOffset: 2.0
    length: 4.0
    rotX: 20
    rotY: 10
    rotZ: 45
}
```

**Importante:** La rotación siempre se hace alrededor del **punto de apoyo**, no del centro.

---

## 🐛 Debugging

### Mostrar Eje del Elemento
```qml
Beam {
    showAxis: true          // Línea verde del eje
}
```

### Mostrar Punto de Apoyo
```qml
Beam {
    showSupportPoint: true  // Cruz 3D en el apoyo
}
```

### Ejemplo Completo de Debug
```qml
Beam {
    supportOn: columna
    support: 3.0
    supportOffset: 2.0
    length: 4.0
    showAxis: true
    showSupportPoint: true
}
```

---

## 📏 Fórmulas

### Cálculo del Voladizo Frontal
```
voladizo_frontal = length - supportOffset
```

### Cálculo del Voladizo Trasero
```
voladizo_trasero = supportOffset
```

### Offset para Centrar
```
supportOffset = length / 2
```

### Offset para Proporción 1:2
```
supportOffset = length / 3     // 1m atrás, 2m adelante (si length=3)
```

### Offset para Proporción 2:1
```
supportOffset = 2 * length / 3 // 2m atrás, 1m adelante (si length=3)
```

---

## ⚠️ Errores Comunes

### 1. Usar Comillas en supportOn
❌ **Incorrecto:**
```qml
supportOn: "columna"        // Con comillas
```

✅ **Correcto:**
```qml
supportOn: columna          // Sin comillas (binding)
```

### 2. supportOffset Mayor que length
```qml
Beam {
    length: 4.0
    supportOffset: 5.0      // ⚠️ Se sale del elemento
}
```
**Solución:** Asegurar que `supportOffset <= length`

### 3. Olvidar orientation
```qml
Beam {
    // orientation: horizontal  // ⚠️ Falta
    length: 4.0
}
```
**Solución:** Siempre especificar `orientation`

### 4. support Mayor que length del Apoyo
```qml
Column {
    id: col1
    length: 3.0
}

Beam {
    supportOn: col1
    support: 5.0            // ⚠️ Fuera de la columna
}
```
**Solución:** Asegurar que `support <= length_apoyo`

---

## 📚 Ejemplos para Probar

### Básicos
```bash
./build/opengl_maze structure_simple_support_test.qml
./build/opengl_maze structure_offset_simple_test.qml
```

### Intermedios
```bash
./build/opengl_maze structure_offset_demo_1.qml
./build/opengl_maze structure_offset_demo_3_T_beam.qml
```

### Avanzados
```bash
./build/opengl_maze structure_offset_demo_4_cantilever.qml
./build/opengl_maze structure_offset_demo_5_pergola.qml
./build/opengl_maze structure_offset_demo_6_bridge.qml
```

---

## 🎓 Tips y Trucos

### 1. Empezar Simple
Primero crear sin `supportOffset`, luego agregar:
```qml
// Paso 1: Sin offset
Beam {
    supportOn: columna
    support: 3.0
    length: 4.0
}

// Paso 2: Agregar offset
Beam {
    supportOn: columna
    support: 3.0
    supportOffset: 2.0      // Centrar
    length: 4.0
}
```

### 2. Usar showAxis para Verificar
Siempre activar `showAxis: true` al diseñar:
```qml
Beam {
    showAxis: true
    showSupportPoint: true
    // ... resto de propiedades
}
```

### 3. Calcular Offsets Visualmente
Para una viga de 6m con apoyo a 1/3:
```
supportOffset = 6.0 / 3.0 = 2.0m
Resultado: 2m atrás, 4m adelante
```

### 4. Rotaciones Incrementales
Probar rotaciones de 10° en 10°:
```qml
rotZ: 0   // Sin rotación
rotZ: 10  // Pequeña rotación
rotZ: 45  // Rotación moderada
rotZ: 90  // Perpendicular
```

---

## 🔗 Referencias

- **Documentación completa:** `COMPLETE_SYSTEM_SUMMARY_FINAL.md`
- **Rotación física:** `ROTATION_AROUND_SUPPORT_POINT.md`
- **Sistema de offset:** `SUPPORT_OFFSET_SUCCESS.md`
- **Apoyo relacional:** `SUPPORT_SYSTEM_SUCCESS.md`
- **Refactorización OOP:** `OOP_REFACTOR_SUCCESS.md`

---

## 💡 Plantilla Base

```qml
Structure {
    id: "mi_estructura"
    
    Floor {
        id: "piso"
        x: 10
        y: 10
        baseZ: 0
        width: 20
        length: 20
        thickness: 0.1
    }
    
    Column {
        id: "col1"
        orientation: vertical
        x: 10
        y: 10
        baseZ: 0
        width: 0.4
        height: 0.4
        length: 5.0
        showAxis: true
    }
    
    Beam {
        id: "beam1"
        orientation: horizontal
        supportOn: col1
        support: 3.0
        supportOffset: 2.0
        length: 4.0
        width: 0.3
        height: 0.4
        showAxis: true
        showSupportPoint: true
    }
    
    Sun {
        elevation: 60
        azimuth: 120
    }
    
    Environment {
        ambientBaseStrength: 0.4
        skyLightBase: 0.3
        shadowStrength: 0.6
    }
}
```

---

**¡Listo para crear estructuras complejas!** 🎉
