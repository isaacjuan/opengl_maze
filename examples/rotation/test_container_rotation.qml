// Ejemplo simple para confirmar rotación de hijos alrededor del origen del Container
// Este ejemplo crea una cruz simple y la rota para ver claramente el comportamiento

Structure {
    id: "rotation_test"
    
    // Piso de referencia
    Floor {
        z: 0
        thickness: 0.05
    }
    
    // ========== Ejemplo 1: SIN Container (referencia) ==========
    // Cruz en el plano XY sin rotación
    
    // Centro (columna corta en el origen)
    Column {
        x: 5
        y: 5
        baseZ: 0
        width: 0.4
        height: 0.5
        depth: 0.4
    }
    
    // Brazo derecho (+X)
    Beam {
        x: 7
        y: 5
        z: 0.25
        width: 3
        height: 0.3
        depth: 0.3
    }
    
    // Brazo arriba (+Y)
    Beam {
        x: 5
        y: 7
        z: 0.25
        width: 3
        height: 0.3
        depth: 0.3
        rotZ: 90
    }
    
    // ========== Ejemplo 2: CON Container rotado en Z (45°) ==========
    // Los hijos deben orbitar alrededor del punto (15, 5, 0) del Container
    
    Container {
        id: "rotated_cross_z"
        x: 15
        y: 5
        z: 0
        rotZ: 45  // Rotación en el plano horizontal
        
        // Centro (en 0,0,0 del Container = 15,5,0 global)
        Column {
            x: 0
            y: 0
            baseZ: 0
            width: 0.4
            height: 0.5
            depth: 0.4
        }
        
        // Brazo en +X local (debería aparecer diagonal debido a rotZ=45)
        Beam {
            x: 2
            y: 0
            z: 0.25
            width: 3
            height: 0.3
            depth: 0.3
        }
        
        // Brazo en +Y local (debería aparecer diagonal perpendicular)
        Beam {
            x: 0
            y: 2
            z: 0.25
            width: 3
            height: 0.3
            depth: 0.3
            rotZ: 90
        }
    }
    
    // ========== Ejemplo 3: CON Container rotado en Y (45°) ==========
    // Los hijos deben orbitar en el plano XZ
    
    Container {
        id: "rotated_cross_y"
        x: 5
        y: 15
        z: 0
        rotY: 45  // Rotación vertical
        
        // Centro
        Column {
            x: 0
            y: 0
            baseZ: 0
            width: 0.4
            height: 0.5
            depth: 0.4
        }
        
        // Brazo en +X local (debería levantar su punta en Z)
        Beam {
            x: 2
            y: 0
            z: 0.25
            width: 3
            height: 0.3
            depth: 0.3
        }
        
        // Brazo en +Y local (permanece en Y)
        Beam {
            x: 0
            y: 2
            z: 0.25
            width: 3
            height: 0.3
            depth: 0.3
            rotZ: 90
        }
        
        // Brazo en -X local (debería hundir su punta en Z)
        Beam {
            x: -2
            y: 0
            z: 0.25
            width: 3
            height: 0.3
            depth: 0.3
        }
    }
    
    // ========== Ejemplo 4: CON Container rotado en X (45°) ==========
    // Los hijos deben orbitar en el plano YZ
    
    Container {
        id: "rotated_cross_x"
        x: 15
        y: 15
        z: 0
        rotX: 45  // Rotación alrededor de X
        
        // Centro
        Column {
            x: 0
            y: 0
            baseZ: 0
            width: 0.4
            height: 0.5
            depth: 0.4
        }
        
        // Brazo en +Y local (debería levantar en Z)
        Beam {
            x: 0
            y: 2
            z: 0.25
            width: 3
            height: 0.3
            depth: 0.3
            rotZ: 90
        }
        
        // Brazo en -Y local (debería bajar en Z)
        Beam {
            x: 0
            y: -2
            z: 0.25
            width: 3
            height: 0.3
            depth: 0.3
            rotZ: 90
        }
        
        // Brazo en +X local (permanece horizontal)
        Beam {
            x: 2
            y: 0
            z: 0.25
            width: 3
            height: 0.3
            depth: 0.3
        }
    }
    
    // ========== Ejemplo 5: Rotación extrema (90° en Z) ==========
    // Para ver claramente que rota alrededor del origen del Container
    
    Container {
        id: "rotated_90deg"
        x: 10
        y: 10
        z: 3
        rotZ: 90  // 90 grados: +X local se convierte en +Y global
        
        // Columna en el origen del Container
        Column {
            x: 0
            y: 0
            baseZ: 0
            width: 0.5
            height: 2
            depth: 0.5
        }
        
        // Beam en +X local del Container (se convertirá en +Y global)
        Beam {
            x: 3
            y: 0
            z: 2
            width: 5
            height: 0.4
            depth: 0.4
        }
        
        // Beam en +Y local del Container (se convertirá en -X global)
        Beam {
            x: 0
            y: 3
            z: 2
            width: 5
            height: 0.4
            depth: 0.4
            rotZ: 90
        }
    }
}
