// Demostración completa del sistema de Bindings
// Muestra: centerX, centerY, topZ, bottomZ y posicionamiento automático
Structure {
    id: "bindings_demo"
    
    Sun {
        year: 2025
        month: 6
        day: 21  // Solsticio de verano
        hour: 15.0
        latitude: 0
        longitude: -78.5
    }
    
    // ===== PISO BASE =====
    Box {
        id: "floor"
        x: 12
        y: 12
        baseZ: 0
        width: 24
        depth: 24
        height: 0.15
        texture: "wall.jpg"
    }
    
    // ===== TORRE CENTRAL =====
    // Base de la torre
    Box {
        id: "tower_base"
        x: floor.centerX      // Centro del piso
        y: floor.centerY      // Centro del piso
        baseZ: floor.topZ     // Encima del piso
        width: 3
        depth: 3
        height: 2
        texture: "wall.jpg"
    }
    
    // Segundo nivel de la torre
    Box {
        id: "tower_mid"
        x: tower_base.centerX
        y: tower_base.centerY
        baseZ: tower_base.topZ
        width: 2.5
        depth: 2.5
        height: 1.8
        texture: "wall.jpg"
    }
    
    // Techo de la torre
    Box {
        id: "tower_top"
        x: tower_mid.centerX
        y: tower_mid.centerY
        baseZ: tower_mid.topZ
        width: 2
        depth: 2
        height: 1.5
        texture: "wall.jpg"
    }
    
    // Corona en la cima
    Box {
        id: "tower_crown"
        x: tower_top.centerX
        y: tower_top.centerY
        baseZ: tower_top.topZ
        width: 2.8
        depth: 2.8
        height: 0.3
        texture: "wall.jpg"
    }
    
    // ===== COLUMNAS EN LAS ESQUINAS =====
    // Columna noreste
    Box {
        id: "col_ne"
        x: 20
        y: 20
        baseZ: floor.topZ
        width: 0.5
        depth: 0.5
        height: 4
        texture: "wall.jpg"
    }
    
    // Capitel noreste
    Box {
        id: "cap_ne"
        x: col_ne.centerX
        y: col_ne.centerY
        baseZ: col_ne.topZ
        width: 0.8
        depth: 0.8
        height: 0.3
        texture: "wall.jpg"
    }
    
    // Columna noroeste
    Box {
        id: "col_nw"
        x: 4
        y: 20
        baseZ: floor.topZ
        width: 0.5
        depth: 0.5
        height: 4
        texture: "wall.jpg"
    }
    
    // Capitel noroeste
    Box {
        id: "cap_nw"
        x: col_nw.centerX
        y: col_nw.centerY
        baseZ: col_nw.topZ
        width: 0.8
        depth: 0.8
        height: 0.3
        texture: "wall.jpg"
    }
    
    // Columna sureste
    Box {
        id: "col_se"
        x: 20
        y: 4
        baseZ: floor.topZ
        width: 0.5
        depth: 0.5
        height: 4
        texture: "wall.jpg"
    }
    
    // Capitel sureste
    Box {
        id: "cap_se"
        x: col_se.centerX
        y: col_se.centerY
        baseZ: col_se.topZ
        width: 0.8
        depth: 0.8
        height: 0.3
        texture: "wall.jpg"
    }
    
    // Columna suroeste
    Box {
        id: "col_sw"
        x: 4
        y: 4
        baseZ: floor.topZ
        width: 0.5
        depth: 0.5
        height: 4
        texture: "wall.jpg"
    }
    
    // Capitel suroeste
    Box {
        id: "cap_sw"
        x: col_sw.centerX
        y: col_sw.centerY
        baseZ: col_sw.topZ
        width: 0.8
        depth: 0.8
        height: 0.3
        texture: "wall.jpg"
    }
    
    // ===== VIGAS HORIZONTALES CONECTANDO COLUMNAS =====
    // Viga norte (conecta col_nw y col_ne)
    Box {
        id: "beam_north"
        x: floor.centerX
        y: 20
        baseZ: col_nw.topZ
        width: 16
        depth: 0.3
        height: 0.4
        rotZ: 90
        texture: "wall.jpg"
    }
    
    // Viga sur
    Box {
        id: "beam_south"
        x: floor.centerX
        y: 4
        baseZ: col_sw.topZ
        width: 16
        depth: 0.3
        height: 0.4
        rotZ: 90
        texture: "wall.jpg"
    }
    
    // Viga este
    Box {
        id: "beam_east"
        x: 20
        y: floor.centerY
        baseZ: col_ne.topZ
        width: 16
        depth: 0.3
        height: 0.4
        texture: "wall.jpg"
    }
    
    // Viga oeste
    Box {
        id: "beam_west"
        x: 4
        y: floor.centerY
        baseZ: col_nw.topZ
        width: 16
        depth: 0.3
        height: 0.4
        texture: "wall.jpg"
    }
}
