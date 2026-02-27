Structure {
    id: "test_simple"
    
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
        x: 5
        y: 5
        baseZ: 0
        width: 10
        depth: 10
        height: 0.1
        texture: "wall.jpg"
    }
    
    // === TEST 1: Cubo sin rotación (1x1x1) ===
    // boundWidth, boundDepth, boundHeight deberían ser 1.0
    Box {
        id: "cube_no_rot"
        x: 2
        y: 2
        baseZ: 0.1
        width: 1
        depth: 1
        height: 1
        texture: "wall.jpg"
    }
    
    // === TEST 2: Cubo rotado 45° en Y (1x1x1) ===
    // boundWidth y boundDepth deberían ser sqrt(2) ≈ 1.414
    // boundHeight debería seguir siendo 1.0
    Box {
        id: "cube_rot_y45"
        x: 4
        y: 2
        baseZ: 0.1
        width: 1
        depth: 1
        height: 1
        rotY: 45
        texture: "wall.jpg"
    }
    
    // Visualizar el bounding box con wireframe
    // Arista inferior frontal
    Box {
        x: cube_rot_y45.centerX
        y: cube_rot_y45.boundFront
        baseZ: cube_rot_y45.lowestPoint
        width: cube_rot_y45.boundWidth
        depth: 0.02
        height: 0.02
        texture: "wall.jpg"
    }
    
    // Arista inferior trasera
    Box {
        x: cube_rot_y45.centerX
        y: cube_rot_y45.boundBack
        baseZ: cube_rot_y45.lowestPoint
        width: cube_rot_y45.boundWidth
        depth: 0.02
        height: 0.02
        texture: "wall.jpg"
    }
    
    // Arista inferior izquierda
    Box {
        x: cube_rot_y45.boundLeft
        y: cube_rot_y45.centerY
        baseZ: cube_rot_y45.lowestPoint
        width: 0.02
        depth: cube_rot_y45.boundDepth
        height: 0.02
        texture: "wall.jpg"
    }
    
    // Arista inferior derecha
    Box {
        x: cube_rot_y45.boundRight
        y: cube_rot_y45.centerY
        baseZ: cube_rot_y45.lowestPoint
        width: 0.02
        depth: cube_rot_y45.boundDepth
        height: 0.02
        texture: "wall.jpg"
    }
    
    // === TEST 3: Cubo rotado 45° en X (1x1x1) ===
    // boundDepth y boundHeight deberían ser sqrt(2) ≈ 1.414
    // boundWidth debería seguir siendo 1.0
    Box {
        id: "cube_rot_x45"
        x: 6
        y: 2
        baseZ: 0.1
        width: 1
        depth: 1
        height: 1
        rotX: 45
        texture: "wall.jpg"
    }
    
    // === TEST 4: Cubo rotado 45° en Z (1x1x1) ===
    // boundWidth y boundHeight deberían ser sqrt(2) ≈ 1.414
    // boundDepth debería seguir siendo 1.0
    Box {
        id: "cube_rot_z45"
        x: 8
        y: 2
        baseZ: 0.1
        width: 1
        depth: 1
        height: 1
        rotZ: 45
        texture: "wall.jpg"
    }
    
    // === TEST 5: Cubo rotado 45° en Y (altura mayor) ===
    // Esto es para probar el caso de diamante (cubo de punta)
    Box {
        id: "diamond"
        x: 5
        y: 5
        baseZ: 0.1
        width: 2
        depth: 2
        height: 2
        rotY: 45
        texture: "wall.jpg"
    }
    
    // Plataforma debajo del diamante para que se vea el bounding box
    Box {
        x: diamond.centerX
        y: diamond.centerY
        baseZ: 0.05
        width: diamond.boundWidth
        depth: diamond.boundDepth
        height: 0.05
        texture: "wall.jpg"
        alpha: 0.5
    }
}
