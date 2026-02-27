// ============================================
// DEMOSTRACIÓN: MÚLTIPLES OFFSETS EXTREMOS
// Ejemplo 7 - Testing de casos límite
// ============================================

Structure {
    id: "extreme_offsets_demo"
    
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
    // COLUMNA CENTRAL
    // ============================================
    
    Column {
        id: "central_col"
        orientation: vertical
        baseZ: 0
        width: 0.5
        height: 0.5
        length: 6.0
        x: 10
        y: 10
        showAxis: true
    }
    
    // ============================================
    // CASO 1: supportOffset = 0 (extremo trasero)
    // ============================================
    
    Beam {
        id: "offset_zero"
        orientation: horizontal
        supportOn: "central_col"
        support: 5.5
        supportOffset: 0         // TODO el beam hacia adelante
        length: 5.0
        width: 0.2
        height: 0.3
        rotZ: 0
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // CASO 2: supportOffset = length (extremo delantero)
    // ============================================
    
    Beam {
        id: "offset_full"
        orientation: horizontal
        supportOn: "central_col"
        support: 5.0
        supportOffset: 5.0       // TODO el beam hacia atrás
        length: 5.0
        width: 0.2
        height: 0.3
        rotZ: 45
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // CASO 3: supportOffset = length/2 (centro exacto)
    // ============================================
    
    Beam {
        id: "offset_center"
        orientation: horizontal
        supportOn: "central_col"
        support: 4.5
        supportOffset: 2.5       // Doble voladizo simétrico
        length: 5.0
        width: 0.2
        height: 0.3
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // CASO 4: supportOffset muy pequeño (10cm)
    // ============================================
    
    Beam {
        id: "offset_tiny"
        orientation: horizontal
        supportOn: "central_col"
        support: 4.0
        supportOffset: 0.1       // Solo 10cm atrás
        length: 5.0
        width: 0.2
        height: 0.3
        rotZ: 135
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // CASO 5: supportOffset casi en extremo (90%)
    // ============================================
    
    Beam {
        id: "offset_almost_full"
        orientation: horizontal
        supportOn: "central_col"
        support: 3.5
        supportOffset: 4.5       // 4.5m atrás, 0.5m adelante
        length: 5.0
        width: 0.2
        height: 0.3
        rotZ: 180
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // CASO 6: supportOffset = 1/4
    // ============================================
    
    Beam {
        id: "offset_quarter"
        orientation: horizontal
        supportOn: "central_col"
        support: 3.0
        supportOffset: 1.25      // 1.25m atrás, 3.75m adelante
        length: 5.0
        width: 0.2
        height: 0.3
        rotZ: 225
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // CASO 7: supportOffset = 3/4
    // ============================================
    
    Beam {
        id: "offset_three_quarters"
        orientation: horizontal
        supportOn: "central_col"
        support: 2.5
        supportOffset: 3.75      // 3.75m atrás, 1.25m adelante
        length: 5.0
        width: 0.2
        height: 0.3
        rotZ: 270
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // CASO 8: supportOffset = 1/3
    // ============================================
    
    Beam {
        id: "offset_third"
        orientation: horizontal
        supportOn: "central_col"
        support: 2.0
        supportOffset: 1.67      // 1.67m atrás, 3.33m adelante
        length: 5.0
        width: 0.2
        height: 0.3
        rotZ: 315
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // COMPARACIÓN VISUAL: Beams con offsets múltiples en serie
    // ============================================
    
    // Serie 1: 5 beams pequeños con offsets incrementales
    Column {
        id: "series_col"
        orientation: vertical
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 3.0
        x: 15
        y: 10
        showAxis: true
    }
    
    Beam {
        id: "series1"
        orientation: horizontal
        supportOn: "series_col"
        support: 2.8
        supportOffset: 0         // 0%
        length: 3.0
        width: 0.15
        height: 0.2
        rotZ: 0
        showAxis: true
        showSupportPoint: true
    }
    
    Beam {
        id: "series2"
        orientation: horizontal
        supportOn: "series_col"
        support: 2.4
        supportOffset: 0.75      // 25%
        length: 3.0
        width: 0.15
        height: 0.2
        rotZ: 0
        showAxis: true
        showSupportPoint: true
    }
    
    Beam {
        id: "series3"
        orientation: horizontal
        supportOn: "series_col"
        support: 2.0
        supportOffset: 1.5       // 50%
        length: 3.0
        width: 0.15
        height: 0.2
        rotZ: 0
        showAxis: true
        showSupportPoint: true
    }
    
    Beam {
        id: "series4"
        orientation: horizontal
        supportOn: "series_col"
        support: 1.6
        supportOffset: 2.25      // 75%
        length: 3.0
        width: 0.15
        height: 0.2
        rotZ: 0
        showAxis: true
        showSupportPoint: true
    }
    
    Beam {
        id: "series5"
        orientation: horizontal
        supportOn: "series_col"
        support: 1.2
        supportOffset: 3.0       // 100%
        length: 3.0
        width: 0.15
        height: 0.2
        rotZ: 0
        showAxis: true
        showSupportPoint: true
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
