// Test de Bindings - Cajas apiladas automáticamente
Structure {
    id: "bindings_test"
    
    Sun {
        year: 2025
        month: 3
        day: 20
        hour: 14.0
        latitude: 0
        longitude: -78.5
    }
    
    // Piso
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
    
    // Caja base
    Box {
        id: "box1"
        x: 10
        y: 10
        baseZ: 0.1
        width: 2
        depth: 2
        height: 1.5
        texture: "wall.jpg"
    }
    
    // Caja encima de box1 (usa binding)
    Box {
        id: "box2"
        x: box1.x          // Mismo X que box1
        y: box1.y          // Mismo Y que box1
        baseZ: 1.6         // 0.1 (base de box1) + 1.5 (altura de box1)
        width: 1.5
        depth: 1.5
        height: 1.2
        texture: "wall.jpg"
    }
    
    // Caja encima de box2 (usa binding)
    Box {
        id: "box3"
        x: box2.x          // Mismo X que box2
        y: box2.y          // Mismo Y que box2
        baseZ: 2.8         // 1.6 (base de box2) + 1.2 (altura de box2)
        width: 1.0
        depth: 1.0
        height: 0.8
        texture: "wall.jpg"
    }
    
    // Torre paralela - referencia la primera torre
    Box {
        id: "box4"
        x: 15              // 5 unidades a la derecha
        y: box1.centerY    // Centro Y de box1 (equivalente a box1.y)
        baseZ: 0.1
        width: box1.width  // Mismo ancho que box1
        depth: box1.depth  // Misma profundidad que box1
        height: 2.0
        texture: "wall.jpg"
    }
    
    // Techo encima de box4 usando topZ
    Box {
        id: "box5"
        x: box4.centerX    // Centro X de box4
        y: box4.centerY    // Centro Y de box4
        baseZ: box4.topZ   // Parte superior de box4
        width: 2.5
        depth: 2.5
        height: 0.2
        texture: "wall.jpg"
    }
    
    // Columna pequeña en el centro del piso
    Box {
        id: "column1"
        x: floor.centerX   // Centro del piso
        y: floor.centerY   // Centro del piso
        baseZ: floor.topZ  // Encima del piso
        width: 0.3
        depth: 0.3
        height: 0.5
        texture: "wall.jpg"
    }
    
    // Esfera decorativa encima de la columna
    Box {
        id: "sphere"
        x: column1.centerX
        y: column1.centerY
        baseZ: column1.topZ
        width: 0.5
        depth: 0.5
        height: 0.5
        texture: "wall.jpg"
    }
}
