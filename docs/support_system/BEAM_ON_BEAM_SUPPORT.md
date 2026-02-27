# APOYO DE VIGAS SOBRE VIGAS - DOCUMENTACIÓN
**Fecha:** 21 de diciembre de 2024  
**Estado:** ✅ FUNCIONANDO

---

## 🎯 FUNCIONALIDAD

El sistema permite apoyar **vigas sobre otras vigas** (beam-on-beam support), lo que es esencial para estructuras complejas como:
- Pérgolas con vigas cruzadas
- Entramados de techo
- Puentes con travesaños
- Estructuras espaciales

---

## 🔧 IMPLEMENTACIÓN

### Problema Resuelto

**Antes:** El sistema solo podía calcular correctamente el punto de apoyo cuando el elemento de apoyo estaba definido con coordenadas absolutas (`x`, `y`, `baseZ`).

**Ahora:** El sistema usa la **posición mundial** (`worldPosition`) del elemento de apoyo si ya fue construido, lo que permite apoyos en cascada (A → B → C).

### Código Clave

```cpp
// En calculateSupportPoint()

if (supportElement->hasWorldPosition) {
    // El elemento de apoyo ya fue construido, usar su posición mundial
    suppX = supportElement->worldPosition.x;
    suppY = supportElement->worldPosition.y;
    suppZ = supportElement->worldPosition.z;
    
    std::cout << "  [SUPPORT] Using world position of '" << supportOnStr 
              << "': (" << suppX << ", " << suppY << ", " << suppZ << ")" << std::endl;
} else {
    // Fallback: usar coordenadas legacy
    suppX = supportElement->getFloatResolved("x", 0.0f, root);
    suppY = supportElement->getFloatResolved("y", 0.0f, root);
    // ... calcular suppZ
}

// Para viga horizontal de apoyo:
// El punto de apoyo está en el TOP de la viga
supportPoint.z = suppZ + suppHeight / 2.0f;
```

---

## 📖 SINTAXIS QML

### Ejemplo Básico: Viga sobre Viga

```qml
Structure {
    // Columna base
    Column {
        id: columna
        orientation: vertical
        x: 10
        y: 10
        baseZ: 0
        length: 5.0
    }
    
    // Viga principal (horizontal)
    Beam {
        id: viga_principal
        orientation: horizontal
        supportOn: columna
        support: 5.0
        length: 8.0
    }
    
    // Viga secundaria (apoyada sobre viga_principal)
    Beam {
        id: viga_secundaria
        orientation: horizontal
        supportOn: viga_principal    // ✅ Viga sobre viga
        support: 4.0                 // 4m desde extremo de viga_principal
        supportOffset: 1.5           // Centro de viga_secundaria
        length: 3.0
        rotZ: 90                     // Perpendicular
    }
}
```

---

## 🏗️ CASOS DE USO

### 1. Pérgola con Vigas Cruzadas

```qml
// Columnas en las esquinas
Column { id: col1; x: 5; y: 5 }
Column { id: col2; x: 15; y: 5 }

// Vigas principales (entre columnas)
Beam {
    id: main1
    supportOn: col1
    support: 3.0
    length: 10.0        // De col1 a col2
}

// Vigas transversales (perpendiculares)
Beam {
    id: cross1
    supportOn: main1    // ✅ Sobre viga principal
    support: 2.0
    supportOffset: 1.5
    length: 3.0
    rotZ: 90
}

Beam {
    id: cross2
    supportOn: main1    // ✅ Sobre la misma viga principal
    support: 5.0
    supportOffset: 1.5
    length: 3.0
    rotZ: 90
}
```

### 2. Estructura en Cascada (3 Niveles)

```qml
// Nivel 1: Columna
Column {
    id: base
    length: 5.0
}

// Nivel 2: Viga sobre columna
Beam {
    id: nivel2
    supportOn: base
    support: 5.0
    length: 6.0
}

// Nivel 3: Viga sobre viga
Beam {
    id: nivel3
    supportOn: nivel2    // ✅ Segundo nivel
    support: 3.0
    supportOffset: 1.5
    length: 3.0
    rotZ: 90
}

// Nivel 4: Viga sobre viga de nivel 3
Beam {
    id: nivel4
    supportOn: nivel3    // ✅ Tercer nivel
    support: 1.5
    length: 2.0
}
```

### 3. Retícula (Grid)

```qml
// Vigas principales en dirección Y
Beam { id: main1; x: 5; y: 10; length: 10 }
Beam { id: main2; x: 10; y: 10; length: 10 }
Beam { id: main3; x: 15; y: 10; length: 10 }

// Vigas secundarias en dirección X (sobre las principales)
Beam {
    id: cross1
    supportOn: main1
    support: 2.0
    length: 10.0        // Atraviesa main1, main2, main3
    rotZ: 90
}

Beam {
    id: cross2
    supportOn: main1
    support: 5.0
    length: 10.0
    rotZ: 90
}

Beam {
    id: cross3
    supportOn: main1
    support: 8.0
    length: 10.0
    rotZ: 90
}
```

---

## 🔍 CÓMO FUNCIONA

### Orden de Construcción

El sistema construye elementos en el orden en que aparecen en el archivo QML:

1. **Floor** → construido primero
2. **Column (col1)** → construido, guarda `worldPosition`
3. **Beam (viga1)** → se apoya en col1, calcula su `worldPosition`
4. **Beam (viga2)** → se apoya en viga1, usa el `worldPosition` de viga1 ✅

### Cálculo del Punto de Apoyo

Para una viga horizontal de apoyo:

