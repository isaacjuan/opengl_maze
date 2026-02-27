// Ejemplo avanzado: Grid con Repeater para crear una estructura compleja
// NEW COORDINATE SYSTEM: X,Y = horizontal plane (floor), Z = vertical (height)
Structure {
    id: "advanced_warehouse"
    
    Floor {
        z: 0  // Floor height (vertical position)
        thickness: 0.08
    }
    
    // Grid de 4x4 columnas en las esquinas y bordes
    Grid {
        columns: 4
        rows: 4
        spacing: 4.8
        x: 1.0   // Horizontal position 1
        y: 1.0   // Horizontal position 2 (was "z" before)
        
        Column {
            width: 0.25
            depth: 0.25
            height: 3.0
            baseZ: 0  // Base height (was "baseY" before)
        }
    }
    
    // Vigas perimetrales conectando columnas (4 lados)
    // Lado norte
    Beam {
        x: 10      // Horizontal X
        y: 1.0     // Horizontal Y (was "z" before)
        z: 3.12     // Vertical height (was "y" before)
        width: 18
        height: 0.25
        depth: 0.15
    }
    
    // Lado sur
    Beam {
        x: 10      // Horizontal X
        y: 19.0    // Horizontal Y (was "z" before)
        z: 3.12   // Vertical height (was "y" before)
        width: 18
        height: 0.25
        depth: 0.15
    }
    
    // Lado oeste (rotación simulada con dimensiones invertidas)
    Beam {
        x: 1.0     // Horizontal X
        y: 10      // Horizontal Y (was "z" before)
        z: 3.12     // Vertical height (was "y" before)
        width: 0.15
        height: 0.25
        depth: 18
    }
    
    // Lado este
    Beam {
        x: 19.0    // Horizontal X
        y: 10      // Horizontal Y (was "z" before)
        z: 3.12     // Vertical height (was "y" before)
        width: 0.15
        height: 0.25
        depth: 18
    }

    // Ejemplo con Grid dentro de Container
    Container {
        id: "grid_container"
        x: 12
        y: 15
        z: 0
        rotZ: 20
        
        Grid {
            rows: 2
            columns: 2
            spacing: 3
            x: 0
            y: 0
            
            Column {
                baseZ: 0
                width: 0.3
                depth: 0.3
                height: 3.5
            }
        }
        
        // Vigas conectoras en el sistema rotado
        Beam {
            x: 1.5
            y: 0
            z: 3.5
            width: 3.6
            height: 0.3
            depth: 0.3
        }
        
        Beam {
            x: 0
            y: 1.5
            z: 3.5
            width: 3.6
            height: 0.3
            depth: 0.3
            rotZ: 90
        }
    }
}
