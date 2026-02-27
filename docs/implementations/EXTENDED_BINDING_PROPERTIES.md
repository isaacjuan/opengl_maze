# Propiedades Calculadas para Bindings / Calculated Properties for Bindings

## Descripción / Description

El sistema de bindings ahora soporta propiedades calculadas automáticamente para elementos `Box`, permitiendo posicionar elementos de forma relativa a otros usando sus bordes, centros y extremos.

The binding system now supports automatically calculated properties for `Box` elements, allowing you to position elements relative to others using their edges, centers, and extremes.

## Propiedades Disponibles / Available Properties

> **Nota importante**: Las propiedades con prefijo `bound` consideran automáticamente las rotaciones del elemento, calculando su "bounding box" (caja envolvente) virtual. Esto significa que un cubo de 2x2x2 rotado 45° en Y tendrá un `boundWidth` de aproximadamente 2.83 (la diagonal).

### Coordenadas del Centro / Center Coordinates

- **`centerX`**: Centro en el eje X / Center on X axis
  - Valor: `x`
  - Uso: Alinear horizontalmente con el centro de otro elemento

- **`centerY`**: Centro en el eje Y / Center on Y axis
  - Valor: `y`
  - Uso: Alinear en profundidad con el centro de otro elemento

- **`centerZ`**: Centro en el eje Z (altura) / Center on Z axis (height)
  - Valor: `baseZ + height/2`
  - Uso: Posicionar a media altura de otro elemento

### Coordenadas en Altura (Eje Z) / Height Coordinates (Z Axis)

- **`top`** o **`topZ`**: Parte superior del elemento / Top of the element
  - Valor: `baseZ + height`
  - Uso: Apilar elementos uno sobre otro
  - Ejemplo: `baseZ: base.top` - Coloca el elemento sobre "base"

- **`bottom`**, **`bottomZ`** o **`baseZ`**: Parte inferior del elemento / Bottom of the element
  - Valor: `baseZ`
  - Uso: Alinear bases de elementos
  - Ejemplo: `baseZ: floor.bottom` - Alinea con el piso

### Coordenadas en Ancho (Eje X) / Width Coordinates (X Axis)

- **`left`**: Borde izquierdo / Left edge
  - Valor: `x - width/2`
  - Uso: Alinear con el lado izquierdo de otro elemento
  - Ejemplo: `x: base.left` - Posiciona en el borde izquierdo de "base"

- **`right`**: Borde derecho / Right edge
  - Valor: `x + width/2`
  - Uso: Alinear con el lado derecho de otro elemento
  - Ejemplo: `x: base.right` - Posiciona en el borde derecho de "base"

### Coordenadas en Profundidad (Eje Y) / Depth Coordinates (Y Axis)

- **`front`**: Borde frontal (menor Y) / Front edge (lower Y)
  - Valor: `y - depth/2`
  - Uso: Alinear con el frente de otro elemento
  - Ejemplo: `y: base.front` - Posiciona en el frente de "base"

- **`back`**: Borde trasero (mayor Y) / Back edge (higher Y)
  - Valor: `y + depth/2`
  - Uso: Alinear con la parte trasera de otro elemento
  - Ejemplo: `y: base.back` - Posiciona en la parte trasera de "base"

### Propiedades Considerando Rotación / Rotation-Aware Properties

Estas propiedades calculan automáticamente el punto más bajo/alto y las dimensiones del "bounding box" considerando cualquier rotación en X, Y o Z:

#### Altura con Rotación / Height with Rotation

- **`lowestPoint`** o **`lowestZ`**: Punto más bajo del elemento rotado
  - Calcula: La coordenada Z del vértice más bajo considerando todas las rotaciones
  - Uso: Detectar dónde termina realmente un elemento rotado
  - Ejemplo: Un cubo rotado 45° que toca el suelo con un vértice

- **`highestPoint`** o **`highestZ`**: Punto más alto del elemento rotado
  - Calcula: La coordenada Z del vértice más alto considerando todas las rotaciones
  - Uso: Apilar elementos sobre objetos rotados
  - Ejemplo: `baseZ: beam.highestPoint` - Coloca un techo sobre una viga inclinada

