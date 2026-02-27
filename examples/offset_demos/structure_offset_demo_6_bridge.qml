// ============================================
// DEMOSTRACIÓN: ESTRUCTURA TIPO PUENTE
// Ejemplo 6 - Puente con ménsulas y travesaños
// ============================================

Structure {
    id: "bridge_demo"
    
    // Base del suelo
    Floor {
        id: "floor"
        x: 10
        y: 10
        baseZ: 0
        width: 25
        length: 25
        thickness: 0.1
    }
    
    // ============================================
    // PILARES DEL PUENTE (2 pilares centrales)
    // ============================================
    
    Column {
        id: "pier1"
        orientation: vertical
        baseZ: 0
        width: 0.6
        height: 0.6
        length: 4.0
        x: 8
        y: 10
        showAxis: true
    }
    
    Column {
        id: "pier2"
        orientation: vertical
        baseZ: 0
        width: 0.6
        height: 0.6
        length: 4.0
        x: 12
        y: 10
        showAxis: true
    }
    
    // ============================================
    // VIGAS PRINCIPALES (longitudinales)
    // ============================================
    
    // Viga lado izquierdo (continua sobre ambos pilares)
    Beam {
        id: "main_girder1"
        orientation: horizontal
        supportOn: "pier1"
        support: 4.0
        supportOffset: 4.0       // Apoyo en extremo trasero del beam
        length: 12.0             // 8m voladizo + 4m entre pilares
        width: 0.4
        height: 0.6
        rotZ: 0
        showAxis: true
        showSupportPoint: true
    }
    
    // Viga lado derecho (continua sobre ambos pilares)
    Beam {
        id: "main_girder2"
        orientation: horizontal
        x: 10
        y: 12
        baseZ: 4.0
        orientation: horizontal
        length: 12.0
        width: 0.4
        height: 0.6
        rotZ: 0
        showAxis: true
    }
    
    // ============================================
    // MÉNSULAS (vigas transversales cortas)
    // Diferentes offsets para mostrar variedad
    // ============================================
    
    // Ménsula 1 - En el pilar 1
    Beam {
        id: "bracket1"
        orientation: horizontal
        supportOn: "main_girder1"
        support: 4.0
        supportOffset: 1.0       // 1m atrás, 1m adelante (simétrico)
        length: 2.0
        width: 0.25
        height: 0.4
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    // Ménsula 2 - Voladizo izquierdo 1
    Beam {
        id: "bracket2"
        orientation: horizontal
        supportOn: "main_girder1"
        support: 1.5
        supportOffset: 1.0
        length: 2.0
        width: 0.25
        height: 0.4
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    // Ménsula 3 - Voladizo izquierdo 2
    Beam {
        id: "bracket3"
        orientation: horizontal
        supportOn: "main_girder1"
        support: 0.5
        supportOffset: 1.0
        length: 2.0
        width: 0.25
        height: 0.4
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    // Ménsula 4 - Entre pilares 1
    Beam {
        id: "bracket4"
        orientation: horizontal
        supportOn: "main_girder1"
        support: 5.5
        supportOffset: 1.0
        length: 2.0
        width: 0.25
        height: 0.4
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    // Ménsula 5 - Entre pilares 2
    Beam {
        id: "bracket5"
        orientation: horizontal
        supportOn: "main_girder1"
        support: 6.5
        supportOffset: 1.0
        length: 2.0
        width: 0.25
        height: 0.4
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    // Ménsula 6 - En el pilar 2
    Beam {
        id: "bracket6"
        orientation: horizontal
        supportOn: "main_girder1"
        support: 8.0
        supportOffset: 1.0
        length: 2.0
        width: 0.25
        height: 0.4
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    // Ménsula 7 - Voladizo derecho 1
    Beam {
        id: "bracket7"
        orientation: horizontal
        supportOn: "main_girder1"
        support: 9.5
        supportOffset: 1.0
        length: 2.0
        width: 0.25
        height: 0.4
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    // Ménsula 8 - Voladizo derecho 2
    Beam {
        id: "bracket8"
        orientation: horizontal
        supportOn: "main_girder1"
        support: 11.0
        supportOffset: 1.0
        length: 2.0
        width: 0.25
        height: 0.4
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // TABLERO (losas horizontales sobre ménsulas)
    // ============================================
    
    // Tablero voladizo izquierdo
    Box {
        id: "deck_left"
        x: 8
        y: 10
        baseZ: 4.6
        width: 2.5
        height: 2.0
        depth: 0.2
    }
    
    // Tablero central
    Box {
        id: "deck_center"
        x: 10
        y: 10
        baseZ: 4.6
        width: 5.0
        height: 2.0
        depth: 0.2
    }
    
    // Tablero voladizo derecho
    Box {
        id: "deck_right"
        x: 12
        y: 10
        baseZ: 4.6
        width: 2.5
        height: 2.0
        depth: 0.2
    }
    
    // ============================================
    // ARRIOSTRAMIENTOS (barras diagonales entre ménsulas)
    // ============================================
    
    // Diagonal 1 (entre bracket2 y bracket4)
    Beam {
        id: "diagonal1"
        orientation: horizontal
        supportOn: "main_girder1"
        support: 3.0
        supportOffset: 1.0
        length: 2.5
        width: 0.15
        height: 0.15
        rotZ: 45
        showAxis: false
        showSupportPoint: false
    }
    
    // Diagonal 2 (entre bracket5 y bracket7)
    Beam {
        id: "diagonal2"
        orientation: horizontal
        supportOn: "main_girder1"
        support: 8.0
        supportOffset: 1.0
        length: 2.5
        width: 0.15
        height: 0.15
        rotZ: 135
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
