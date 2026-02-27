// Ejemplo de Grid conteniendo un Repeater
// NEW COORDINATE SYSTEM: X,Y = horizontal plane (floor), Z = vertical (height)
Structure {
    id: "grid_with_repeater"
    
    Floor {
        z: 0  // Floor height (vertical position)
        thickness: 0.05
    }
    
    // Grid de 3x3, pero en cada posición colocamos múltiples elementos
    Grid {
        columns: 3
        rows: 3
        spacing: 6.0
        x: 4.0   // Horizontal position 1
        y: 4.0   // Horizontal position 2 (was "z" before)
        
        // En cada celda del grid, colocar una columna
        Column {
            width: 0.35
            depth: 0.35
            height: 2.8
            baseZ: 0  // Base height (was "baseY" before)
        }
    }
    
    // Viga central horizontal
    Beam {
        x: 10      // Horizontal X
        y: 10      // Horizontal Y (was "z" before)
        z: 2.8     // Vertical height (was "y" before)
        width: 12
        height: 0.2
        depth: 0.15
    }
}
