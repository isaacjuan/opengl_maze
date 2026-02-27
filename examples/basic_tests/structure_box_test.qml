// Test: Consolidación a Box (usar Box en lugar de Floor/Column/Beam)
// NEW COORDINATE SYSTEM: X,Y = horizontal plane (floor), Z = vertical (height)

Structure {
    id: "box_test"
    
    // Box como Floor (grande y horizontal)
    Box {
        x: 10
        y: 10
        z: 0
        width: 22
        depth: 22
        height: 0.05
    }
    
    // Box como Column (vertical)
    Box {
        x: 5
        y: 5
        baseZ: 0
        width: 0.3
        depth: 0.3
        height: 2.5
    }
    
    // Box como Beam (horizontal elevado)
    Box {
        x: 10
        y: 10
        z: 2.5
        width: 10
        depth: 0.2
        height: 0.3
    }
    
    // Box rotado
    Box {
        x: 15
        y: 15
        z: 1.5
        width: 2
        depth: 0.5
        height: 0.5
        rotZ: 45
    }
    
    // Compatibilidad: los nombres legacy existían antes; aquí usamos Box para mayor claridad
    Box {
        x: 18
        y: 5
        baseZ: 0
        width: 0.4
        height: 3
        depth: 0.4
    }
    
    Box {
        x: 5
        y: 18
        z: 1
        width: 3
        height: 0.2
        depth: 0.3
    }
}
