Structure {
    id: "support_offset_demo"
    
    // Base del suelo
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
    // EJEMPLO 1: Viga apoyada desde su extremo
    // ============================================
    
    // Columna izquierda
    Column {
        id: "col1"
        orientation: vertical
        x: 4
        y: 10
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 4.0
        showAxis: true
        texture: "textures/brick.jpg"
    }
    
    // Viga apoyada desde su extremo trasero (supportOffset = 0)
    Beam {
        id: "beam1"
        orientation: horizontal
        supportOn: col1
        support: 3.5          // A 3.5m de altura en la columna
        supportOffset: 0.0    // Apoyo en el extremo trasero de la viga
        width: 0.2
        height: 0.3
        length: 8.0
        showAxis: true
        showSupportPoint: true
        texture: "textures/wood.jpg"
    }
    
    // ============================================
    // EJEMPLO 2: Viga apoyada desde su centro
    // ============================================
    
    // Columna central
    Column {
        id: "col2"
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
    
    // Viga apoyada desde su centro (supportOffset = length/2)
    Beam {
        id: "beam2"
        orientation: horizontal
        supportOn: col2
        support: 3.5
        supportOffset: 3.0    // Apoyo en el centro de la viga (length=6, centro=3)
        width: 0.2
        height: 0.3
        length: 6.0
        showAxis: true
        showSupportPoint: true
        texture: "textures/metal.jpg"
    }
    
    // ============================================
    // EJEMPLO 3: Viga apoyada desde 1/4 de su longitud
    // ============================================
    
    // Columna derecha
    Column {
        id: "col3"
        orientation: vertical
        x: 16
        y: 10
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 4.0
        showAxis: true
        texture: "textures/brick.jpg"
    }
    
    // Viga apoyada desde 1/4 de su longitud (voladizo asimétrico)
    Beam {
        id: "beam3"
        orientation: horizontal
        supportOn: col3
        support: 3.5
        supportOffset: 1.5    // Apoyo a 1.5m del extremo (length=6, 1/4=1.5)
        width: 0.2
        height: 0.3
        length: 6.0
        showAxis: true
        showSupportPoint: true
        texture: "textures/wood.jpg"
        alpha: 0.9
    }
    
    // ============================================
    // EJEMPLO 4: Comparación visual
    // ============================================
    
    // Columna para comparación
    Column {
        id: "col4"
        orientation: vertical
        x: 6
        y: 5
        baseZ: 0
        width: 0.25
        height: 0.25
        length: 3.0
        showAxis: true
        texture: "textures/brick.jpg"
    }
    
    // Viga 1: Sin offset (extremo trasero)
    Beam {
        id: "comp1"
        orientation: horizontal
        supportOn: col4
        support: 2.5
        supportOffset: 0.0
        width: 0.15
        height: 0.2
        length: 4.0
        showAxis: true
        showSupportPoint: true
        texture: "textures/wood.jpg"
    }
    
    // Viga 2: Con offset (centro)
    Beam {
        id: "comp2"
        orientation: horizontal
        supportOn: col4
        support: 2.0
        supportOffset: 2.0    // Centro de viga de 4m
        width: 0.15
        height: 0.2
        length: 4.0
        showAxis: true
        showSupportPoint: true
        texture: "textures/metal.jpg"
    }
    
    // Viga 3: Con offset (3/4)
    Beam {
        id: "comp3"
        orientation: horizontal
        supportOn: col4
        support: 1.5
        supportOffset: 3.0    // 3/4 de viga de 4m
        width: 0.15
        height: 0.2
        length: 4.0
        showAxis: true
        showSupportPoint: true
        texture: "textures/brick.jpg"
    }
    
    // ============================================
    // MARCADORES DE REFERENCIA
    // ============================================
    
    // Origen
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
    
    // ============================================
    // ILUMINACIÓN
    // ============================================
    
    Sun {
        elevation: 55
        azimuth: 120
    }
    
    Environment {
        ambientBaseStrength: 0.35
        skyLightBase: 0.25
        shadowStrength: 0.6
    }
}
