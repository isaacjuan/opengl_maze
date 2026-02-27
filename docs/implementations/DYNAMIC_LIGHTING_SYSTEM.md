# Sistema de Iluminación Ambiental Dinámica

## 🌅 Características Implementadas

### Color de Luz Ambiental Según Hora del Día

El sistema ahora ajusta automáticamente los colores de la iluminación ambiental basándose en la **elevación del sol**:

#### 🌄 Amanecer/Atardecer (Sol bajo: 0° - 27°)
- **Tonos cálidos**: Naranjas, dorados, rojizos
- **Luz ambiental**: `vec3(1.0, 0.6, 0.4)` - Naranja/dorado
- **Luz del cielo**: Cálida con tintes anaranjados
- **Sombras**: Tintes cálidos naranjas

#### 🌞 Mediodía (Sol alto: 45° - 90°)
- **Tonos neutros**: Grises, blancos suaves
- **Luz ambiental**: `vec3(0.8, 0.8, 0.85)` - Gris neutro
- **Luz del cielo**: Azul cielo `vec3(0.53, 0.81, 0.92)`
- **Sombras**: Grises fríos sutiles

#### 🌤️ Transición (Sol medio: 27° - 45°)
- **Interpolación suave** entre tonos cálidos y neutros
- Usa `smoothstep` para transiciones naturales

## 🎨 Variables Clave en el Shader

### Nuevas Uniforms
```glsl
uniform float sunElevation;  // Elevación del sol en grados (0-90)
```

### Factores Calculados
```glsl
float elevFactor = clamp(sunElevation / 90.0, 0.0, 1.0);
float goldenHour = smoothstep(0.3, 0.0, elevFactor);  // Máximo con sol bajo
float midday = smoothstep(0.0, 0.5, elevFactor);      // Máximo al mediodía
```

### Colores Dinámicos
```glsl
vec3 sunriseColor = vec3(1.0, 0.6, 0.4);   // Naranja amanecer
vec3 middayColor = vec3(0.8, 0.8, 0.85);   // Gris neutro mediodía
vec3 skyBlue = vec3(0.53, 0.81, 0.92);     // Azul cielo
```

## 📊 Componentes de Iluminación

### 1. Luz Ambiental Base
- Intensidad variable: más fuerte al mediodía
- Color interpolado entre cálido (amanecer) y neutro (mediodía)

### 2. Luz del Cielo (Hemisférica)
- Más intensa desde arriba
- Color del cielo varía: cálido → azul
- Intensidad proporcional a elevación solar

### 3. Luz Indirecta (Rebote del Suelo)
- Simula luz reflejada desde superficies horizontales
- Más cálida durante golden hour
- Afecta especialmente caras mirando hacia abajo

### 4. Tinte de Sombras
- Las sombras ya NO son azul celeste irrealista
- Ahora: tonos cálidos al amanecer/atardecer
- Grises fríos sutiles al mediodía

## 🔧 Cómo Usar

### En tu archivo QML:
```qml
Sun {
    year: 2025
    month: 6
    day: 21
    hour: 7.0       // <-- Cambia este valor
    latitude: 40.4
    longitude: -3.7
}
```

### Valores de hora recomendados:
| Hora | Elevación aprox. | Efecto Visual |
|------|-----------------|---------------|
| 6:00 | ~5° | Amanecer - Muy cálido, naranja intenso |
| 7:00 | ~15° | Mañana temprana - Dorado suave |
| 9:00 | ~35° | Mañana - Transición cálido→neutro |
| 12:00 | ~73° | Mediodía - Tonos grises neutros |
| 15:00 | ~52° | Tarde - Ligeramente cálido |
| 18:00 | ~15° | Atardecer - Dorado/naranja |
| 19:00 | ~5° | Crepúsculo - Naranja/rojo intenso |

### Comandos:
```bash
# Ejecutar demo
./opengl_maze ../structure_lighting_demo.qml

# Activar sombras (tecla L)
# Recargar archivo (tecla R) después de cambiar la hora
```

## 📈 Fórmulas de Transición

### Golden Hour (sol bajo)
```glsl
goldenHour = smoothstep(0.3, 0.0, elevFactor)
```
- elevFactor = 0.0 → goldenHour = 1.0 (máximo efecto)
- elevFactor = 0.3 → goldenHour = 0.0 (sin efecto)

### Mediodía (sol alto)
```glsl
midday = smoothstep(0.0, 0.5, elevFactor)
```
- elevFactor = 0.0 → midday = 0.0 (sin efecto)
- elevFactor = 0.5+ → midday = 1.0 (máximo efecto)

### Interpolación de Colores
```glsl
ambientColor = mix(sunriseColor, middayColor, midday)
```
- midday = 0.0 → 100% sunriseColor (cálido)
- midday = 1.0 → 100% middayColor (neutro)
- midday = 0.5 → 50% cada uno (transición)

## 🎯 Resultados

### Antes (Sistema Antiguo)
- ❌ Sombras con tinte azul celeste irreal
- ❌ Luz ambiente constante sin variación
- ❌ Sin relación entre hora del día y colores

### Ahora (Sistema Nuevo)
- ✅ Sombras con tonos realistas según hora
- ✅ Luz ambiental dinámica cálida→neutra
- ✅ Transiciones suaves y naturales
- ✅ Atmósfera más inmersiva y realista

## 🌍 Ejemplos por Ubicación

### Madrid (Lat 40.4°) - Solsticio de Verano
- 6:00 AM: Elevación ~5° → Tonos muy cálidos
- 12:00 PM: Elevación ~73° → Tonos neutros
- 18:00 PM: Elevación ~15° → Tonos cálidos

### Buenos Aires (Lat -34.6°) - Solsticio de Verano
- 6:00 AM: Elevación ~8° → Amaneceres más bajos
- 12:00 PM: Elevación ~78° → Sol más alto (hemisferio sur)
- 18:00 PM: Elevación ~8° → Atardeceres cálidos

### Noruega (Lat 69.6°) - Verano
- 0:00 AM (medianoche): Elevación positiva → Sol de medianoche
- Luz ambiente cálida todo el día

## 🔬 Detalles Técnicos

### Archivos Modificados
1. **shaders/basic.frag**
   - Añadido `uniform float sunElevation`
   - Sistema de colores dinámicos
   - Cálculo de factores goldenHour/midday
   - Interpolación de colores

2. **src/main.cpp**
   - Obtención de `sunElevation` desde `maze->getSunConfig()`
   - Paso de elevación al shader con `shader.setFloat()`
   - Valor default 45° si no hay Sun definido

### Performance
- **Sin impacto**: Cálculos por fragmento muy simples
- **Caché eficiente**: Elevación se calcula una vez al cargar
- **Optimizado**: Usa funciones intrínsecas del GPU (smoothstep, mix)

## 📝 Notas

- El sistema usa la **elevación solar real** calculada astronómicamente
- Las transiciones son **graduales y continuas** gracias a smoothstep
- Los colores están **calibrados para realismo** pero pueden ajustarse
- Compatible con el **sistema de sombras existente**
- **No requiere recarga completa** del nivel, solo presionar R

## 🚀 Mejoras Futuras Posibles

1. **Intensidad de luz variable**
   - Atenuar luz directa con sol bajo
   - Aumentar al mediodía

2. **Color de luz directa**
   - Sol: más amarillo/blanco al mediodía
   - Más naranja/rojo al amanecer/atardecer

3. **Niebla atmosférica**
   - Más densa cerca del horizonte
   - Color según hora del día

4. **Bloom/God rays**
   - Efectos de resplandor con sol bajo
   - Rayos de luz entre objetos
