// ============================================
// DEMOSTRACIÓN: ESTRUCTURA TIPO PÉRGOLA
// Ejemplo 5 - Pérgola con vigas transversales
// ============================================

Structure {
    id: "pergola_demo"
    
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
    // COLUMNAS (4 esquinas)
    // ============================================
    
    Column {
        id: "col1"
        orientation: vertical
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 3.0
        x: 8
        y: 8
        showAxis: true
    }
    
    Column {
        id: "col2"
        orientation: vertical
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 3.0
        x: 12
        y: 8
        showAxis: true
    }
    
    Column {
        id: "col3"
        orientation: vertical
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 3.0
        x: 12
        y: 12
        showAxis: true
    }
    
    Column {
        id: "col4"
        orientation: vertical
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 3.0
        x: 8
        y: 12
        showAxis: true
    }
    
    // ============================================
    // VIGAS PRINCIPALES (conectan columnas)
    // ============================================
    
    // Viga frontal (col1 → col2)
    Beam {
        id: "main_beam1"
        orientation: horizontal
        supportOn: "col1"
        support: 3.0
        supportOffset: 0         // Apoyo en extremo trasero
        length: 4.0
        width: 0.25
        height: 0.35
        rotZ: 0
        showAxis: true
        showSupportPoint: true
    }
    
    // Viga trasera (col4 → col3)
    Beam {
        id: "main_beam2"
        orientation: horizontal
        supportOn: "col4"
        support: 3.0
        supportOffset: 0         // Apoyo en extremo trasero
        length: 4.0
        width: 0.25
        height: 0.35
        rotZ: 0
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // VIGAS TRANSVERSALES (cruzan las principales)
    // ============================================
    
    // Transversal 1 - Offset mínimo (voladizo frontal)
    Beam {
        id: "cross1"
        orientation: horizontal
        supportOn: "main_beam1"
        support: 0.5
        supportOffset: 0.5       // 0.5m atrás, 2.5m adelante
        length: 3.0
        width: 0.2
        height: 0.25
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    // Transversal 2 - Offset 1/3
    Beam {
        id: "cross2"
        orientation: horizontal
        supportOn: "main_beam1"
        support: 1.3
        supportOffset: 1.0       // 1m atrás, 2m adelante
        length: 3.0
        width: 0.2
        height: 0.25
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    // Transversal 3 - Offset central (simétrico)
    Beam {
        id: "cross3"
        orientation: horizontal
        supportOn: "main_beam1"
        support: 2.0
        supportOffset: 1.5       // 1.5m atrás, 1.5m adelante
        length: 3.0
        width: 0.2
        height: 0.25
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    // Transversal 4 - Offset 2/3
    Beam {
        id: "cross4"
        orientation: horizontal
        supportOn: "main_beam1"
        support: 2.7
        supportOffset: 2.0       // 2m atrás, 1m adelante
        length: 3.0
        width: 0.2
        height: 0.25
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    // Transversal 5 - Offset máximo (voladizo trasero)
    Beam {
        id: "cross5"
        orientation: horizontal
        supportOn: "main_beam1"
        support: 3.5
        supportOffset: 2.5       // 2.5m atrás, 0.5m adelante
        length: 3.0
        width: 0.2
        height: 0.25
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // LISTONES DECORATIVOS (más pequeños, sobre transversales)
    // ============================================
    
    // Listón 1 - sobre cross3
    Beam {
        id: "slat1"
        orientation: horizontal
        supportOn: "cross3"
        support: 0.8
        supportOffset: 1.5       // Centro de la viga pequeña
        length: 3.0
        width: 0.1
        height: 0.15
        rotZ: 0
        showAxis: false
        showSupportPoint: false
    }
    
    // Listón 2 - sobre cross3
    Beam {
        id: "slat2"
        orientation: horizontal
        supportOn: "cross3"
        support: 1.5
        supportOffset: 1.5
        length: 3.0
        width: 0.1
        height: 0.15
        rotZ: 0
        showAxis: false
        showSupportPoint: false
    }
    
    // Listón 3 - sobre cross3
    Beam {
        id: "slat3"
        orientation: horizontal
        supportOn: "cross3"
        support: 2.2
        supportOffset: 1.5
        length: 3.0
        width: 0.1
        height: 0.15
        rotZ: 0
        showAxis: false
        showSupportPoint: false
    }
    
    // ============================================
    // ELEMENTOS DE REFERENCIA
    // ============================================
    
    // Marcador de origen
    Box {
        id: "origin"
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
        elevation: 60
        azimuth: 120
    }
    
    Environment {
        ambientBaseStrength: 0.4
        skyLightBase: 0.3
        shadowStrength: 0.6
    }
}