- **`vertexOffset`** o **`lowestOffset`**: Distancia desde baseZ hasta el punto más bajo
  - Calcula: `maxRadius - height/2` donde maxRadius considera todas las dimensiones
  - Uso: Calcular el baseZ necesario para que un elemento rotado toque una superficie
  - Ejemplo: `baseZ: floor.top + vertexOffset` - Para que el vértice toque el piso

#### Dimensiones del Bounding Box / Bounding Box Dimensions

- **`boundWidth`** o **`maxWidth`**: Ancho máximo del bounding box
  - Calcula: Proyección máxima en el eje X considerando rotaciones
  - Ejemplo: Un cubo 2x2 rotado 45° en Y → `boundWidth ≈ 2.83`

- **`boundDepth`** o **`maxDepth`**: Profundidad máxima del bounding box
  - Calcula: Proyección máxima en el eje Y considerando rotaciones
  - Ejemplo: Una viga rotada en X → `boundDepth` aumenta por la rotación

- **`boundHeight`** o **`maxHeight`**: Altura máxima del bounding box
  - Calcula: Proyección máxima en el eje Z considerando rotaciones
  - Ejemplo: Un cubo rotado en Z → `boundHeight` aumenta

#### Bordes del Bounding Box / Bounding Box Edges

- **`boundLeft`**: Borde izquierdo del bounding box (menor X)
  - Calcula: `x - boundWidth/2`
  - Uso: Posicionar elementos al lado izquierdo de un objeto rotado

- **`boundRight`**: Borde derecho del bounding box (mayor X)
  - Calcula: `x + boundWidth/2`
  - Uso: Posicionar elementos al lado derecho de un objeto rotado

- **`boundFront`**: Borde frontal del bounding box (menor Y)
  - Calcula: `y - boundDepth/2`
  - Uso: Posicionar elementos al frente de un objeto rotado

- **`boundBack`**: Borde trasero del bounding box (mayor Y)
  - Calcula: `y + boundDepth/2`
  - Uso: Posicionar elementos detrás de un objeto rotado

## Ejemplos de Uso / Usage Examples

### Apilar Elementos / Stacking Elements

```qml
// Caja base
Box {
    id: "base"
    x: 10
    y: 10
    baseZ: 0
    width: 4
    depth: 4
    height: 2
}

// Caja encima
Box {
    id: "on_top"
    x: base.centerX      // Mismo centro X
    y: base.centerY      // Mismo centro Y
    baseZ: base.top      // Apoyada en la parte superior
    width: 3
    depth: 3
    height: 1.5
}
```

### Columnas en las Esquinas / Corner Columns

```qml
Box {
    id: "platform"
    x: 10
    y: 10
    baseZ: 0
    width: 8
    depth: 8
    height: 0.5
}

// Esquina frontal-izquierda
Box {
    id: "col_fl"
    x: platform.left     // Borde izquierdo
    y: platform.front    // Borde frontal
    baseZ: platform.top  // Sobre la plataforma
    width: 0.5
    depth: 0.5
    height: 3
}

// Esquina frontal-derecha
Box {
    id: "col_fr"
    x: platform.right    // Borde derecho
    y: platform.front    // Borde frontal
    baseZ: platform.top
    width: 0.5
    depth: 0.5
    height: 3
}

// Esquina trasera-izquierda
Box {
    id: "col_bl"
    x: platform.left
    y: platform.back     // Borde trasero
    baseZ: platform.top
    width: 0.5
    depth: 0.5
    height: 3
}

// Esquina trasera-derecha
Box {
    id: "col_br"
    x: platform.right
    y: platform.back
    baseZ: platform.top
    width: 0.5
    depth: 0.5
    height: 3
}
```

### Vigas Conectando Columnas / Beams Connecting Columns

```qml
// Viga frontal
Box {
    id: "front_beam"
    x: platform.centerX  // Centro horizontal
    y: platform.front    // Alineado al frente
    baseZ: col_fl.top    // Sobre las columnas
    width: 8.5           // Ancho para cubrir toda la plataforma
    depth: 0.3
    height: 0.3
}

// Viga lateral izquierda
Box {
    id: "left_beam"
    x: platform.left     // Lado izquierdo
    y: platform.centerY  // Centro en profundidad
    baseZ: col_fl.top
    width: 0.3
    depth: 8.5           // Profundidad para cubrir todo
    height: 0.3
}
```

