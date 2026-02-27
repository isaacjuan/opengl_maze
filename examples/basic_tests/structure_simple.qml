// Estructura simple de prueba
// NEW COORDINATE SYSTEM: X,Y = horizontal plane (floor), Z = vertical (height)
Structure {
    id: "test_warehouse"
    
    Floor {
        z: 0  // Floor height (vertical position)
        thickness: 0.05
    }
    
    Column {
        x: 5       // Horizontal X
        y: 5       // Horizontal Y (was "z" before)
        width: 0.3
        depth: 0.3
        height: 2.0
        baseZ: 0   // Base height (was "baseY" before)
    }
    
    Column {
        x: 15      // Horizontal X
        y: 5       // Horizontal Y (was "z" before)
        width: 0.3
        depth: 0.3
        height: 2.0
        baseZ: 0   // Base height (was "baseY" before)
    }
    
    Column {
        x: 5       // Horizontal X
        y: 15      // Horizontal Y (was "z" before)
        width: 0.3
        depth: 0.3
        height: 2.0
        baseZ: 0   // Base height (was "baseY" before)
    }
    
    Column {
        x: 15      // Horizontal X
        y: 15      // Horizontal Y (was "z" before)
        width: 0.3
        depth: 0.3
        height: 2.0
        baseZ: 0   // Base height (was "baseY" before)
    }
    
    Beam {
        x: 10      // Horizontal X
        y: 10      // Horizontal Y (was "z" before)
        z: 2.5     // Vertical height (was "y" before)
        width: 12
        height: 0.2
        depth: 0.1
    }
}
