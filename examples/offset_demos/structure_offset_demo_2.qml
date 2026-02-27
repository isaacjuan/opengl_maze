Structure {
    id: "offset_demo_2"
    
    Floor {
        id: "floor"
        x: 10
        y: 10
        baseZ: 0
        width: 20
        length: 20
        thickness: 0.1
    }
    
    // ============================================
    // VOLADIZOS ASIMÉTRICOS
    // ============================================
    
    // Columna izquierda
    Column {
        id: "col_left"
        orientation: vertical
        x: 5
        y: 10
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 4.0
        showAxis: true
        texture: "textures/brick.jpg"
    }
    
    // Viga con apoyo a 1/3 (2m de 6m)
    // 2m hacia atrás, 4m hacia adelante
    Beam {
        id: "beam_1_3"
        orientation: horizontal
        supportOn: col_left
        support: 3.5
        supportOffset: 2      // 1/3 de 6m = 2m
        width: 0.2
        height: 0.3
        length: 6
        showAxis: true
        showSupportPoint: true
        texture: "textures/wood.jpg"
    }
    
    // Columna central
    Column {
        id: "col_center"
        orientation: vertical
        x: 10
        y: 10
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 4.0
        showAxis: true
        texture: "textures/brick.jpg"
    }
    
    // Viga con apoyo a 2/3 (4m de 6m)
    // 4m hacia atrás, 2m hacia adelante
    Beam {
        id: "beam_2_3"
        orientation: horizontal
        supportOn: col_center
        support: 3.5
        supportOffset: 4      // 2/3 de 6m = 4m
        width: 0.2
        height: 0.3
        length: 6
        showAxis: true
        showSupportPoint: true
        texture: "textures/metal.jpg"
    }
    
    // Columna derecha
    Column {
        id: "col_right"
        orientation: vertical
        x: 15
        y: 10
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 4.0
        showAxis: true
        texture: "textures/brick.jpg"
    }
    
    // Viga con apoyo a 1/4 (1.5m de 6m)
    // 1.5m hacia atrás, 4.5m hacia adelante
    Beam {
        id: "beam_1_4"
        orientation: horizontal
        supportOn: col_right
        support: 3.5
        supportOffset: 1      // Cerca del extremo (asimétrico extremo)
        width: 0.2
        height: 0.3
        length: 6
        showAxis: true
        showSupportPoint: true
        texture: "textures/brick.jpg"
        alpha: 0.9
    }
    
    Sun {
        elevation: 50
        azimuth: 130
    }
    
    Environment {
        ambientBaseStrength: 0.35
        skyLightBase: 0.25
        shadowStrength: 0.6
    }
}
