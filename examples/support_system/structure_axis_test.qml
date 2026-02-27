Structure {
    id: "axis_test"
    
    Sun {
        year: 2025
        month: 6
        day: 21
        hour: 12.0
        latitude: 40.4
        longitude: -3.7
    }
    
    // Piso base grande en el origen
    Box {
        x: 0
        y: 0
        baseZ: 0
        width: 20
        depth: 20
        height: 0.1
        texture: "wall.jpg"
    }
    
    // Cubo de referencia en (5, 5, 0)
    Box {
        x: 5
        y: 5
        baseZ: 0
        width: 1
        depth: 1
        height: 2
        texture: "wall.jpg"
    }
}
