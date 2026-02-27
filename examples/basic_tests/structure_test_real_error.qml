// Test con error de sintaxis real
Structure {
    id: "test_with_error"
    
    Sun {
        year: 2025
        month: 3
        day: 20
        hour: 12.0
        latitude: 0
        longitude: -78.5
    }
    
    // Este box está bien
    Box {
        id: "floor"
        x: 10
        y: 10
        baseZ: 0
        width: 20
        depth: 20
        height: 0.1
    }
    
    // Este box tiene un string sin cerrar - ERROR REAL
    Box {
        id: "bad_box
        x: 10
        y: 10
    }
    
    // Este box está bien (debería seguir parseándose)
    Box {
        id: "box1"
        x: 15
        y: 10
        baseZ: 0.1
        width: 2
        depth: 2
        height: 1.5
    }
}
