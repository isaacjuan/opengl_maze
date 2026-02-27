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
    
    // Columnas individuales (3x3 grid manual con IDs)
    // Fila sur (y=4)
    Box {
        id: "col_sw"
        x: 4
        y: 4
        baseZ: 0
        width: 0.3
        depth: 0.3
        height: 3.0
        texture: "wall.jpg"
    }
    Box {
        id: "col_s"
        x: 12
        y: 4
        baseZ: 0
        width: 0.3
        depth: 0.3
        height: 3.0
        texture: "wall.jpg"
    }
    Box {
        id: "col_se"
        x: 20
        y: 4
        baseZ: 0
        width: 0.3
        depth: 0.3
        height: 3.0
        texture: "wall.jpg"
    }
    
    // Fila central (y=12)
    Box {
        id: "col_w"
        x: 4
        y: 12
        baseZ: 0
        width: 0.3
        depth: 0.3
        height: 3.0
        texture: "wall.jpg"
    }
    Box {
        id: "col_center"
        x: 12
        y: 12
        baseZ: 0
        width: 0.3
        depth: 0.3
        height: 3.0
        texture: "wall.jpg"
    }
    Box {
        id: "col_e"
        x: 20
        y: 12
        baseZ: 0
        width: 0.3
        depth: 0.3
        height: 3.0
        texture: "wall.jpg"
    }
    
    // Fila norte (y=20)
    Box {
        id: "col_nw"
        x: 4
        y: 20
        baseZ: 0
        width: 0.3
        depth: 0.3
        height: 3.0
        texture: "wall.jpg"
    }
    Box {
        id: "col_n"
        x: 12
        y: 20
        baseZ: 0
        width: 0.3
        depth: 0.3
        height: 3.0
        texture: "wall.jpg"
    }
    Box {
        id: "col_ne"
        x: 20
        y: 20
        baseZ: 0
        width: 0.3
        depth: 0.3
        height: 3.0
        texture: "wall.jpg"
    }
    
    // Vigas superiores inclinadas (Beam -> Box)
    // Estas vigas se apoyan en las columnas y forman la estructura del techo a dos aguas
    // Lado sur (vigas que van de sur hacia norte, subiendo)
    Box {
        id: "beam_south_west"
        x: col_sw.centerX
        y: 8.0                  // Entre col_sw (y=4) y col_w (y=12): punto medio aprox
        baseZ: col_sw.topZ      // Apoya en la parte superior de la columna suroeste
        width: 10.0
        depth: 0.2
        height: 0.3
        rotZ: 90                // Orientada norte-sur
        rotY: -25               // Inclinada 25° hacia arriba
        texture: "wall.jpg"
    }
    Box {
        id: "beam_south_center"
        x: col_s.centerX
        y: 8.0
        baseZ: col_s.topZ       // Apoya en la columna sur central
        width: 10.0
        depth: 0.2
        height: 0.3
        rotZ: 90
        rotY: -25
        texture: "wall.jpg"
    }
    Box {
        id: "beam_south_east"
        x: col_se.centerX
        y: 8.0
        baseZ: col_se.topZ      // Apoya en la columna sureste
        width: 10.0
        depth: 0.2
        height: 0.3
        rotZ: 90
        rotY: -25
        texture: "wall.jpg"
    }
    
    // Lado norte (vigas que van de norte hacia sur, subiendo)
    Box {
        id: "beam_north_east"
        x: col_ne.centerX
        y: 16.0                 // Entre col_e (y=12) y col_ne (y=20)
        baseZ: col_ne.topZ      // Apoya en la columna noreste
        width: 10.0
        depth: 0.2
        height: 0.3
        rotZ: 270               // Orientada sur-norte (opuesta)
        rotY: -25
        texture: "wall.jpg"
    }
    Box {
        id: "beam_north_center"
        x: col_n.centerX
        y: 16.0
        baseZ: col_n.topZ       // Apoya en la columna norte central
        width: 10.0
        depth: 0.2
        height: 0.3
        rotZ: 270
        rotY: -25
        texture: "wall.jpg"
    }
    Box {
        id: "beam_north_west"
        x: col_nw.centerX
        y: 16.0
        baseZ: col_nw.topZ      // Apoya en la columna noroeste
        width: 10.0
        depth: 0.2
        height: 0.3
        rotZ: 270
        rotY: -25
        texture: "wall.jpg"
    }
    
    // Cercha 1 (oeste) - viga horizontal con poste y diagonales
    Box {
        id: "truss_west"
        x: col_w.centerX        // Alineada con la columna oeste
        y: col_w.centerY        // Centro en Y (debería ser y=12)
        baseZ: col_w.topZ      // Apoya en la parte superior de la columna
        width: 16.0             // Abarca de sur (y=4) a norte (y=20)
        depth: 0.2
        height: 0.3
        rotZ: 270               // Orientada norte-sur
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
    
    // Cercha 2 (central)
    Box {
        id: "truss_center"
        x: col_center.centerX
        y: col_center.centerY
        baseZ: col_center.topZ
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
    
    // Cercha 3 (este)
    Box {
        id: "truss_east"
        x: col_e.centerX
        y: col_e.centerY
        baseZ: col_e.topZ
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
    
    // Container 1: Grid de rafters inclinados (lado sur -> norte)
    // Los rafters van perpendiculares a las vigas sur, apoyándose en ellas
    // Centrado entre las vigas sur (y=7.6) y norte (y=16.4): y_centro = 12.0
    // Altura calculada: las vigas suben con sin(25°) ≈ 0.4226
    // En el centro (y=12, que está 4.4 unidades arriba de y=7.6):
    // z = baseZ + 4.4 * sin(25°) = 4.6 + 4.4 * 0.4226 ≈ 6.46
    // Pero el cumbrero (punto más alto) está a: 4.6 + 5 * 0.4226 ≈ 6.71
    Container {
        id: "rafters_grid_1"
        x: beam_south_center.centerX   // Centrado con las vigas en X
        y: 12.0                         // Centro exacto entre vigas sur y norte
        z: 6.71                         // Altura del cumbrero (punto más alto)
        rotY: 25                        // Inclinación de los rafters (bajan hacia el oeste)
        rotZ: 270                       // Perpendiculares a las vigas (van de sur a norte)
        
        Grid {
            rows: 1
            columns: 9
            spacing: 1.2
            x: 0
            y: 0
            
            Box {
                baseZ: 0
                width: 0.08
                depth: 18        // Longitud: cubren desde y=4 hasta y=20 aprox
                height: 0.15
                texture: "wall.jpg"
            }
        }
    }
    
    // Container 2: Grid de rafters inclinados opuestos (lado opuesto del techo)
    // Estos rafters van en la dirección opuesta, bajando hacia el este
    Container {
        id: "rafters_grid_2"
        x: beam_north_center.centerX   // Centrado con las vigas en X
        y: 12.0                         // Centro exacto entre vigas sur y norte
        z: 6.71                         // Altura del cumbrero (punto más alto)
        rotY: 25                        // Inclinación de los rafters (bajan hacia el este)
        rotZ: 90                        // Perpendiculares a las vigas (van de norte a sur)
        
        Grid {
            rows: 1
            columns: 9
            spacing: 1.2
            x: 0
            y: 0
            
            Box {
                baseZ: 0
                width: 0.08
                depth: 18        // Longitud: cubren desde y=4 hasta y=20 aprox
                height: 0.15
                texture: "wall.jpg"
            }
        }
    }
}
