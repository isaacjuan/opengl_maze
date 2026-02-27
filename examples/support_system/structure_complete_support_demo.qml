Structure {
    id: "complete_support_demo"
    
    // ============================================
    // PISO BASE
    // ============================================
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
    // PÓRTICO 1: Sistema de columna + viga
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
        showSupportPoint: true
        texture: "textures/brick.jpg"
    }
    
    // Columna derecha
    Column {
        id: "col2"
        orientation: vertical
        x: 16
        y: 10
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 4.0
        showAxis: true
        showSupportPoint: true
        texture: "textures/brick.jpg"
    }
    
    // Viga horizontal apoyada en col1
    Beam {
        id: "beam1"
        orientation: horizontal
        supportOn: col1
        support: 3.8      // Cerca del tope de la columna
        width: 0.2
        height: 0.3
        length: 12.5      // Longitud suficiente para llegar a col2
        showAxis: true
        showSupportPoint: true
        texture: "textures/wood.jpg"
    }
    
    // ============================================
    // PÓRTICO 2: Apoyos múltiples
    // ============================================
    
    // Columna central
    Column {
        id: "col3"
        orientation: vertical
        x: 10
        y: 5
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 5.0
        showAxis: true
        texture: "textures/brick.jpg"
    }
    
    // Viga en dirección Y
    Beam {
        id: "beam2"
        orientation: horizontal
        supportOn: col3
        support: 4.5
        width: 0.2
        height: 0.25
        length: 8.0
        showAxis: true
        showSupportPoint: true
        texture: "textures/wood.jpg"
    }
    
    // Viga perpendicular (rotada 90°)
    Beam {
        id: "beam3"
        orientation: horizontal
        supportOn: col3
        support: 4.0
        width: 0.2
        height: 0.25
        length: 6.0
        rotZ: 90
        showAxis: true
        showSupportPoint: true
        texture: "textures/metal.jpg"
    }
    
    // ============================================
    // ELEMENTO EN VOLADIZO
    // ============================================
    
    // Columna para voladizo
    Column {
        id: "col4"
        orientation: vertical
        x: 14
        y: 15
        baseZ: 0
        width: 0.4
        height: 0.4
        length: 3.5
        showAxis: true
        texture: "textures/brick.jpg"
    }
    
    // Viga en voladizo (extendida más allá del apoyo)
    Beam {
        id: "cantilever"
        orientation: horizontal
        supportOn: col4
        support: 3.2
        width: 0.15
        height: 0.2
        length: 5.0       // Se extiende en voladizo
        showAxis: true
        showSupportPoint: true
        texture: "textures/wood.jpg"
        alpha: 0.9
    }
    
    // ============================================
    // SISTEMA MIXTO: Legacy + Relacional
    // ============================================
    
    // Columna usando sistema legacy
    Column {
        id: "legacy_col"
        orientation: vertical
        x: 6
        y: 15
        baseZ: 0
        width: 0.25
        height: 0.25
        length: 2.5
        showAxis: true
        texture: "textures/brick.jpg"
    }
    
    // Viga apoyada en columna legacy
    Beam {
        id: "mixed_beam"
        orientation: horizontal
        supportOn: legacy_col
        support: 2.3
        width: 0.15
        height: 0.2
        length: 4.0
        rotZ: 45          // Diagonal
        showAxis: true
        showSupportPoint: true
        texture: "textures/metal.jpg"
    }
    
    // ============================================
    // ELEMENTOS DE REFERENCIA
    // ============================================
    
    // Cubo en el origen como referencia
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
    
    // Marcador de escala (1m)
    Box {
        id: "scale_marker"
        x: 1
        y: 0
        baseZ: 0.1
        width: 1.0
        height: 0.1
        depth: 0.1
        showBoundingBox: true
    }
    
    // ============================================
    // ILUMINACIÓN ÓPTIMA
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
