# Sistema de Iluminación Solar Realista

## Descripción

El sistema de iluminación solar permite simular la posición del sol basándose en:
- **Fecha** (año, mes, día)
- **Hora** del día (con decimales para minutos)
- **Ubicación geográfica** (latitud y longitud)

El cálculo se basa en algoritmos astronómicos que determinan la elevación y azimut del sol para cualquier momento y lugar en la Tierra.

## Objeto QML: `Sun`

### Propiedades

| Propiedad | Tipo | Rango | Default | Descripción |
|-----------|------|-------|---------|-------------|
| `year` | int | - | 2025 | Año |
| `month` | int | 1-12 | 6 | Mes (1=enero, 12=diciembre) |
| `day` | int | 1-31 | 21 | Día del mes |
| `hour` | float | 0.0-24.0 | 12.0 | Hora (decimales = minutos: 12.5 = 12:30) |
| `latitude` | float | -90 a 90 | 0.0 | Latitud (positivo=norte, negativo=sur) |
| `longitude` | float | -180 a 180 | 0.0 | Longitud (positivo=este, negativo=oeste) |
| `intensity` | float | 0.0-1.0 | 1.0 | Intensidad de la luz |
| `distance` | float | >0 | 100.0 | Distancia del sol desde el centro de la escena |
| `enabled` | bool | - | true | Activar/desactivar iluminación solar |

### Ejemplo Básico

```qml
Structure {
    id: "my_scene"
    
    Sun {
        year: 2025
        month: 6
        day: 21
        hour: 12.0
        latitude: 40.4   // Madrid
        longitude: -3.7
    }
    
    // ... resto de la escena
}
```

## Coordenadas Geográficas

### Latitud
- **Norte**: Valores positivos (0° a 90°)
  - Ejemplo: Madrid = 40.4°, Londres = 51.5°, Nueva York = 40.7°
- **Sur**: Valores negativos (0° a -90°)
  - Ejemplo: Buenos Aires = -34.6°, Sydney = -33.9°

### Longitud
- **Este**: Valores positivos (0° a 180°)
  - Ejemplo: Moscú = 37.6°, Tokio = 139.7°
- **Oeste**: Valores negativos (0° a -180°)
  - Ejemplo: Madrid = -3.7°, Nueva York = -74.0°

### Ciudades de Referencia

| Ciudad | Latitud | Longitud |
|--------|---------|----------|
| Madrid | 40.4 | -3.7 |
| Barcelona | 41.4 | 2.2 |
| Londres | 51.5 | -0.1 |
| París | 48.9 | 2.4 |
| Nueva York | 40.7 | -74.0 |
| Buenos Aires | -34.6 | -58.4 |
| Sydney | -33.9 | 151.2 |
| Tokio | 35.7 | 139.7 |
| Ciudad del Cabo | -33.9 | 18.4 |
| Reikiavik | 64.1 | -21.9 |

## Casos de Uso

### 1. Amanecer
```qml
Sun {
    hour: 7.0
    intensity: 0.8  // Luz más suave
}
```

### 2. Mediodía (máxima elevación)
```qml
Sun {
    hour: 12.0
    intensity: 1.0  // Luz intensa
}
```

### 3. Atardecer
```qml
Sun {
    hour: 18.5  // 6:30 PM
    intensity: 0.9
}
```

### 4. Estaciones del Año

**Solsticio de Verano (Hemisferio Norte)**
```qml
Sun {
    month: 6
    day: 21
    // Sol más alto, días más largos
}
```

**Solsticio de Invierno (Hemisferio Norte)**
```qml
Sun {
    month: 12
    day: 21
    // Sol más bajo, días más cortos
}
```

**Equinoccios**
```qml
Sun {
    month: 3   // o 9
    day: 20    // o 22
    // Día y noche iguales
}
```

### 5. Fenómenos Especiales

**Sol de Medianoche (Círculo Polar Ártico)**
```qml
Sun {
    year: 2025
    month: 6
    day: 21
    hour: 0.0        // Medianoche
    latitude: 69.6   // Tromsø, Noruega
    longitude: 18.9
    intensity: 0.5   // Sol visible pero bajo
}
```

## Cálculos Astronómicos

El sistema calcula:

1. **Día Juliano** - Referencia temporal astronómica
2. **Longitud Solar Media** - Posición del sol en su órbita
3. **Anomalía Media** - Corrección por órbita elíptica
4. **Declinación Solar** - Ángulo respecto al ecuador
5. **Ángulo Horario** - Rotación de la Tierra
6. **Elevación** - Altura sobre el horizonte (0° a 90°)
7. **Azimut** - Dirección desde el norte (0° a 360°)

### Sistema de Coordenadas

- **Azimut**: 0° = Norte, 90° = Este, 180° = Sur, 270° = Oeste
- **Elevación**: 0° = horizonte, 90° = cenit (directamente arriba)

### Conversión a Coordenadas Cartesianas

```
x = distance × cos(elevation) × sin(azimuth)
y = distance × cos(elevation) × cos(azimuth)
z = distance × sin(elevation)
```

## Integración con Sombras

El sistema actualiza automáticamente la posición de la luz para el shadow mapping. Las sombras se proyectan correctamente según la posición solar calculada.

Para activar sombras, presiona **L** en el visor.

## Limitaciones

1. No simula refracción atmosférica
2. No modela nubosidad
3. Intensidad constante (no varía con elevación solar)
4. No incluye luz difusa del cielo

## Archivos del Sistema

- `src/SunCalculator.h/cpp` - Cálculos astronómicos
- `src/StructureBuilder.cpp` - Procesamiento del elemento Sun
- `src/Maze.h/cpp` - Exposición de configuración solar
- `src/main.cpp` - Integración con iluminación OpenGL

## Referencias

- Algoritmo basado en fórmulas simplificadas de mecánica celeste
- Precisión suficiente para visualización (±1-2 grados)
- J2000.0 como época de referencia (1 enero 2000, 12:00 UTC)
