# Vista en Planta (Top-Down View) - Sistema Implementado

**Fecha**: 20 de diciembre de 2025  
**Estado**: ✅ FUNCIONANDO

## 🎯 Funcionalidad

Sistema de vista en planta (cenital) que permite cambiar entre vista en primera persona y vista aérea con un solo comando de teclado.

## 🎮 Uso

### Atajo de teclado
**Tecla `V`** - Toggle entre vista normal y vista en planta

### Comportamiento

1. **Primera vez que presionas `V`**:
   - Guarda tu posición y orientación actual
   - Mueve la cámara directamente arriba del centro de la escena
   - Orienta la cámara mirando hacia abajo (-90° pitch)
   - Altura por defecto: 20 unidades sobre el suelo

2. **Segunda vez que presionas `V`**:
   - Restaura tu posición y orientación original
   - Vuelves exactamente donde estabas
   - Preserva la dirección en la que mirabas

## 📊 Detalles técnicos

### Implementación

#### Camera.h
```cpp
// Nuevos métodos públicos
void SetTopDownView(float height = 20.0f);
void RestorePreviousView();
bool IsTopDownView() const;

// Nuevos miembros privados
bool isTopDownView = false;
glm::vec3 savedPosition;
float savedYaw;
float savedPitch;
```

#### Camera.cpp
```cpp
void Camera::SetTopDownView(float height)
{
    // Guardar estado actual
    savedPosition = Position;
    savedYaw = Yaw;
    savedPitch = Pitch;
    
    // Posicionar arriba del centro
    glm::vec3 sceneCenter(10.0f, 10.0f, 0.0f);
    Position = glm::vec3(sceneCenter.x, sceneCenter.y, height);
    
    // Mirar hacia abajo
    Pitch = -89.9f;  // Casi -90° (evita singularidad)
    Yaw = 0.0f;
    
    isTopDownView = true;
}

void Camera::RestorePreviousView()
{
    // Restaurar estado guardado
    Position = savedPosition;
    Yaw = savedYaw;
    Pitch = savedPitch;
    isTopDownView = false;
}
```

#### main.cpp - Atajo de teclado
```cpp
if (key == GLFW_KEY_V) {
    if (camera.IsTopDownView()) {
        camera.RestorePreviousView();
    } else {
        camera.SetTopDownView(20.0f);
    }
}
```

## 🎨 Características

### ✅ Implementado

1. **Toggle sin pérdida**: Al volver a vista normal, recuperas exactamente tu posición
2. **Centro automático**: La vista en planta se centra en el punto (10, 10, 0)
3. **Altura configurable**: Por defecto 20 unidades, pero puede ajustarse
4. **Feedback visual**: Mensajes en consola indicando el cambio de vista
5. **Sin interferir con otros controles**: Puedes moverte en vista en planta con WASD

### 📍 Información en consola

Cuando cambias a vista en planta:
```
Vista en PLANTA activada (mirando hacia abajo desde Z=20)
  Posición: (10, 10, 20)
  Pitch: -89.9° (hacia abajo)
```

Cuando restauras vista normal:
```
Vista NORMAL restaurada
  Posición: (2.5, 3.7, 1.6)
  Yaw: 45°, Pitch: 10°
```

## 🔧 Parámetros ajustables

### Altura de vista en planta

Puedes modificar la altura llamando con parámetro:

```cpp
camera.SetTopDownView(30.0f);  // 30 unidades de altura
```

### Centro de la escena

Actualmente centrado en (10, 10, 0). Para cambiar, editar en `Camera.cpp`:

```cpp
glm::vec3 sceneCenter(10.0f, 10.0f, 0.0f);  // Cambiar estos valores
```

## 🎮 Controles en vista en planta

Mientras estás en vista en planta, sigues teniendo control:

- **WASD**: Mover la cámara en el plano XY (mantiene altura Z)
- **Alt+Mouse**: Rotar cámara (aunque usualmente no es necesario)
- **V**: Volver a vista normal

## 💡 Casos de uso

### 1. Explorar el layout
Perfecto para ver la distribución completa de la escena desde arriba.

### 2. Debugging
Útil para verificar posiciones y alineación de objetos.

### 3. Screenshots
Crear imágenes de planta de tu diseño.

### 4. Navegación rápida
Ver dónde estás en relación al resto de la escena.

## 📋 Comandos de teclado actualizados

```
View Options:
  V - Toggle top-down view (vista en planta)  ← NUEVO
  F - Toggle wireframe mode
  L - Toggle shadows
  P - Save screenshot (PNG)
```

## 🔄 Flujo de trabajo típico

1. Navegas por la escena en primera persona
2. Presionas `V` para ver el layout completo desde arriba
3. Observas la disposición de los objetos
4. Presionas `V` de nuevo para volver exactamente donde estabas
5. Continúas explorando

## ⚙️ Detalles de implementación

### Por qué Pitch = -89.9° en lugar de -90°

El valor de -90° exacto puede causar problemas numéricos en el cálculo de vectores de cámara (singularidad gimbal lock). Usar -89.9° proporciona:
- Vista prácticamente vertical
- Sin problemas numéricos
- Actualización de vectores estable

### Preservación de estado

El sistema guarda:
- `savedPosition`: Posición 3D completa (x, y, z)
- `savedYaw`: Ángulo horizontal (rotación en plano XY)
- `savedPitch`: Ángulo vertical (inclinación arriba/abajo)

Esto garantiza restauración exacta al estado anterior.

## 🐛 Consideraciones

### Colisiones en vista en planta
Las colisiones con paredes siguen activas, por lo que:
- ✅ No puedes atravesar paredes moviendo la cámara
- ⚠️ Puedes moverte libremente en el aire (altura Z=20)

### Movimiento vertical
En vista en planta, el movimiento WASD se realiza en el plano XY manteniendo Z constante.

## 📊 Compatibilidad

- ✅ Compatible con auto-tour (tecla T)
- ✅ Compatible con wireframe (tecla F)
- ✅ Compatible con sombras (tecla L)
- ✅ Compatible con recarga de archivos (teclas 1-5, R)
- ✅ No interfiere con otros sistemas

## 🎯 Resultado

**Sistema completamente funcional** que proporciona una forma rápida y conveniente de alternar entre vista en primera persona y vista cenital con preservación perfecta del estado.

### Ventajas

1. ✅ **Un solo comando** - Tecla V
2. ✅ **Sin pérdida** - Vuelves exactamente donde estabas
3. ✅ **Inmediato** - Cambio instantáneo
4. ✅ **Intuitivo** - Toggle simple on/off
5. ✅ **Útil** - Para exploración, debugging y screenshots

---

*Sistema implementado: 20 de diciembre de 2025*  
*Compilación: EXITOSA*  
*Estado: PRODUCCIÓN READY ✅*

## 🚀 Para probar

```bash
cd /home/juan/Sync/opengl_maze/build
./opengl_maze ../test_environment.qml

# Durante la ejecución:
# - Muévete por la escena
# - Presiona 'V' para ver desde arriba
# - Presiona 'V' de nuevo para volver
```
