Structure {
    id: "offset_comparison"
    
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
    // COLUMNAS DE REFERENCIA
    // ============================================
    
    Column {
        id: "col1"
        orientation: vertical
        x: 4
        y: 10
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 3.0
        showAxis: true
        texture: "textures/brick.jpg"
    }
    
    Column {
        id: "col2"
        orientation: vertical
        x: 10
        y: 10
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 3.0
        showAxis: true
        texture: "textures/brick.jpg"
    }
    
    Column {
        id: "col3"
        orientation: vertical
        x: 16
        y: 10
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 3.0
        showAxis: true
        texture: "textures/brick.jpg"
    }
    
    // ============================================
    // VIGAS CON DIFERENTES supportOffset
    // ============================================
    
    // Viga 1: Apoyo en extremo trasero (supportOffset = 0)
    Beam {
        id: "beam1"
        orientation: horizontal
        supportOn: col1
        support: 2.5
        supportOffset: 0
        width: 0.2
        height: 0.3
        length: 6
        showAxis: true
        showSupportPoint: true
        texture: "textures/wood.jpg"
    }
    
    // Viga 2: Apoyo en centro (supportOffset = length/2 = 3)
    Beam {
        id: "beam2"
        orientation: horizontal
        supportOn: col2
        support: 2.5
        supportOffset: 3
        width: 0.2
        height: 0.3
        length: 6
        showAxis: true
        showSupportPoint: true
        texture: "textures/metal.jpg"
    }
    
    // Viga 3: Apoyo en extremo delantero (supportOffset = length = 6)
    Beam {
        id: "beam3"
        orientation: horizontal
        supportOn: col3
        support: 2.5
        supportOffset: 6
        width: 0.2
        height: 0.3
        length: 6
        showAxis: true
        showSupportPoint: true
        texture: "textures/brick.jpg"
    }
    
    // ============================================
    // EJEMPLO DE VOLADIZO ASIMÉTRICO
    // ============================================
    
    Column {
        id: "col4"
        orientation: vertical
        x: 7
        y: 5
        baseZ: 0
        width: 0.25
        height: 0.25
        length: 2.5
        showAxis: true
        texture: "textures/brick.jpg"
    }
    
    // Voladizo: Apoyo a 1/4 desde el extremo
    Beam {
        id: "cantilever"
        orientation: horizontal
        supportOn: col4
        support: 2
        supportOffset: 1
        width: 0.15
        height: 0.2
        length: 4
        showAxis: true
        showSupportPoint: true
        texture: "textures/wood.jpg"
        alpha: 0.9
    }
    
    // ============================================
    // ILUMINACIÓN
    // ============================================
    
    Sun {
        elevation: 50
        azimuth: 120
    }
    
    Environment {
        ambientBaseStrength: 0.4
        skyLightBase: 0.3
        shadowStrength: 0.5
    }
}
