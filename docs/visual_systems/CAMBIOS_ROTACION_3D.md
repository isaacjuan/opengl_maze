# Resumen de Cambios: Sistema de Rotación 3D

## Fecha: 14 de diciembre de 2025

## Objetivo
Agregar capacidad de rotación en los tres ejes (X, Y, Z) a la clase base de prismas rectangulares, tomando como centro el centro de gravedad del prisma.

## Archivos Modificados

### 1. src/Mesh.h
**Cambios:**
- Agregada estructura `Transform3D` con propiedades position, rotation, scale y centerOfGravity
- Agregado miembro `Transform3D transform` a la clase Mesh
- Agregados métodos:
  - `SetRotation(float rotX, float rotY, float rotZ)`
  - `SetPosition(float x, float y, float z)`
  - `SetScale(float sx, float sy, float sz)`
  - `GetModelMatrix() const`

### 2. src/Mesh.cpp
**Cambios:**
- Agregado include `<glm/gtc/matrix_transform.hpp>`
- Implementados 4 nuevos métodos:
  - `SetRotation()` - Establece ángulos de rotación en grados
  - `SetPosition()` - Establece posición del objeto
  - `SetScale()` - Establece escala del objeto
  - `GetModelMatrix()` - Calcula y retorna la matriz de transformación completa

### 3. src/StructureBuilder.cpp
**Cambios en `processRectangularPrism()`:**
- Llama a `mesh->SetPosition(x, y, z)` para cada objeto creado
- Establece el centro de gravedad en (0, 0, 0)
- Lee propiedades `rotX`, `rotY`, `rotZ` desde el elemento QML
- Llama a `mesh->SetRotation(rotX, rotY, rotZ)`
- Mensaje de log muestra rotaciones cuando son != 0

### 4. src/Maze.cpp
**Cambios:**
- Agregado include `"Shader.h"`
- Modificado `Draw()` para aplicar matriz de modelo individual a cada mesh:
  - Obtiene matriz con `wall->GetModelMatrix()`
  - Establece uniform "model" antes de dibujar cada mesh

### 5. src/main.cpp
**Cambios:**
- Modificada creación inicial de maze para usar archivo QML desde línea de comandos:
  - Cambio: `auto maze = std::make_unique<Maze>()` 
  - Por: `auto maze = std::make_unique<Maze>(g_currentQMLFile)`

## Archivos Nuevos

### 1. structure_rotation_test.qml
**Propósito:** Archivo de prueba con ejemplos de todas las combinaciones de rotación
**Contenido:**
- Columnas sin rotación (referencia)
- Columnas rotadas en cada eje individualmente (15°, 30°, 45°)
- Vigas sin rotación
- Vigas rotadas en diferentes ejes
- Viga con rotación combinada (3 ejes simultáneos)

### 2. ROTATION_SYSTEM.md
**Propósito:** Documentación completa del sistema de rotación
**Contenido:**
- Descripción del sistema
- Propiedades QML disponibles
- Sistema de coordenadas
- Orden de aplicación de rotaciones
- Ejemplos de uso
- Casos de uso comunes
- Notas técnicas
- Detalles de implementación

## Archivos Actualizados

### structure_advanced.qml
**Cambios:**
- Vigas laterales (oeste y este) ahora usan `rotZ: 90` en lugar de dimensiones invertidas
- Código más limpio y semántico
- Backup guardado como structure_advanced.qml.bak

## Funcionalidad Implementada

### Matriz de Transformación
La matriz de modelo se calcula en el siguiente orden:
1. Traslación al centro (position + centerOfGravity)
2. Rotación Z (roll)
3. Rotación Y (yaw)
4. Rotación X (pitch)
5. Escala
6. Traslación inversa por centerOfGravity

### Propiedades QML
Todos los prismas rectangulares ahora soportan:
- `rotX`: Rotación en eje X (grados)
- `rotY`: Rotación en eje Y (grados)
- `rotZ`: Rotación en eje Z (grados)

Valores por defecto: 0.0° (sin rotación)

## Compatibilidad
✅ Archivos QML existentes siguen funcionando sin cambios
✅ Propiedades de rotación son opcionales
✅ Sin rotación especificada = comportamiento anterior

## Pruebas Realizadas
✅ Compilación exitosa
✅ Carga de archivo structure_rotation_test.qml
✅ Rotaciones individuales en cada eje
✅ Rotaciones combinadas
✅ Vigas rotadas 90° en structure_advanced.qml
✅ Compatibilidad con archivos existentes

## Uso

### Desde línea de comandos:
```bash
./opengl_maze structure_rotation_test.qml
```

### Ejemplo QML:
```qml
Beam {
    x: 10
    y: 10
    z: 3
    width: 8
    height: 0.3
    depth: 0.3
    rotX: 30  // Inclinación
    rotY: 20  // Giro
    rotZ: 10  // Torsión
}
```

## Beneficios
1. **Semántica clara**: rotZ: 90 es más claro que invertir width/depth
2. **Flexibilidad**: Permite cualquier ángulo, no solo 90°
3. **Rotaciones complejas**: Combinación de múltiples ejes
4. **Estructuras realistas**: Columnas inclinadas, vigas diagonales
5. **Código limpio**: Menos hacks con dimensiones

## Próximas Mejoras Posibles
- [ ] Rotación desde el UI en tiempo real
- [ ] Animaciones de rotación
- [ ] Puntos de anclaje personalizados
- [ ] Quaternions para evitar gimbal lock
- [ ] Editor visual de rotaciones
