Structure {
    id: "bbox_comparison"
    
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
    
    // Cubo rotado 45 grados en Y
    Box {
        id: "cube_rotated"
        x: 10
        y: 10
        baseZ: 0.1
        width: 2
        depth: 2
        height: 2
        rotY: 45
        texture: "wall.jpg"
    }
    
    // Visualizar el bounding box exacto (usando los nuevos cálculos)
    // Base del bounding box
    Box {
        x: cube_rotated.centerX
        y: cube_rotated.centerY
        baseZ: cube_rotated.lowestPoint
        width: cube_rotated.boundWidth
        depth: cube_rotated.boundDepth
        height: 0.01
        texture: "wall.jpg"
        alpha: 0.3
    }
    
    // Techo del bounding box
    Box {
        x: cube_rotated.centerX
        y: cube_rotated.centerY
        baseZ: cube_rotated.highestPoint - 0.01
        width: cube_rotated.boundWidth
        depth: cube_rotated.boundDepth
        height: 0.01
        texture: "wall.jpg"
        alpha: 0.3
    }
    
    // Aristas verticales (esquinas)
    Box {
        x: cube_rotated.boundLeft
        y: cube_rotated.boundFront
        baseZ: cube_rotated.lowestPoint
        width: 0.02
        depth: 0.02
        height: cube_rotated.boundHeight
        texture: "wall.jpg"
    }
    
    Box {
        x: cube_rotated.boundRight
        y: cube_rotated.boundFront
        baseZ: cube_rotated.lowestPoint
        width: 0.02
        depth: 0.02
        height: cube_rotated.boundHeight
        texture: "wall.jpg"
    }
    
    Box {
        x: cube_rotated.boundLeft
        y: cube_rotated.boundBack
        baseZ: cube_rotated.lowestPoint
        width: 0.02
        depth: 0.02
        height: cube_rotated.boundHeight
        texture: "wall.jpg"
    }
    
    Box {
        x: cube_rotated.boundRight
        y: cube_rotated.boundBack
        baseZ: cube_rotated.lowestPoint
        width: 0.02
        depth: 0.02
        height: cube_rotated.boundHeight
        texture: "wall.jpg"
    }
    
    // Segundo ejemplo: cubo rotado 45 grados en X
    Box {
        id: "cube_rot_x"
        x: 6
        y: 10
        baseZ: 0.1
        width: 1.5
        depth: 1.5
        height: 1.5
        rotX: 45
        texture: "wall.jpg"
    }
    
    // Bounding box del segundo cubo
    Box {
        x: cube_rot_x.centerX
        y: cube_rot_x.centerY
        baseZ: cube_rot_x.lowestPoint
        width: cube_rot_x.boundWidth
        depth: cube_rot_x.boundDepth
        height: 0.01
        texture: "wall.jpg"
        alpha: 0.3
    }
    
    Box {
        x: cube_rot_x.centerX
        y: cube_rot_x.centerY
        baseZ: cube_rot_x.highestPoint - 0.01
        width: cube_rot_x.boundWidth
        depth: cube_rot_x.boundDepth
        height: 0.01
        texture: "wall.jpg"
        alpha: 0.3
    }
    
    // Tercer ejemplo: cubo con rotación combinada
    Box {
        id: "cube_multi_rot"
        x: 14
        y: 10
        baseZ: 0.1
        width: 1.5
        depth: 1.5
        height: 1.5
        rotX: 30
        rotY: 45
        rotZ: 15
        texture: "wall.jpg"
    }
    
    // Bounding box del tercer cubo
    Box {
        x: cube_multi_rot.centerX
        y: cube_multi_rot.centerY
        baseZ: cube_multi_rot.lowestPoint
        width: cube_multi_rot.boundWidth
        depth: cube_multi_rot.boundDepth
        height: 0.01
        texture: "wall.jpg"
        alpha: 0.3
    }
    
    Box {
        x: cube_multi_rot.centerX
        y: cube_multi_rot.centerY
        baseZ: cube_multi_rot.highestPoint - 0.01
        width: cube_multi_rot.boundWidth
        depth: cube_multi_rot.boundDepth
        height: 0.01
        texture: "wall.jpg"
        alpha: 0.3
    }
}
