// Ejemplo con texturas - ACTUALIZADO A BOX
// NEW COORDINATE SYSTEM: X,Y = horizontal plane (floor), Z = vertical (height)
Structure {
    id: "warehouse_with_textures"
    
    Sun {
        year: 2025
        month: 3
        day: 20  // Equinoccio de marzo (primavera norte/otoño sur)
        hour: 12.0
        latitude: 0
        longitude: -78.5  // Quito, Ecuador
    }
    // Floor -> Box (piso grande y delgado)
    Box {
        x: 10
        y: 10
        baseZ: 0
        width: 20
        depth: 20
        height: 0.08
        texture: "wall.jpg"
    }
    
    // Grid de columnas (Column -> Box vertical)
    Grid {
        columns: 3
        rows: 3
        spacing: 8.0
        x: 4.0
        y: 4.0
        
        Box {
            width: 0.3
            depth: 0.3
            height: 3.0
            baseZ: 0
            texture: "wall.jpg"
        }
    }
    
    // Vigas superiores inclinadas (Beam -> Box)
    // Lado sur (y pequeña)
    Box {
        id: "beam_south_west"
        x: 4
        y: 7.6
        baseZ: 4.6
        width: 10.0
        depth: 0.2
        height: 0.3
        rotZ: 90
        rotY: -25
        texture: "wall.jpg"
    }
    Box {
        id: "beam_south_center"
        x: 12
        y: 7.6
        baseZ: 4.6
        width: 10.0
        depth: 0.2
        height: 0.3
        rotZ: 90
        rotY: -25
        texture: "wall.jpg"
    }
    Box {
        id: "beam_south_east"
        x: 20
        y: 7.6
        baseZ: 4.6
        width: 10.0
        depth: 0.2
        height: 0.3
        rotZ: 90
        rotY: -25
        texture: "wall.jpg"
    }
    
    // Lado norte (y grande)
    Box {
        id: "beam_north_east"
        x: 20
        y: 16.4
        baseZ: 4.6
        width: 10.0
        depth: 0.2
        height: 0.3
        rotZ: 270
        rotY: -25
        texture: "wall.jpg"
    }
    Box {
        id: "beam_north_center"
        x: 12
        y: 16.4
        baseZ: 4.6
        width: 10.0
        depth: 0.2
        height: 0.3
        rotZ: 270
        rotY: -25
        texture: "wall.jpg"
    }
    Box {
        id: "beam_north_west"
        x: 4
        y: 16.4
        baseZ: 4.6
        width: 10.0
        depth: 0.2
        height: 0.3
        rotZ: 270
        rotY: -25
        texture: "wall.jpg"
    }
    
    // Cercha 1 (Beam horizontal + Column hijos -> Box horizontal + Box hijos)
    Box {
        x: 4
        y: 12
        baseZ: 3.0
        width: 16.0
        depth: 0.2
        height: 0.3
        rotZ: 270
        texture: "wall.jpg"
        
        // Poste central vertical
        Box {
            x: 0
            y: 0
            baseZ: 0.15
            width: 0.2
            depth: 0.2
            height: 3.5
            texture: "wall.jpg"
        }
        
        // Diagonal izquierda
        Box {
            x: 1.3
            y: 0
            baseZ: -0.35
            width: 0.2
            depth: 0.2
            height: 3.5
            rotY: 45
            texture: "wall.jpg"
        }
        
        // Diagonal derecha
        Box {
            x: -1.3
            y: 0
            baseZ: -0.35
            width: 0.2
            depth: 0.2
            height: 3.5
            rotY: 45
            rotZ: 180
            texture: "wall.jpg"
        }
    }
    
    // Cercha 2
    Box {
        x: 12
        y: 12
        baseZ: 3.0
        width: 16.0
        depth: 0.2
        height: 0.3
        rotZ: 270
        texture: "wall.jpg"
        
        Box {
            x: 0
            y: 0
            baseZ: 0.15
            width: 0.2
            depth: 0.2
            height: 3.5
            texture: "wall.jpg"
        }
        
        Box {
            x: 1.3
            y: 0
            baseZ: -0.35
            width: 0.2
            depth: 0.2
            height: 3.5
            rotY: 45
            texture: "wall.jpg"
        }
        
        Box {
            x: -1.3
            y: 0
            baseZ: -0.35
            width: 0.2
            depth: 0.2
            height: 3.5
            rotY: 45
            rotZ: 180
            texture: "wall.jpg"
        }
    }
    
    // Cercha 3
    Box {
        x: 20
        y: 12
        baseZ: 3.0
        width: 16.0
        depth: 0.2
        height: 0.3
        rotZ: 270
        texture: "wall.jpg"
        
        Box {
            x: 0
            y: 0
            baseZ: 0.15
            width: 0.2
            depth: 0.2
            height: 3.5
            texture: "wall.jpg"
        }
        
        Box {
            x: 1.3
            y: 0
            baseZ: -0.35
            width: 0.2
            depth: 0.2
            height: 3.5
            rotY: 45
            texture: "wall.jpg"
        }
        
        Box {
            x: -1.3
            y: 0
            baseZ: -0.35
            width: 0.2
            depth: 0.2
            height: 3.5
            rotY: 45
            rotZ: 180
            texture: "wall.jpg"
        }
    }
    
    // Container 1: Grid de rafters inclinados (lado sur, apoya en beam_south_center)
    // Se posiciona ligeramente al sur del centro para apoyarse en la viga sur
    Container {
        id: "rafters_grid_1"
        x: beam_south_center.centerX   // Centrado en X con la viga central sur
        y: 11.8                         // Ligeramente al sur del centro
        z: 6.95                         // Altura en el centro de las vigas inclinadas
        rotY: 25                        // Misma inclinación que las vigas (pero positiva)
        rotZ: 270                       // Perpendicular a las vigas sur
        
        Grid {
            rows: 1
            columns: 9
            spacing: 1.2
            x: 0
            y: 0
            
            Box {
                baseZ: 0
                width: 0.08
                depth: 18
                height: 0.15
                texture: "wall.jpg"
            }
        }
    }
    
    // Container 2: Grid de rafters inclinados opuestos (lado norte, apoya en beam_north_center)
    // Se posiciona ligeramente al norte del centro para apoyarse en la viga norte
    Container {
        id: "rafters_grid_2"
        x: beam_north_center.centerX   // Centrado en X con la viga central norte
        y: 12.2                         // Ligeramente al norte del centro
        z: 6.95                         // Altura en el centro de las vigas inclinadas
        rotY: 25                        // Misma inclinación que las vigas (pero positiva)
        rotZ: 90                        // Perpendicular a las vigas norte
        
        Grid {
            rows: 1
            columns: 9
            spacing: 1.2
            x: 0
            y: 0
            
            Box {
                baseZ: 0
                width: 0.08
                depth: 18
                height: 0.15
                texture: "wall.jpg"
            }
        }
    }
}
