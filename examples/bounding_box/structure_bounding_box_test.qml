// Test de bounding box con rotaciones
// Demuestra las propiedades automáticas para elementos rotados:
// - lowestPoint / lowestZ: punto más bajo considerando rotación
// - highestPoint / highestZ: punto más alto considerando rotación
// - vertexOffset: distancia desde baseZ al vértice más bajo
// - boundWidth / maxWidth: ancho del bounding box
// - boundDepth / maxDepth: profundidad del bounding box
// - boundHeight / maxHeight: altura del bounding box
// - boundLeft, boundRight, boundFront, boundBack: bordes del bounding box

Structure {
    id: "test_bounding_box"
    
    Sun {
        year: 2025
        month: 3
        day: 20
        hour: 12.0
        latitude: 0
        longitude: -78.5
    }
    
    // Piso de referencia
    Box {
        id: "floor"
        x: 10
        y: 10
        baseZ: 0
        width: 20
        depth: 20
        height: 0.1
        texture: "wall.jpg"
    }
    
    // === Ejemplo 1: Cubo rotado 45° en Y posándose en un vértice ===
    
    // Plataforma base
    Box {
        id: "platform"
        x: 8
        y: 8
        baseZ: 0.1
        width: 4
        depth: 4
        height: 0.3
        texture: "wall.jpg"
    }
    
    // Cubo rotado 45° que se posa sobre la plataforma en un vértice
    // SIN necesidad de cálculos manuales!
    Box {
        id: "diamond_cube"
        x: platform.centerX
        y: platform.centerY
        baseZ: platform.top
        width: 2
        depth: 2
        height: 2
        texture: "wall.jpg"
        rotY: 45
    }
    
    // === Bounding Box Wireframe para diamond_cube ===
    // Dibuja las 12 aristas del bounding box usando cajas delgadas
    
    // Aristas inferiores (base del bounding box)
    Box {
        // Arista inferior frontal-izquierda a frontal-derecha
        x: diamond_cube.centerX
        y: diamond_cube.boundFront
        baseZ: diamond_cube.lowestPoint
        width: diamond_cube.boundWidth
        depth: 0.02
        height: 0.02
        texture: "wall.jpg"
    }
    Box {
        // Arista inferior trasera-izquierda a trasera-derecha
        x: diamond_cube.centerX
        y: diamond_cube.boundBack
        baseZ: diamond_cube.lowestPoint
        width: diamond_cube.boundWidth
        depth: 0.02
        height: 0.02
        texture: "wall.jpg"
    }
    Box {
        // Arista inferior izquierda frontal a trasera
        x: diamond_cube.boundLeft
        y: diamond_cube.centerY
        baseZ: diamond_cube.lowestPoint
        width: 0.02
        depth: diamond_cube.boundDepth
        height: 0.02
        texture: "wall.jpg"
    }
    Box {
        // Arista inferior derecha frontal a trasera
        x: diamond_cube.boundRight
        y: diamond_cube.centerY
        baseZ: diamond_cube.lowestPoint
        width: 0.02
        depth: diamond_cube.boundDepth
        height: 0.02
        texture: "wall.jpg"
    }
    
    // Aristas superiores (tope del bounding box)
    Box {
        // Arista superior frontal-izquierda a frontal-derecha
        x: diamond_cube.centerX
        y: diamond_cube.boundFront
        baseZ: diamond_cube.highestPoint
        width: diamond_cube.boundWidth
        depth: 0.02
        height: 0.02
        texture: "wall.jpg"
    }
    Box {
        // Arista superior trasera-izquierda a trasera-derecha
        x: diamond_cube.centerX
        y: diamond_cube.boundBack
        baseZ: diamond_cube.highestPoint
        width: diamond_cube.boundWidth
        depth: 0.02
        height: 0.02
        texture: "wall.jpg"
    }
    Box {
        // Arista superior izquierda frontal a trasera
        x: diamond_cube.boundLeft
        y: diamond_cube.centerY
        baseZ: diamond_cube.highestPoint
        width: 0.02
        depth: diamond_cube.boundDepth
        height: 0.02
        texture: "wall.jpg"
    }
    Box {
        // Arista superior derecha frontal a trasera
        x: diamond_cube.boundRight
        y: diamond_cube.centerY
        baseZ: diamond_cube.highestPoint
        width: 0.02
        depth: diamond_cube.boundDepth
        height: 0.02
        texture: "wall.jpg"
    }
    
    // Aristas verticales (columnas en las esquinas)
    Box {
        // Esquina frontal-izquierda
        x: diamond_cube.boundLeft
        y: diamond_cube.boundFront
        baseZ: diamond_cube.lowestPoint
        width: 0.02
        depth: 0.02
        height: diamond_cube.boundHeight
        texture: "wall.jpg"
    }
    Box {
        // Esquina frontal-derecha
        x: diamond_cube.boundRight
        y: diamond_cube.boundFront
        baseZ: diamond_cube.lowestPoint
        width: 0.02
        depth: 0.02
        height: diamond_cube.boundHeight
        texture: "wall.jpg"
    }
    Box {
        // Esquina trasera-izquierda
        x: diamond_cube.boundLeft
        y: diamond_cube.boundBack
        baseZ: diamond_cube.lowestPoint
        width: 0.02
        depth: 0.02
        height: diamond_cube.boundHeight
        texture: "wall.jpg"
    }
    Box {
        // Esquina trasera-derecha
        x: diamond_cube.boundRight
        y: diamond_cube.boundBack
        baseZ: diamond_cube.lowestPoint
        width: 0.02
        depth: 0.02
        height: diamond_cube.boundHeight
        texture: "wall.jpg"
    }
    
    // === Ejemplo 2: Viga rotada sobre columnas ===
    
    // Dos columnas
    Box {
        id: "col1"
        x: 14
        y: 8
        baseZ: 0.1
        width: 0.4
        depth: 0.4
        height: 3
        texture: "wall.jpg"
    }
    
    Box {
        id: "col2"
        x: 18
        y: 8
        baseZ: 0.1
        width: 0.4
        depth: 0.4
        height: 3
        texture: "wall.jpg"
    }
    
    // Viga inclinada conectando las columnas
    // Rotada 30° en Y y 15° en Z para mostrar el bounding box
    Box {
        id: "inclined_beam"
        x: 16              // Centro entre columnas
        y: 8
        baseZ: col1.top
        width: 5
        depth: 0.3
        height: 0.4
        texture: "wall.jpg"
        rotY: 30
        rotZ: 15
    }
    
    // === Bounding Box Wireframe para inclined_beam ===
    
    // Aristas inferiores
    Box {
        x: inclined_beam.centerX
        y: inclined_beam.boundFront
        baseZ: inclined_beam.lowestPoint
        width: inclined_beam.boundWidth
        depth: 0.02
        height: 0.02
        texture: "wall.jpg"
    }
    Box {
        x: inclined_beam.centerX
        y: inclined_beam.boundBack
        baseZ: inclined_beam.lowestPoint
        width: inclined_beam.boundWidth
        depth: 0.02
        height: 0.02
        texture: "wall.jpg"
    }
    Box {
        x: inclined_beam.boundLeft
        y: inclined_beam.centerY
        baseZ: inclined_beam.lowestPoint
        width: 0.02
        depth: inclined_beam.boundDepth
        height: 0.02
        texture: "wall.jpg"
    }
    Box {
        x: inclined_beam.boundRight
        y: inclined_beam.centerY
        baseZ: inclined_beam.lowestPoint
        width: 0.02
        depth: inclined_beam.boundDepth
        height: 0.02
        texture: "wall.jpg"
    }
    
    // Aristas superiores
    Box {
        x: inclined_beam.centerX
        y: inclined_beam.boundFront
        baseZ: inclined_beam.highestPoint
        width: inclined_beam.boundWidth
        depth: 0.02
        height: 0.02
        texture: "wall.jpg"
    }
    Box {
        x: inclined_beam.centerX
        y: inclined_beam.boundBack
        baseZ: inclined_beam.highestPoint
        width: inclined_beam.boundWidth
        depth: 0.02
        height: 0.02
        texture: "wall.jpg"
    }
    Box {
        x: inclined_beam.boundLeft
        y: inclined_beam.centerY
        baseZ: inclined_beam.highestPoint
        width: 0.02
        depth: inclined_beam.boundDepth
        height: 0.02
        texture: "wall.jpg"
    }
    Box {
        x: inclined_beam.boundRight
        y: inclined_beam.centerY
        baseZ: inclined_beam.highestPoint
        width: 0.02
        depth: inclined_beam.boundDepth
        height: 0.02
        texture: "wall.jpg"
    }
    
    // Aristas verticales
    Box {
        x: inclined_beam.boundLeft
        y: inclined_beam.boundFront
        baseZ: inclined_beam.lowestPoint
        width: 0.02
        depth: 0.02
        height: inclined_beam.boundHeight
        texture: "wall.jpg"
    }
    Box {
        x: inclined_beam.boundRight
        y: inclined_beam.boundFront
        baseZ: inclined_beam.lowestPoint
        width: 0.02
        depth: 0.02
        height: inclined_beam.boundHeight
        texture: "wall.jpg"
    }
    Box {
        x: inclined_beam.boundLeft
        y: inclined_beam.boundBack
        baseZ: inclined_beam.lowestPoint
        width: 0.02
        depth: 0.02
        height: inclined_beam.boundHeight
        texture: "wall.jpg"
    }
    Box {
        x: inclined_beam.boundRight
        y: inclined_beam.boundBack
        baseZ: inclined_beam.lowestPoint
        width: 0.02
        depth: 0.02
        height: inclined_beam.boundHeight
        texture: "wall.jpg"
    }
    
    // === Ejemplo 3: Torre de cubos rotados apilados ===
    
    // Base para la torre
    Box {
        id: "tower_base"
        x: 14
        y: 14
        baseZ: 0.1
        width: 3
        depth: 3
        height: 0.4
        texture: "wall.jpg"
    }
    
    // Nivel 1: rotado 0°
    Box {
        id: "tower1"
        x: tower_base.centerX
        y: tower_base.centerY
        baseZ: tower_base.top
        width: 2
        depth: 2
        height: 1.5
        texture: "wall.jpg"
        rotY: 0
    }
    
    // Nivel 2: rotado 45°
    Box {
        id: "tower2"
        x: tower1.centerX
        y: tower1.centerY
        baseZ: tower1.top
        width: 1.8
        depth: 1.8
        height: 1.5
        texture: "wall.jpg"
        rotY: 45
    }
    
    // Nivel 3: rotado 90° (vuelve a alinearse)
    Box {
        id: "tower3"
        x: tower2.centerX
        y: tower2.centerY
        baseZ: tower2.highestPoint  // Usa el punto más alto del nivel anterior
        width: 1.6
        depth: 1.6
        height: 1.5
        texture: "wall.jpg"
        rotY: 90
    }
    
    // Coronación: pequeño cubo rotado
    Box {
        id: "tower_crown"
        x: tower3.centerX
        y: tower3.centerY
        baseZ: tower3.highestPoint
        width: 0.8
        depth: 0.8
        height: 0.8
        texture: "wall.jpg"
        rotY: 45
    }
}
