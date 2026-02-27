# Sistema de Indicadores de Orientación y Ejes

## Descripción General

El sistema de indicadores proporciona dos elementos visuales clave para ayudar a orientarse en el espacio 3D:

1. **Ejes 3D Cartesianos** (en el origen 0,0,0)
2. **Brújula 2D** (esquina inferior izquierda de la pantalla)

## Componentes Implementados

### 1. Archivos Creados

#### `src/AxisIndicator.h` / `src/AxisIndicator.cpp`
Clase principal que gestiona el renderizado de los indicadores.

**Características:**
- Renderiza ejes 3D en el origen del mundo (0,0,0)
- Renderiza brújula 2D en la esquina inferior izquierda
- Se adapta automáticamente al tamaño de ventana
- Los ejes siempre son visibles (sin test de profundidad)

#### `shaders/axis.vert` / `shaders/axis.frag`
Shaders específicos para los ejes 3D que soportan colores de vértice.

#### `shaders/compass.vert` / `shaders/compass.frag`
Shaders para la brújula 3D con soporte de color uniforme.

### 2. Ejes 3D Cartesianos

Los ejes se dibujan en el **origen del mundo (0,0,0)** con los siguientes colores:

| Eje | Color | Dirección | Significado |
|-----|-------|-----------|-------------|
| **X** | 🔴 Rojo | Este (+X) | Horizontal derecha |
| **Y** | 🟢 Verde | Norte (+Y) | Horizontal adelante |
| **Z** | 🔵 Azul | Arriba (+Z) | Vertical ascendente |

#### Sistema de Coordenadas
```
       Z (Azul - Arriba)
       ↑
       |
       |
       +----→ Y (Verde - Norte)
      /
     /
    ↓
   X (Rojo - Este)
```

**Propiedades:**
- Longitud: 1.0 unidad
- Grosor de línea: 4px
- Siempre visibles (sin oclusión)
- Rotan con la cámara para mostrar perspectiva 3D

### 3. Brújula 3D en el Suelo

Ubicada en el **origen del mundo (0,0,0)**, dibujada en el plano horizontal (XY) a Z=0.01 (ligeramente sobre el suelo para evitar z-fighting).

#### Componentes Visuales

1. **Círculo exterior** (blanco, semi-transparente)
   - Radio: 0.5 metros
   - Indica el perímetro de la brújula

2. **Flecha Norte** (rojo brillante)
   - Apunta hacia el eje Y+ (Norte)
   - Incluye punta triangular
   - Color: RGB(255, 51, 51) - rojo intenso
   - Longitud: 0.4 metros

3. **Cruz cardinal** (gris claro)
   - Marca Este-Oeste (horizontal, eje X)
   - Marca Sur (vertical, eje -Y)
   - Color: RGB(179, 179, 179) - gris semi-transparente
   - Longitud: 0.3 metros cada brazo

#### Orientación
La brújula se dibuja en 3D en el suelo y muestra:
- **Norte (N)**: Eje Y+ (flecha roja)
- **Sur (S)**: Eje Y- (línea gris)
- **Este (E)**: Eje X+ (línea gris horizontal)
- **Oeste (W)**: Eje X- (línea gris horizontal)

## Integración en el Sistema

### Cambios en `main.cpp`

1. **Include del header:**
   ```cpp
   #include "AxisIndicator.h"
   ```

2. **Creación del indicador:**
   ```cpp
   AxisIndicator axisIndicator(SCR_WIDTH, SCR_HEIGHT);
   g_axisIndicator = &axisIndicator;
   ```

3. **Renderizado en el loop principal:**
   ```cpp
   // Después de dibujar la estructura 3D
   axisIndicator.Draw(camera);
   
   // Antes del menú UI (para que el menú esté encima)
   uiMenu.Draw();
   ```

4. **Actualización en cambio de tamaño:**
   ```cpp
   void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
       // ...
       if (g_axisIndicator) {
           g_axisIndicator->UpdateScreenSize(width, height);
       }
   }
   ```

### Cambios en `Camera.h` / `Camera.cpp`

Se modificó `GetViewMatrix()` para ser `const`:
```cpp
glm::mat4 GetViewMatrix() const;
```

Esto permite pasar la cámara como referencia constante al indicador.

### Actualización de `CMakeLists.txt`

Agregados a las listas de compilación:
```cmake
SOURCES:
    src/AxisIndicator.cpp

HEADERS:
    src/AxisIndicator.h
```

## Uso

Los indicadores se muestran automáticamente al ejecutar el programa:

1. **Ejes 3D**: Visibles en el origen (0,0,0)
   - Se ven desde cualquier ángulo
   - Rotan con la cámara
   - Útiles para entender la orientación 3D actual

2. **Brújula 3D**: Dibujada en el suelo en el origen (0,0,0)
   - Visible desde cualquier ángulo (rota con la cámara)
   - Indica direcciones cardinales en el plano horizontal
   - La flecha roja siempre apunta al Norte (Y+)
   - Útil para navegación horizontal y orientación en el espacio 3D

## Prueba

Se creó `structure_axis_test.qml` con:
- Un piso grande en el origen (20x20 unidades)
- Un cubo de referencia en (5, 5, 0)
- Configuración de Sol para iluminación realista

### Ejecutar prueba:
```bash
cd build
./opengl_maze ../structure_axis_test.qml
```

## Beneficios

1. **Orientación Espacial**: Los ejes al estilo AutoCAD permiten identificar rápidamente la orientación 3D
2. **Navegación**: La brújula facilita la navegación horizontal en escenas grandes
3. **Consistencia**: Colores estándar (R-G-B para X-Y-Z) reconocibles universalmente
4. **Referencia Visual**: El origen (0,0,0) ahora tiene una referencia visual clara
5. **Debugging**: Facilita la identificación de problemas de transformación y coordenadas

## Futuras Mejoras Posibles

1. Agregar letras "N", "S", "E", "W" a la brújula (requiere renderizado de texto)
2. Agregar letras "X", "Y", "Z" en las puntas de los ejes
3. Hacer la brújula rotable según la orientación de la cámara
4. Agregar opción para ocultar/mostrar indicadores con tecla
5. Permitir configurar tamaño y posición de la brújula
6. Agregar indicador de elevación/altura actual de la cámara

## Notas Técnicas

- Los ejes usan shaders dedicados (`axis.vert`/`axis.frag`) con colores de vértice
- La brújula usa shaders 3D (`compass.vert`/`compass.frag`) con color uniforme
- Los ejes desactivan el depth test para estar siempre visibles
- La brújula se dibuja en el suelo (Z=0.01) en el espacio 3D
- Ambos (ejes y brújula) se dibujan en espacio 3D con la matriz view/projection de la cámara
