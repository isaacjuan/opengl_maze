// Test de propiedades calculadas extendidas para Box
// Propiedades disponibles para binding:
// - centerX, centerY, centerZ (centros)
// - top, topZ (parte superior en Z)
// - bottom, bottomZ, baseZ (parte inferior en Z)
// - left (borde izquierdo en X)
// - right (borde derecho en X)
// - front (borde frontal en Y, menor Y)
// - back (borde trasero en Y, mayor Y)

Structure {
    id: "test_extended_bindings"
    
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
    
    // Caja central de referencia (base)
    Box {
        id: "base"
        x: 10
        y: 10
        baseZ: 0.1
        width: 4
        depth: 4
        height: 2
        texture: "wall.jpg"
    }
    
    // === Pruebas de coordenadas en Z ===
    
    // Caja encima usando top, rotada 45° posándose en un vértice
    // Usando la propiedad calculada automáticamente que considera la rotación
    Box {
        id: "on_top"
        x: base.centerX
        y: base.centerY
        baseZ: base.top         // Ahora necesitamos calcular para que on_top.lowestPoint = base.top
                                // Como lowestPoint calcula desde baseZ, esto es aproximado
                                // Mejor: usar un offset calculado
        width: 3
        depth: 3
        height: 1.5
        texture: "wall.jpg"
        rotY: 45
    }
    
    // Esfera en la cúspide
    Box {
        id: "sphere"
        x: on_top.centerX
        y: on_top.centerY
        baseZ: on_top.top
        width: 1
        depth: 1
        height: 1
        texture: "wall.jpg"
    }
    
    // === Pruebas de coordenadas en X (left/right) ===
    
    // Columna en el borde izquierdo de base
    Box {
        id: "left_column"
        x: base.left             // Borde izquierdo
        y: base.centerY
        baseZ: floor.top
        width: 0.5
        depth: 0.5
        height: 3
        texture: "wall.jpg"
    }
    
    // Columna en el borde derecho de base
    Box {
        id: "right_column"
        x: base.right            // Borde derecho
        y: base.centerY
        baseZ: floor.top
        width: 0.5
        depth: 0.5
        height: 3
        texture: "wall.jpg"
    }
    
    // === Pruebas de coordenadas en Y (front/back) ===
    
    // Columna en el frente de base
    Box {
        id: "front_column"
        x: base.centerX
        y: base.front            // Borde frontal (menor Y)
        baseZ: floor.top
        width: 0.5
        depth: 0.5
        height: 3
        texture: "wall.jpg"
    }
    
    // Columna en la parte trasera de base
    Box {
        id: "back_column"
        x: base.centerX
        y: base.back             // Borde trasero (mayor Y)
        baseZ: floor.top
        baseZ: floor.top
        width: 0.5
        depth: 0.5
        height: 3
        texture: "wall.jpg"
    }
    
    // === Pruebas de esquinas (combinando left/right con front/back) ===
    
    // Columna en esquina frontal-izquierda
    Box {
        id: "corner_front_left"
        x: base.left
        y: base.front
        baseZ: floor.top
        width: 0.4
        depth: 0.4
        height: 4
        texture: "wall.jpg"
    }
    
    // Columna en esquina frontal-derecha
    Box {
        id: "corner_front_right"
        x: base.right
        y: base.front
        baseZ: floor.top
        width: 0.4
        depth: 0.4
        height: 4
        texture: "wall.jpg"
    }
    
    // Columna en esquina trasera-izquierda
    Box {
        id: "corner_back_left"
        x: base.left
        y: base.back
        baseZ: floor.top
        width: 0.4
        depth: 0.4
        height: 4
        texture: "wall.jpg"
    }
    
    // Columna en esquina trasera-derecha
    Box {
        id: "corner_back_right"
        x: base.right
        y: base.back
        baseZ: floor.top
        width: 0.4
        depth: 0.4
        height: 4
        texture: "wall.jpg"
    }
    
    // === Viga horizontal conectando columnas ===
    
    // Viga frontal conectando las dos columnas frontales
    Box {
        id: "front_beam"
        x: base.centerX
        y: base.front
        baseZ: corner_front_left.top
        width: 4.4              // Ancho para cubrir de left a right
        depth: 0.3
        height: 0.3
        texture: "wall.jpg"
    }
    
    // Viga trasera
    Box {
        id: "back_beam"
        x: base.centerX
        y: base.back
        baseZ: corner_back_left.top
        width: 4.4
        depth: 0.3
        height: 0.3
        texture: "wall.jpg"
    }
    
    // Vigas laterales
    Box {
        id: "left_beam"
        x: base.left
        y: base.centerY
        baseZ: corner_front_left.top
        width: 0.3
        depth: 4.4              // Profundidad para cubrir de front a back
        height: 0.3
        texture: "wall.jpg"
    }
    
    Box {
        id: "right_beam"
        x: base.right
        y: base.centerY
        baseZ: corner_front_right.top
        width: 0.3
        depth: 4.4
        height: 0.3
        texture: "wall.jpg"
    }
    
    // === Techo sobre las vigas ===
    Box {
        id: "roof"
        x: base.centerX
        y: base.centerY
        baseZ: front_beam.top
        width: 4.5
        depth: 4.5
        height: 0.2
        texture: "wall.jpg"
    }
}
