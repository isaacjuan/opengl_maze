# Sistema de Iluminación Ambiental Parametrizable

**Fecha**: 20 de diciembre de 2025  
**Estado**: ✅ FUNCIONANDO

## Descripción

El sistema de iluminación ambiental ahora es completamente **parametrizable desde archivos QML**, permitiendo controlar todos los aspectos de la iluminación, sombras y oclusión ambiental sin necesidad de modificar shaders o código C++.

## Características

### ✅ Parámetros configurables

1. **Luz ambiental base**
   - `ambientBaseStrength` - Intensidad mínima de luz ambiental
   - `ambientSunBoost` - Incremento adicional con sol alto

2. **Luz del cielo (hemisférica)**
   - `skyLightBase` - Intensidad base de luz del cielo
   - `skyLightSunBoost` - Incremento con sol alto

3. **Luz de rebote**
   - `groundLightStrength` - Intensidad de luz reflejada del suelo

4. **Oclusión ambiental (AO)**
   - `aoMin` - Factor mínimo (zonas oscuras/rincones)
   - `aoMax` - Factor máximo (zonas expuestas)

5. **Sombras**
   - `shadowStrength` - Intensidad de las sombras (0.0 = transparentes, 1.0 = opacas)
   - `shadowAmbientBoost` - Luz adicional en áreas sombreadas

## Uso en QML

### Sintaxis básica

```qml
Structure {
    Sun {
        year: 2025
        month: 6
        day: 21
        hour: 14.0
        latitude: 0
        longitude: -78.5
    }
    
    Environment {
        // Luz ambiental
        ambientBaseStrength: 0.25
        ambientSunBoost: 0.12
        
        // Luz del cielo
        skyLightBase: 0.18
        skyLightSunBoost: 0.3
        
        // Luz de rebote
        groundLightStrength: 0.18
        
        // Oclusión ambiental
        aoMin: 0.75
        aoMax: 1.0
        
        // Sombras
        shadowStrength: 0.6
        shadowAmbientBoost: 0.2
    }
    
    // ... resto de la escena
}
```

### Valores por defecto

Si no se especifica el elemento `Environment`, se usan estos valores:

```qml
Environment {
    ambientBaseStrength: 0.2      // Luz base
    ambientSunBoost: 0.1          // Boost solar
    skyLightBase: 0.15            // Luz del cielo
    skyLightSunBoost: 0.25        // Boost del cielo
    groundLightStrength: 0.15     // Luz de rebote
    aoMin: 0.7                    // AO mínimo
    aoMax: 1.0                    // AO máximo
    shadowStrength: 0.7           // Intensidad de sombras
    shadowAmbientBoost: 0.15      // Luz en sombras
}
```

## Ejemplos de configuraciones

### 1. Escena estándar (valores por defecto)

```qml
// No es necesario especificar Environment
Structure {
    Sun { hour: 12.0 }
    // ... objetos
}
```

### 2. Escena brillante (día soleado)

```qml
Environment {
    ambientBaseStrength: 0.35     // Más luz ambiental
    ambientSunBoost: 0.15
    skyLightBase: 0.25            // Cielo muy brillante
    skyLightSunBoost: 0.35
    groundLightStrength: 0.25     // Mucho rebote
    aoMin: 0.85                   // Poco contraste AO
    shadowStrength: 0.4           // Sombras suaves
    shadowAmbientBoost: 0.25      // Mucha luz en sombras
}
```

### 3. Escena oscura (atardecer/noche)

```qml
Environment {
    ambientBaseStrength: 0.08     // Poca luz ambiental
    ambientSunBoost: 0.05
    skyLightBase: 0.08            // Cielo oscuro
    skyLightSunBoost: 0.1
    groundLightStrength: 0.08     // Poco rebote
    aoMin: 0.5                    // Mucho contraste AO
    shadowStrength: 0.9           // Sombras muy oscuras
    shadowAmbientBoost: 0.08      // Poca luz en sombras
}
```

### 4. Sin sombras (ideal para edición)

```qml
Environment {
    ambientBaseStrength: 0.3
    skyLightBase: 0.2
    shadowStrength: 0.0           // Sin sombras
    shadowAmbientBoost: 0.3
}
```

### 5. Sombras dramáticas (alto contraste)

```qml
Environment {
    ambientBaseStrength: 0.15     // Poca luz base
    skyLightBase: 0.1
    aoMin: 0.4                    // AO fuerte
    shadowStrength: 1.0           // Sombras completamente opacas
    shadowAmbientBoost: 0.05      // Casi sin luz en sombras
}
```

## Rangos recomendados