### Alineación con Bordes / Edge Alignment

```qml
Box {
    id: "base"
    x: 10
    y: 10
    baseZ: 0
    width: 6
    depth: 6
    height: 1
}

// Elemento en el borde izquierdo
Box {
    x: base.left
    y: base.centerY
    baseZ: base.top
    width: 1
    depth: 1
    height: 2
}

// Elemento en el centro
Box {
    x: base.centerX
    y: base.centerY
    baseZ: base.top
    width: 1
    depth: 1
    height: 2
}

// Elemento en el borde derecho
Box {
    x: base.right
    y: base.centerY
    baseZ: base.top
    width: 1
    depth: 1
    height: 2
}
```

## Sistema de Coordenadas / Coordinate System

```
Z (altura/height) ↑
                  |
                  |    Y (profundidad/depth)
                  |   ↗
                  |  /
                  | /
                  |/
                  +----------→ X (ancho/width)

En Box:
- x, y: centro del elemento en planta
- baseZ: base del elemento en altura
- width: dimensión en eje X (left ← → right)
- depth: dimensión en eje Y (front ← → back)
- height: dimensión en eje Z (bottom ← → top)

Propiedades calculadas:
- left = x - width/2
- right = x + width/2
- front = y - depth/2
- back = y + depth/2
- bottom = baseZ
- top = baseZ + height
- centerX = x
- centerY = y
- centerZ = baseZ + height/2
```

## Casos de Uso Comunes / Common Use Cases

### 1. Estructura con Columnas en las Esquinas / Structure with Corner Columns
Ver: `structure_extended_bindings_test.qml`

### 2. Techo sobre Vigas / Roof on Beams
```qml
Box {
    id: "roof"
    x: base.centerX
    y: base.centerY
    baseZ: beam.top      // Se apoya en las vigas
    width: 10
    depth: 10
    height: 0.2
}
```

### 3. Puerta en el Centro del Muro / Door in Wall Center
```qml
Box {
    id: "wall"
    x: 10
    y: 5
    baseZ: 0
    width: 8
    depth: 0.3
    height: 3
}

Box {
    id: "door"
    x: wall.centerX      // Centro del muro
    y: wall.centerY
    baseZ: wall.bottom   // En el piso
    width: 1.5
    depth: 0.4
    height: 2.2
}
```

### 4. Array de Elementos en un Borde / Array of Elements on an Edge
```qml
Box {
    id: "platform"
    x: 10
    y: 10
    baseZ: 0
    width: 10
    depth: 10
    height: 0.5
}

// Primera lámpara
Box {
    x: platform.left
    y: 8
    baseZ: platform.top
    width: 0.3
    depth: 0.3
    height: 2
}

// Segunda lámpara
Box {
    x: platform.left
    y: 10
    baseZ: platform.top
    width: 0.3
    depth: 0.3
    height: 2
}

// Tercera lámpara
Box {
    x: platform.left
    y: 12
    baseZ: platform.top
    width: 0.3
    depth: 0.3
    height: 2
}
```

## Ventajas / Advantages

✅ **Posicionamiento Intuitivo**: No es necesario calcular manualmente las coordenadas de los bordes
✅ **Código Más Legible**: `x: base.left` es más claro que `x: base.x - base.width/2`
✅ **Mantenimiento Fácil**: Al cambiar el tamaño de un elemento, todos los elementos vinculados se ajustan automáticamente
✅ **Menos Errores**: El sistema calcula correctamente las posiciones basándose en las dimensiones actuales
✅ **Construcción Paramétrica**: Permite crear estructuras complejas que se adaptan a cambios en las dimensiones base

## Archivo de Prueba / Test File

Consulta `structure_extended_bindings_test.qml` para ver un ejemplo completo que demuestra:
- Apilamiento vertical (top/bottom)
- Posicionamiento en bordes (left/right/front/back)
- Columnas en las 4 esquinas
- Vigas conectando columnas
- Techo sobre la estructura

Check `structure_extended_bindings_test.qml` for a complete example demonstrating:
- Vertical stacking (top/bottom)
- Edge positioning (left/right/front/back)
- Columns at all 4 corners
- Beams connecting columns
- Roof over the structure
