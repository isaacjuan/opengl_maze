Structure {
    id: "rotation_test"
    
    Floor {
        thickness: 0.05
        z: 0
    }
    
    // Columna sin rotación (referencia)
    Column {
        x: 4
        y: 4
        width: 0.4
        depth: 0.4
        height: 3
        baseZ: 0
    }
    
    // Columna rotada 15° en eje X
    Column {
        x: 8
        y: 4
        width: 0.4
        depth: 0.4
        height: 3
        baseZ: 0
        rotX: 15
    }
    
    // Columna rotada 30° en eje Y
    Column {
        x: 12
        y: 4
        width: 0.4
        depth: 0.4
        height: 3
        baseZ: 0
        rotY: 30
    }
    
    // Columna rotada 45° en eje Z
    Column {
        x: 16
        y: 4
        width: 0.4
        depth: 0.4
        height: 3
        baseZ: 0
        rotZ: 45
    }
    
    // Viga sin rotación
    Beam {
        x: 10
        y: 10
        z: 3.5
        width: 8
        height: 0.3
        depth: 0.3
    }
    
    // Viga rotada 20° en eje Y (giro horizontal)
    Beam {
        x: 10
        y: 14
        z: 3.5
        width: 8
        height: 0.3
        depth: 0.3
        rotY: 20
    }
    
    // Viga rotada 90° en eje Z (vertical)
    Beam {
        x: 4
        y: 14
        z: 1.5
        width: 3
        height: 0.2
        depth: 0.2
        rotZ: 90
    }
    
    // Viga con rotación combinada
    Beam {
        x: 16
        y: 14
        z: 2
        width: 4
        height: 0.3
        depth: 0.3
        rotX: 30
        rotY: 20
        rotZ: 10
    }
}
