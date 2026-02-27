// Demostración de bounding boxes visibles
// Usa la propiedad showBoundingBox: true para visualizar el bounding box

Structure {
    id: "bbox_visible_demo"
    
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
    
    // === Ejemplo 1: Cubo sin rotación (NO muestra bounding box) ===
    Box {
        id: "cube_no_rot"
        x: 4
        y: 5
        baseZ: 0.1
        width: 2
        depth: 2
        height: 2
        texture: "wall.jpg"
        // showBoundingBox: true  // No se muestra porque no tiene rotación
    }
    
    // === Ejemplo 2: Cubo rotado 45° en Y ===
    Box {
        id: "cube_rot_y45"
        x: 8
        y: 5
        baseZ: 0.1
        width: 2
        depth: 2
        height: 2
        rotY: 45
        texture: "wall.jpg"
        showBoundingBox: true  // MUESTRA el bounding box
    }
    
    // === Ejemplo 3: Cubo rotado 45° en X ===
    Box {
        id: "cube_rot_x45"
        x: 12
        y: 5
        baseZ: 0.1
        width: 2
        depth: 2
        height: 2
        rotX: 45
        texture: "wall.jpg"
        showBoundingBox: true
    }
    
    // === Ejemplo 4: Cubo rotado 45° en Z ===
    Box {
        id: "cube_rot_z45"
        x: 16
        y: 5
        baseZ: 0.1
        width: 2
        depth: 2
        height: 2
        rotZ: 45
        texture: "wall.jpg"
        showBoundingBox: true
    }
    
    // === Ejemplo 5: Cubo de diamante (rotado en Y, posándose en un vértice) ===
    Box {
        id: "diamond"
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
    
    // === Ejemplo 6: Rotación combinada ===
    Box {
        id: "multi_rot"
        x: 10
        y: 15
        baseZ: 0.1
        width: 1.5
        depth: 1.5
        height: 1.5
        rotX: 30
        rotY: 45
        rotZ: 15
        texture: "wall.jpg"
        showBoundingBox: true
    }
    
    // === Ejemplo 7: Caja rectangular rotada ===
    Box {
        id: "rect_rot"
        x: 6
        y: 15
        baseZ: 0.1
        width: 3
        depth: 1
        height: 2
        rotY: 30
        texture: "wall.jpg"
        showBoundingBox: true
    }
    
    // === Ejemplo 8: Viga vertical rotada ===
    Box {
        id: "beam_rot"
        x: 14
        y: 15
        baseZ: 0.1
        width: 0.3
        depth: 0.3
        height: 3
        rotX: 20
        rotZ: 15
        texture: "wall.jpg"
        showBoundingBox: true
    }
}
