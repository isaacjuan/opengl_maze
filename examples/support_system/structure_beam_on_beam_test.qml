// ============================================
// TEST: APOYO DE VIGAS SOBRE VIGAS
// Demostración de cascada de 3 niveles
// ============================================

Structure {
    id: "beam_on_beam_test"
    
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
    // NIVEL 0: COLUMNA BASE
    // ============================================
    
    Column {
        id: "col1"
        orientation: vertical
        x: 10
        y: 10
        baseZ: 0
        width: 0.4
        height: 0.4
        length: 5.0
        showAxis: true
    }
    
    // ============================================
    // NIVEL 1: VIGA SOBRE COLUMNA
    // ============================================
    
    Beam {
        id: "beam_level1"
        orientation: horizontal
        supportOn: col1
        support: 5.0
        supportOffset: 4.0      // Centro de viga de 8m
        length: 8.0
        width: 0.3
        height: 0.4
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // NIVEL 2: VIGA SOBRE VIGA (perpendicular)
    // ============================================
    
    Beam {
        id: "beam_level2"
        orientation: horizontal
        supportOn: "beam_level1"  // ✅ Viga sobre viga
        support: 4.0
        supportOffset: 1.5      // Centro de viga de 3m
        length: 3.0
        width: 0.25
        height: 0.35
        rotZ: 90                // Perpendicular
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // NIVEL 3: VIGA SOBRE VIGA DE NIVEL 2
    // ============================================
    
    Beam {
        id: "beam_level3"
        orientation: horizontal
        supportOn: "beam_level2"  // ✅ Tercer nivel
        support: 1.5
        supportOffset: 1.0      // Centro de viga de 2m
        length: 2.0
        width: 0.2
        height: 0.3
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // VIGAS ADICIONALES EN NIVEL 2 (misma altura)
    // ============================================
    
    Beam {
        id: "beam_level2_b"
        orientation: horizontal
        supportOn: "beam_level1"
        support: 2.0            // Otra posición
        supportOffset: 1.5
        length: 3.0
        width: 0.25
        height: 0.35
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    Beam {
        id: "beam_level2_c"
        orientation: horizontal
        supportOn: "beam_level1"
        support: 6.0            // Otra posición
        supportOffset: 1.5
        length: 3.0
        width: 0.25
        height: 0.35
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // ELEMENTOS DE REFERENCIA
    // ============================================
    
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