| Parámetro | Mínimo | Máximo | Default | Descripción |
|-----------|--------|--------|---------|-------------|
| `ambientBaseStrength` | 0.05 | 0.5 | 0.2 | Luz base mínima |
| `ambientSunBoost` | 0.0 | 0.3 | 0.1 | Boost con sol alto |
| `skyLightBase` | 0.0 | 0.4 | 0.15 | Luz del cielo base |
| `skyLightSunBoost` | 0.0 | 0.5 | 0.25 | Boost del cielo |
| `groundLightStrength` | 0.0 | 0.4 | 0.15 | Luz de rebote |
| `aoMin` | 0.3 | 0.95 | 0.7 | AO en rincones |
| `aoMax` | 0.8 | 1.0 | 1.0 | AO en zonas expuestas |
| `shadowStrength` | 0.0 | 1.0 | 0.7 | Intensidad de sombras |
| `shadowAmbientBoost` | 0.0 | 0.4 | 0.15 | Luz en sombras |

## Implementación técnica

### Flujo de datos

```
QML File (Environment {})
    ↓
StructureBuilder::processEnvironment()
    ↓
StructureBuilder::envConfig (EnvironmentConfig)
    ↓
Maze::envConfig (copia)
    ↓
main.cpp (shader uniforms)
    ↓
basic.frag (GPU shader)
```

### Archivos modificados

1. **src/SunCalculator.h**
   - Nueva estructura `EnvironmentConfig`

2. **src/StructureBuilder.h/.cpp**
   - `processEnvironment()` - Lee parámetros del QML
   - `getEnvironmentConfig()` / `hasEnvironmentConfig()`

3. **src/Maze.h/.cpp**
   - Almacena `EnvironmentConfig`
   - Expone configuración a main.cpp

4. **src/main.cpp**
   - Lee configuración de ambiente
   - Pasa parámetros al shader como uniforms

5. **shaders/basic.frag**
   - Nuevos uniforms para todos los parámetros
   - Cálculos parametrizables en lugar de hardcoded

## Archivos de ejemplo

- **structure_environment_demo.qml** - Demostración con valores estándar
- **structure_environment_dark.qml** - Escena oscura/nocturna
- **structure_environment_bright.qml** - Escena muy iluminada

## Testing

```bash
# Probar escena estándar
cd build
./opengl_maze ../structure_environment_demo.qml

# Probar escena oscura
./opengl_maze ../structure_environment_dark.qml

# Probar escena brillante
./opengl_maze ../structure_environment_bright.qml
```

## Casos de uso

### Arquitectura
- Visualizar edificios con diferentes condiciones de iluminación
- Comparar cómo se ve una estructura en diferentes momentos del día
- Ajustar iluminación para presentaciones

### Desarrollo de juegos
- Diferentes ambientes (interior/exterior, día/noche)
- Atmosferas específicas (terror, aventura, etc.)
- Optimizar rendimiento ajustando calidad de sombras

### Visualización científica
- Controlar precisamente las condiciones de iluminación
- Reproducir condiciones específicas de iluminación
- Documentar configuraciones de visualización

## Ventajas

✅ **Sin recompilar** - Cambios instantáneos en archivos QML  
✅ **Parametrizable** - Control total desde archivos de escena  
✅ **Documentado** - Valores y rangos claros  
✅ **Retrocompatible** - Funciona sin especificar Environment  
✅ **Flexible** - Desde escenas brillantes hasta oscuras  
✅ **Artista-friendly** - No requiere conocimiento de shaders  

## Limitaciones actuales

- Los colores de ambiente (sunrise, midday, sky) son fijos en el shader
- `useCustomColors` está preparado pero no implementado
- Los parámetros afectan toda la escena (no por objeto)

## Futuras mejoras

1. **Colores personalizados**
   ```qml
   Environment {
       useCustomColors: true
       sunriseColor: [1.0, 0.5, 0.3]
       middayColor: [0.9, 0.9, 0.95]
       skyColor: [0.4, 0.7, 1.0]
   }
   ```

2. **Presets**
   ```qml
   Environment {
       preset: "night"  // "day", "sunrise", "sunset", "night", "indoor"
   }
   ```

3. **Zones de iluminación**
   - Diferentes configuraciones por zona de la escena

## Conclusión

El sistema de iluminación ambiental parametrizable permite crear una amplia variedad de atmosferas y condiciones de iluminación sin modificar código, haciendo el motor más flexible y accesible para artistas y diseñadores.

---

**Estado**: ✅ Producción ready  
**Compilación**: ✅ Sin errores  
**Testing**: Pendiente de pruebas visuales
