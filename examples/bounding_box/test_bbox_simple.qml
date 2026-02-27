// Test simple de bounding box
// Este archivo prueba la visualización del bounding box con showBoundingBox: true

Structure {
    id: "test_bbox_simple"
    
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
    
    // Cubo rotado 45° en Y - CON bounding box visible
    Box {
        id: "cube_rotY"
        x: 8
        y: 8
        baseZ: 0.1
        width: 2
        depth: 2
        height: 2
        rotY: 45
        texture: "wall.jpg"
        showBoundingBox: true  // ← Esto activa el bounding box
    }
    
    // Cubo rotado 30° en X - CON bounding box visible
    Box {
        id: "cube_rotX"
        x: 12
        y: 8
        baseZ: 0.1
        width: 2
        depth: 2
        height: 2
        rotX: 30
        texture: "wall.jpg"
        showBoundingBox: true
    }
    
    // Cubo rotado en X e Y - CON bounding box visible
    Box {
        id: "cube_rotXY"
        x: 10
        y: 12
        baseZ: 0.1
        width: 2
        depth: 2
        height: 2
        rotX: 30
        rotY: 45
        texture: "wall.jpg"
        showBoundingBox: true
    }
}
