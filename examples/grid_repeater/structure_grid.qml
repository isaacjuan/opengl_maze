// Ejemplo de uso de Grid con columnas
// NEW COORDINATE SYSTEM: X,Y = horizontal plane (floor), Z = vertical (height)
Structure {
    id: "warehouse_with_grid"
    
    Floor {
        z: 0  // Floor height (vertical position)
        thickness: 0.05
    }
    
    // Grid de 5x5 columnas con spacing de 4 metros
    Grid {
        columns: 5
        rows: 5
        spacing: 4.0
        x: 2.0   // Horizontal position 1
        y: 2.0   // Horizontal position 2 (was "z" before)
        
        Column {
            width: 0.3
            depth: 0.3
            height: 2.5
            baseZ: 0  // Base height (was "baseY" before)
        }
    }
    
    // Beam horizontal superior
    Beam {
        x: 10      // Horizontal X
        y: 10      // Horizontal Y (was "z" before)
        z: 2.5     // Vertical height (was "y" before)
        width: 18
        height: 0.2
        depth: 0.1
    }
}
