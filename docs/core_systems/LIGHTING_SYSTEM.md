# Sistema de Iluminación Mejorado

## Cambios Implementados

Se ha mejorado el sistema de iluminación del shader para simular luz ambiental realista además de la luz solar directa.

## Componentes del Sistema de Iluminación

### 1. **Luz Ambiental Base** (25%)
- Iluminación omnidireccional básica
- Color ligeramente azulado para simular luz del cielo
- Presente en toda la escena

### 2. **Luz del Cielo (Hemisférica)** (30%)
- Simula la iluminación desde el cielo abierto
- Más intensa en superficies horizontales mirando hacia arriba
- Color azul celeste (0.53, 0.81, 0.92)
- Implementa iluminación hemisférica basada en normales

### 3. **Luz Indirecta del Suelo** (15%)
- Simula rebote de luz desde el suelo
- Afecta superficies que miran hacia abajo
- Color cálido (0.8, 0.75, 0.7)
- Da sensación de espacio más realista

### 4. **Oclusión Ambiental (AO)**
- Factor de oclusión basado en orientación
- Reduce luz en superficies verticales y rincones
- Rango: 0.7 (vertical) a 1.0 (horizontal hacia arriba)

### 5. **Iluminación Directa Solar**
- Luz direccional del sol
- Componentes diffuse y specular
- Afectada por sistema de sombras

### 6. **Sombras Mejoradas**
- Las sombras no son completamente negras
- En áreas sombreadas hay iluminación ambiental azulada suave
- Factor de sombra reducido a 70% para mayor realismo
- PCF (Percentage Closer Filtering) para bordes suaves

### 7. **Post-procesamiento**
- Corrección gamma ligera (0.95)
- Mejora contraste y saturación

## Parámetros Técnicos

```glsl
// Intensidades
Base Ambient:     0.25  (25%)
Sky Light:        0.30  (30%)
Ground Light:     0.15  (15%)
Shadow Ambient:   0.15  (15% adicional en sombras)
Shadow Factor:    0.70  (70% de oscurecimiento)

// Colores
Sky Color:        RGB(0.53, 0.81, 0.92) - Azul cielo
Ground Color:     RGB(0.80, 0.75, 0.70) - Cálido tierra
Shadow Tint:      RGB(0.60, 0.70, 0.90) - Azul sombra
```

## Comparación: Antes vs Después

### Antes:
- Luz ambiental uniforme (30%)
- Sombras completamente negras
- Sin simulación de luz del cielo
- Sin luz indirecta

### Después:
- Sistema de iluminación multi-componente
- Luz del cielo hemisférica
- Luz indirecta del suelo
- Oclusión ambiental
- Sombras con tinte azul suave
- Mayor realismo y profundidad

## Uso

La iluminación mejorada se aplica automáticamente. Para ver el efecto completo:

1. Ejecuta la aplicación
2. Presiona **L** para activar sombras
3. Observa cómo las áreas sombreadas tienen luz ambiental azulada
4. Las superficies horizontales reciben más luz del cielo
5. Las superficies inferiores tienen un tinte cálido del rebote del suelo

## Notas Técnicas

- El sistema usa aproximaciones eficientes (no ray-tracing)
- Mantiene buen rendimiento (sin costo adicional significativo)
- Compatible con el sistema de sombras existente
- Funciona con y sin texturas
