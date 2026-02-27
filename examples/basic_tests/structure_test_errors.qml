// Test de manejo de errores de sintaxis
Structure {
    id: "test_errors"
    
    Sun {
        year: 2025
        month: 3
        day: 20
        hour: 12.0
        latitude: 0
        longitude: -78.5
    }
    
    // Este box tiene una llave sin cerrar - ERROR INTENCIONAL
    Box {
        id: "floor"
        x: 10
        y: 10
        baseZ: 0
        width: 20
        depth: 20
        height: 0.1
    }
    
    // Este box está bien
    Box {
        id: "box1"
        x: 10
        y: 10
        baseZ: 0.1
        width: 2
        depth: 2
        height: 1.5
    }
    
    // Este box tiene un string sin cerrar - ERROR INTENCIONAL (comentado)
    // Box {
    //     id: "box2
    //     x: 10
    // }
    
    // Este box tiene un array sin cerrar - ERROR INTENCIONAL (comentado)
    // Box {
    //     id: "box3"
    //     color: [1.0, 0.5, 0.0
    //     x: 15
    // }
    
    // Este box está bien
    Box {
        id: "box4"
        x: 15
        y: 10
        baseZ: 0.1
        width: 1
        depth: 1
        height: 2
    }
}
