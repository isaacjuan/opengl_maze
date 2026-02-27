# Sistema de Rotación 3D para Prismas Rectangulares

## Descripción

La clase base de prismas (Mesh) ahora soporta rotación en los tres ejes (X, Y, Z) tomando como centro el centro de gravedad del objeto.

## Propiedades QML para Rotación

Todos los elementos que representan prismas rectangulares (Floor, Column, Beam) ahora soportan las siguientes propiedades de rotación:

- `rotX`: Rotación en grados alrededor del eje X (pitch)
- `rotY`: Rotación en grados alrededor del eje Y (yaw) 
- `rotZ`: Rotación en grados alrededor del eje Z (roll)

## Sistema de Coordenadas

- **X, Y**: Plano horizontal (suelo)
- **Z**: Eje vertical (altura)

## Orden de Rotaciones

Las rotaciones se aplican en el siguiente orden (ángulos de Euler):
1. Rotación en Z (roll)
2. Rotación en Y (yaw)
3. Rotación en X (pitch)

## Ejemplos de Uso

### Columna sin rotación (referencia)
```qml
Column {
    x: 4
    y: 4
    width: 0.4
    depth: 0.4
    height: 3
    baseZ: 0
}
```

### Columna inclinada 15° en eje X
```qml
Column {
    x: 8
    y: 4
    width: 0.4
    depth: 0.4
    height: 3
    baseZ: 0
    rotX: 15  // Inclinación hacia adelante/atrás
}
```

### Columna rotada 30° en eje Y
```qml
Column {
    x: 12
    y: 4
    width: 0.4
    depth: 0.4
    height: 3
    baseZ: 0
    rotY: 30  // Rotación en el plano horizontal
}
```

### Columna rotada 45° en eje Z 
```qml
Column {
    x: 16
    y: 4
    width: 0.4
    depth: 0.4
    height: 3
    baseZ: 0
    rotZ: 45  // Torsión sobre su propio eje
}
```

### Viga rotada 90° para orientación norte-sur
```qml
Beam {
    x: 1.0
    y: 10
    z: 3.12
    width: 18  // Longitud de la viga
    height: 0.25
    depth: 0.15
    rotZ: 90  // Rotar 90° en plano horizontal
}
```

### Viga con rotación combinada (diagonal)
```qml
Beam {
    x: 16
    y: 14
    z: 2
    width: 4
    height: 0.3
    depth: 0.3
    rotX: 30  // Inclinación vertical
    rotY: 20  // Giro horizontal
    rotZ: 10  // Torsión
}
```

## Casos de Uso Comunes

### 1. Vigas en diferentes orientaciones
Antes tenías que ajustar width/depth manualmente. Ahora simplemente rota:

```qml
// Viga horizontal este-oeste (por defecto)
Beam {
    x: 10
    y: 5
    z: 3
    width: 10
    height: 0.3
    depth: 0.2
}

// Viga horizontal norte-sur (rotada 90°)
Beam {
    x: 5
    y: 10
    z: 3
    width: 10  // Misma longitud
    height: 0.3
    depth: 0.2
    rotZ: 90   // Solo agregar rotación
}
```

### 2. Columnas inclinadas
```qml
Column {
    x: 5
    y: 5
    width: 0.3
    depth: 0.3
    height: 3
    baseZ: 0
    rotX: -5  // Ligera inclinación
}
```

### 3. Riostras diagonales
```qml
Beam {
    x: 10
    y: 10
    z: 1.5
    width: 8
    height: 0.2
    depth: 0.2
    rotX: 45   // Diagonal ascendente
    rotZ: 45   // Diagonal en plano horizontal
}
```

### 4. Techo inclinado (vigas)
```qml
Beam {
    x: 10
    y: 5
    z: 3
    width: 10
    height: 0.3
    depth: 0.2
    rotX: 15  // Pendiente del techo
}
```

## Notas Técnicas

- El centro de rotación es el centro geométrico del prisma
- Las rotaciones NO afectan las dimensiones width/height/depth
- Las rotaciones son independientes para cada objeto
- Los valores son en grados (no radianes)
- Se pueden combinar las tres rotaciones

## Implementación

### Estructura Transform3D
```cpp
struct Transform3D {
    glm::vec3 position;          // Posición del centro
    glm::vec3 rotation;          // Rotación en grados (X, Y, Z)
    glm::vec3 scale;             // Escala
    glm::vec3 centerOfGravity;   // Centro de gravedad (offset)
};
```

### Métodos de la clase Mesh
```cpp
void SetRotation(float rotX, float rotY, float rotZ);
void SetPosition(float x, float y, float z);
void SetScale(float sx, float sy, float sz);
glm::mat4 GetModelMatrix() const;
```

## Archivo de Prueba

Ver `structure_rotation_test.qml` para ejemplos completos de todos los tipos de rotación.

## Compatibilidad

- Los archivos QML existentes siguen funcionando sin cambios
- Las propiedades rotX, rotY, rotZ son opcionales (por defecto 0°)
- Si no se especifican rotaciones, el objeto se renderiza normalmente
