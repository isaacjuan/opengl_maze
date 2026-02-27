Structure {
    id: "offset_demo_1"
    
    // Suelo
    Floor {
        id: "floor"
        x: 10
        y: 10
        baseZ: 0
        width: 20
        length: 20
        thickness: 0.1
    }
    
    // Columna central
    Column {
        id: "col_center"
        orientation: vertical
        x: 10
        y: 10
        baseZ: 0
        width: 0.4
        height: 0.4
        length: 5.0
        showAxis: true
        texture: "textures/brick.jpg"
    }
    
    // ============================================
    // TRES VIGAS CON DIFERENTES OFFSETS
    // ============================================
    
    // Viga 1: Apoyo en extremo trasero (offset = 0)
    // La viga comienza en la columna y se extiende hacia adelante
    Beam {
        id: "beam_back"
        orientation: horizontal
        supportOn: col_center
        support: 4.5          // A 4.5m de altura
        supportOffset: 0      // Apoyo en extremo trasero
        width: 0.2
        height: 0.3
        length: 6
        showAxis: true
        showSupportPoint: true
        texture: "textures/wood.jpg"
    }
    
    // Viga 2: Apoyo en centro (offset = length/2)
    // La viga está centrada sobre la columna
    Beam {
        id: "beam_center"
        orientation: horizontal
        supportOn: col_center
        support: 3.0          // A 3m de altura
        supportOffset: 3      // Centro de viga de 6m
        width: 0.2
        height: 0.3
        length: 6
        rotZ: 90              // Perpendicular a beam_back
        showAxis: true
        showSupportPoint: true
        texture: "textures/metal.jpg"
    }
    
    // Viga 3: Apoyo en extremo delantero (offset = length)
    // La viga está en voladizo hacia atrás
    Beam {
        id: "beam_front"
        orientation: horizontal
        supportOn: col_center
        support: 1.5          // A 1.5m de altura
        supportOffset: 6      // Extremo delantero (length completo)
        width: 0.2
        height: 0.3
        length: 6
        rotZ: 45              // Diagonal
        showAxis: true
        showSupportPoint: true
        texture: "textures/brick.jpg"
    }
    
    // Marcador de origen
    Box {
        id: "origin"
        x: 0
        y: 0
        baseZ: 0.1
        width: 0.3
        height: 0.3
        depth: 0.3
        showBoundingBox: true
        alpha: 0.5
    }
    
    Sun {
        elevation: 55
        azimuth: 120
    }
    
    Environment {
        ambientBaseStrength: 0.4
        skyLightBase: 0.3
        shadowStrength: 0.6
    }
}
