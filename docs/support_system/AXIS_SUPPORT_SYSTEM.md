# Sistema de Eje y Apoyo para Estructuras de Madera

## Fecha
2024-12-21

## Concepto Fundamental

Cada `Box` tiene un **EJE** que pasa por el centro de su perfil a lo largo de su longitud (`length`). Los elementos se posicionan mediante **relaciones de apoyo** entre sus ejes, no mediante coordenadas absolutas.

---

## Propiedades del Sistema

### **Geometría (independiente de orientación)**

```qml
Box {
    width: 0.2      // Ancho del perfil (siempre en X)
    height: 0.2     // Alto del perfil
    length: 3.0     // Longitud del elemento (eje principal)
}
```

### **Orientación**

```qml
Box {
    orientation: "horizontal"  // Default: length va en Y
    // o
    orientation: "vertical"    // length va en Z (columnas)
}
```

**Mapeo de Dimensiones:**

| Orientación | X | Y | Z |
|-------------|---|---|---|
| `horizontal` | width | **length** | height |
| `vertical` | width | height | **length** |

### **Sistema de Apoyo**

```qml
Box {
    supportOn: otroBox  // ID del elemento sobre el que apoya
    support: 1.5        // Distancia desde el extremo del eje (metros)
                        // 0.0 = extremo trasero/inferior
                        // length = extremo frontal/superior
}
```

---

## Comportamiento

### **Rotación sobre Punto de Apoyo**

```qml
Box {
    supportOn: columna
    support: 0.0     // Extremo apoya en columna
    rotX: 30         // Rota sobre el punto de apoyo
                     // El punto de apoyo NO se mueve
}
```

### **Primer Elemento (sin supportOn)**

```qml
Box {
    id: suelo
    // NO especifica supportOn
    // → Se coloca en el origen (0, 0, 0)
}
```

---

## Ejemplos

### **Columna Vertical**

```qml
Box {
    id: col1
    width: 0.3
    height: 0.3
    length: 3.0
    
    orientation: "vertical"  // length va en Z (altura)
    
    supportOn: suelo
    support: 0.15   // Centro del perfil (30×30cm)
}
```

### **Viga Horizontal**

```qml
Box {
    id: viga1
    width: 0.2
    height: 0.3
    length: 4.0
    
    orientation: "horizontal"  // length va en Y (default)
    
    supportOn: col1
    support: 0.5   // Apoyo a 50cm del extremo
}
```

### **Cercha Inclinada**

```qml
Box {
    id: cercha
    width: 0.2
    height: 0.2
    length: 5.0
    
    orientation: "horizontal"
    rotX: 30        // Inclinación sobre el apoyo
    
    supportOn: col1
    support: 0.0    // Extremo apoya
    
    showAxis: true
    showSupportPoint: true
}
```

---

## Visualización

```qml
Box {
    showAxis: true                    // Línea verde del eje
    showSupportPoint: true            // Esfera roja en punto de apoyo
    axisColor: "#00FF00"              // Verde
    supportPointColor: "#FF0000"      // Rojo
    supportPointSize: 0.08            // Radio de la esfera
}
```

---

## Compatibilidad

- ✅ `depth` se mantiene como alias de `length` (legacy)
- ✅ Si no se especifica `supportOn`, se usa sistema actual (x, y, baseZ)
- ✅ `orientation` default = `"horizontal"` (comportamiento actual)

---

## Estado

✅ Diseño completado  
🔄 Implementación en progreso  
⏭️ Testing pendiente  
