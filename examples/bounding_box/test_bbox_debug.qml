// Test SUPER simple con un solo cubo para debug
Structure {
    id: "test_debug"
    
    Sun {
        year: 2025
        month: 6
        day: 21
        hour: 14.0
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
    
    // UN SOLO cubo rotado 45° en Y - para ver claramente el AABB
    Box {
        id: "cube"
        x: 10
        y: 10
        baseZ: 0.1
        width: 2
        depth: 2
        height: 2
        rotY: 45
        texture: "wall.jpg"
        showBoundingBox: true
    }
}
