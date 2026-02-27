Structure {
    id: "support_system_demo"
    
    // ============================================
    // DEMOSTRACIÓN DEL SISTEMA DE APOYO RELACIONAL
    // ============================================
    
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
    // EJEMPLO 1: Columna con viga horizontal apoyada
    // ============================================
    
    // Columna 1 (vertical)
    Column {
        id: "col1"
        orientation: vertical
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 3.0
        x: 3
        y: 3
        showAxis: true
        showSupportPoint: true
    }
    
    // Viga 1 apoyada en columna 1
    // Usa supportOn en lugar de x, y, baseZ
    Beam {
        id: "beam1"
        orientation: horizontal
        supportOn: col1     // Apoya sobre col1
        support: 0.5          // A 0.5m desde la base de col1
        width: 0.2
        height: 0.25
        length: 4.0
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // EJEMPLO 2: Segunda columna con viga conectando ambas
    // ============================================
    
    // Columna 2 (vertical)
    Column {
        id: "col2"
        orientation: vertical
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 3.0
        x: 7
        y: 3
        showAxis: true
        showSupportPoint: true
    }
    
    // Viga 2 conectando col1 y col2
    Beam {
        id: "beam2"
        orientation: horizontal
        supportOn: col1     // Apoya en col1
        support: 2.8          // Misma altura que beam1
        width: 0.2
        height: 0.25
        length: 4.0           // 4m de longitud
        rotZ: 0               // Paralela al eje Y
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // EJEMPLO 3: Viga apoyada en otra viga
    // ============================================
    
    // Viga 3 apoyada sobre beam1
    Beam {
        id: "beam3"
        orientation: horizontal
        supportOn: beam1    // Apoya sobre beam1 (viga horizontal)
        support: 2.0          // A 2m desde el extremo trasero de beam1
        width: 0.15
        height: 0.2
        length: 2.0
        rotZ: 90              // Perpendicular a beam1
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // EJEMPLO 4: Sistema de apoyo múltiple
    // ============================================
    
    // Columna 3
    Column {
        id: "col3"
        orientation: vertical
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 4.0
        x: 12
        y: 10
        showAxis: true
    }
    
    // Viga apoyada a media altura
    Beam {
        id: "beam4"
        orientation: horizontal
        supportOn: col3
        support: 2.0          // A 2m de altura
        width: 0.2
        height: 0.25
        length: 3.0
        showAxis: true
        showSupportPoint: true
    }
    
    // Viga apoyada en el tope
    Beam {
        id: "beam5"
        orientation: horizontal
        supportOn: col3
        support: 3.8          // Casi en el tope (4.0 - 0.2)
        width: 0.2
        height: 0.25
        length: 3.0
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // EJEMPLO 5: Comparación con sistema legacy
    // ============================================
    
    // Columna usando sistema legacy (x, y, baseZ)
    Column {
        id: "legacy_col"
        orientation: vertical
        x: 17
        y: 10
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 3.0
        showAxis: true
    }
    
    // Viga usando sistema legacy
    Beam {
        id: "legacy_beam"
        orientation: horizontal
        x: 17
        y: 10
        z: 3.0
        width: 0.2
        height: 0.25
        length: 3.0
        showAxis: true
    }
    
    // ============================================
    // VISUALIZACIÓN: Elementos de referencia
    // ============================================
    
    // Cubo pequeño de referencia en el origen
    Box {
        id: "origin_marker"
        x: 0
        y: 0
        baseZ: 0
        width: 0.2
        height: 0.2
        depth: 0.2
        showBoundingBox: true
    }
    
    // ============================================
    // ILUMINACIÓN
    // ============================================
    
    Sun {
        elevation: 50
        azimuth: 135
    }
    
    Environment {
        ambientBaseStrength: 0.4
        skyLightBase: 0.3
        shadowStrength: 0.5
    }
}
