// Test para verificar que los hijos de Box se dibujan correctamente
// NEW COORDINATE SYSTEM: X,Y = horizontal plane, Z = vertical (height)

Structure {
    id: "children_test"
    
    // Piso de referencia
    Box {
        x: 10
        y: 10
        baseZ: 0
        width: 20
        depth: 20
        height: 0.08
        texture: "wall.jpg"
    }
    
    // Box padre simple en el centro
    Box {
        x: 10
        y: 10
        baseZ: 0
        width: 2
        depth: 2
        height: 3
        texture: "wall.jpg"
        
        // Hijo 1: debería aparecer 1m arriba del padre
        Box {
            x: 0
            y: 0
            baseZ: 3.2
            width: 0.5
            depth: 0.5
            height: 0.5
            texture: "wall.jpg"
        }
        
        // Hijo 2: debería aparecer desplazado en X local
        Box {
            x: 1.5
            y: 0
            baseZ: 1.5
            width: 0.3
            depth: 0.3
            height: 0.3
            texture: "wall.jpg"
        }
        
        // Hijo 3: debería aparecer desplazado en Y local
        Box {
            x: 0
            y: 1.5
            baseZ: 1.5
            width: 0.3
            depth: 0.3
            height: 0.3
            texture: "wall.jpg"
        }
    }
    
    // Box padre rotado 90° en Z
    Box {
        x: 15
        y: 10
        baseZ: 0
        width: 2
        depth: 2
        height: 3
        rotZ: 90
        texture: "wall.jpg"
        
        // Hijo: debería rotar con el padre
        // x local debería convertirse en y global debido a rotZ=90
        Box {
            x: 1.5
            y: 0
            baseZ: 1.5
            width: 0.3
            depth: 0.3
            height: 0.3
            texture: "wall.jpg"
        }
    }
    
    // Box padre rotado 45° en Z
    Box {
        x: 5
        y: 10
        baseZ: 0
        width: 2
        depth: 2
        height: 3
        rotZ: 45
        texture: "wall.jpg"
        
        // Hijo: debería rotar 45° con el padre
        Box {
            x: 1.5
            y: 0
            baseZ: 1.5
            width: 0.3
            depth: 0.3
            height: 0.3
            texture: "wall.jpg"
        }
    }
}