```
Punto de apoyo:
  X = centro_X de viga de apoyo
  Y = extremo_trasero_Y + distancia_support
  Z = centro_Z + altura/2  (top de la viga)
```

**Ejemplo numérico:**

```qml
Beam {
    id: viga1
    x: 10
    y: 10
    baseZ: 3.0
    length: 8.0
    height: 0.4
    // Centro calculado: (10, 10, 3.2)
}

Beam {
    id: viga2
    supportOn: viga1
    support: 4.0        // 4m desde extremo trasero
}
```

**Cálculo:**
- Centro de viga1: (10, 10, 3.2)
- Extremo trasero Y: 10 - 8/2 = 6
- Punto de apoyo Y: 6 + 4 = 10
- Punto de apoyo Z: 3.2 + 0.4/2 = 3.4 (top)
- **Resultado:** Apoyo en (10, 10, 3.4)

---

## 📊 MENSAJES DE DEBUG

Al ejecutar, verás mensajes como:

```
[HORIZONTAL] Beam (id: viga_principal) - Profile: 0.3×0.4, Length: 8m
[SUPPORT] Using world position of 'columna': (10, 10, 2.5)
[SUPPORT] 'viga_principal' → 'columna' (VERTICAL) at Z=5

[HORIZONTAL] Beam (id: viga_secundaria) - Profile: 0.3×0.4, Length: 3m
[SUPPORT] Using world position of 'viga_principal': (10, 10, 5.2)
[SUPPORT] 'viga_secundaria' → 'viga_principal' (HORIZONTAL) at Y=10 (+4m from back), Z=5.4
```

**Interpretación:**
- `viga_secundaria` usa la posición mundial de `viga_principal`
- Se apoya en Z=5.4 (top de viga_principal)
- En Y=10 (4m desde extremo trasero de viga_principal)

---

## ⚠️ CONSIDERACIONES

### 1. Orden de Definición

⚠️ **El elemento de apoyo debe definirse ANTES** del elemento que se apoya:

```qml
// ✅ CORRECTO
Beam { id: viga1 }
Beam { supportOn: viga1 }  // viga1 ya está definida

// ❌ INCORRECTO
Beam { supportOn: viga2 }  // viga2 aún no existe
Beam { id: viga2 }
```

### 2. Posición Mundial

El sistema guarda `worldPosition` después de construir cada elemento:

```cpp
worldPosition = position;
hasWorldPosition = true;
```

Esto permite que elementos posteriores usen esa posición.

### 3. Apoyo en el Top

Para vigas horizontales, el apoyo siempre está en el **top** (superficie superior):

```
apoyo_Z = centro_Z + altura/2
```

Esto es correcto para la mayoría de casos estructurales.

---

## 🧪 ARCHIVO DE PRUEBA

### `structure_beam_on_beam_test.qml`

```qml
Structure {
    id: "beam_on_beam_test"
    
    Floor {
        id: "floor"
        x: 10
        y: 10
        baseZ: 0
        width: 20
        length: 20
        thickness: 0.1
    }
    
    // Columna base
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
    
    // Viga principal (nivel 1)
    Beam {
        id: "beam_level1"
        orientation: horizontal
        supportOn: col1
        support: 5.0
        supportOffset: 4.0
        length: 8.0
        width: 0.3
        height: 0.4
        showAxis: true
        showSupportPoint: true
    }
    
    // Viga secundaria (nivel 2 - sobre beam_level1)
    Beam {
        id: "beam_level2"
        orientation: horizontal
        supportOn: beam_level1    // ✅ Viga sobre viga
        support: 4.0
        supportOffset: 1.5
        length: 3.0
        width: 0.25
        height: 0.35
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    // Viga terciaria (nivel 3 - sobre beam_level2)
    Beam {
        id: "beam_level3"
        orientation: horizontal
        supportOn: beam_level2    // ✅ Tercer nivel
        support: 1.5
        supportOffset: 1.0
        length: 2.0
        width: 0.2
        height: 0.3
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

**Para probar:**
```bash
./build/opengl_maze structure_beam_on_beam_test.qml
```

---

## ✅ VALIDACIÓN

### Tests Pasados:
- ✅ Viga sobre columna (vertical → horizontal)
- ✅ Viga sobre viga (horizontal → horizontal)
- ✅ Cascada de 3 niveles (col → beam1 → beam2 → beam3)
- ✅ Vigas perpendiculares (rotZ: 90)
- ✅ Con supportOffset y rotaciones
- ✅ Visualización de ejes y puntos de apoyo

### Logs Verificados:
```
[SUPPORT] Using world position of 'cross_bar': (10, 10, 4.7)
[SUPPORT] 'horizontal_bar2' → 'cross_bar' (HORIZONTAL) at Y=11 (+5m from back), Z=4.9
```

---

## 🎉 CONCLUSIÓN

**✅ SISTEMA COMPLETO Y FUNCIONAL**

El sistema ahora soporta completamente:
1. ✅ Apoyo de viga sobre columna
2. ✅ Apoyo de viga sobre viga ⭐ **NUEVO**
3. ✅ Cascadas de múltiples niveles
4. ✅ Con supportOffset asimétrico
5. ✅ Con rotaciones físicamente correctas
6. ✅ Visualización de ejes y puntos de apoyo

**Casos de uso reales:**
- Pérgolas con vigas cruzadas
- Retículas espaciales
- Puentes con travesaños
- Entramados de techo
- Estructuras complejas multicapa

---

**Estado:** PRODUCCIÓN READY ✅  
**Versión:** 1.1.0 - STABLE
