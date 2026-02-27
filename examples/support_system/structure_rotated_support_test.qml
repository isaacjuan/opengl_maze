// ============================================
// TEST: APOYO EN VIGAS ROTADAS
// Verificar que support mide correctamente a lo largo del eje rotado
// ============================================

Structure {
    id: "rotated_support_test"
    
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
    // TEST 1: VIGA HORIZONTAL (rotZ=0) + PERPENDICULAR (rotZ=90)
    // ============================================
    
    Column {
        id: "col1"
        orientation: vertical
        x: 5
        y: 10
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 3.0
        showAxis: true
    }
    
    // Viga horizontal (sin rotación)
    Beam {
        id: "h_beam"
        orientation: horizontal
        supportOn: "col1"
        support: 3.0
        supportOffset: 3.0      // Centro de viga de 6m
        length: 6.0
        width: 0.25
        height: 0.35
        rotZ: 0                 // Sin rotación
        showAxis: true
        showSupportPoint: true
    }
    
    // Viga perpendicular (sobre h_beam)
    Beam {
        id: "v_beam"
        orientation: horizontal
        supportOn: "h_beam"
        support: 3.0            // Centro de h_beam (3m desde extremo)
        supportOffset: 2.0      // Centro de esta viga (4m total)
        length: 4.0
        width: 0.2
        height: 0.3
        rotZ: 90                // Perpendicular
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // TEST 2: VIGA ROTADA 45° + PERPENDICULAR (rotZ=135°)
    // ============================================
    
    Column {
        id: "col2"
        orientation: vertical
        x: 15
        y: 10
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 3.0
        showAxis: true
    }
    
    // Viga diagonal (45°)
    Beam {
        id: "diag_beam"
        orientation: horizontal
        supportOn: "col2"
        support: 3.0
        supportOffset: 3.0      // Centro de viga de 6m
        length: 6.0
        width: 0.25
        height: 0.35
        rotZ: 45                // Diagonal
        showAxis: true
        showSupportPoint: true
    }
    
    // Viga perpendicular a la diagonal
    Beam {
        id: "perp_beam"
        orientation: horizontal
        supportOn: "diag_beam"
        support: 3.0            // Centro de diag_beam
        supportOffset: 2.0      // Centro de esta viga
        length: 4.0
        width: 0.2
        height: 0.3
        rotZ: 135               // Perpendicular a 45° = 135°
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // TEST 3: MÚLTIPLES VIGAS EN DIFERENTES POSICIONES
    // ============================================
    
    Column {
        id: "col3"
        orientation: vertical
        x: 10
        y: 20
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 3.0
        showAxis: true
    }
    
    // Viga principal rotada
    Beam {
        id: "main_rotated"
        orientation: horizontal
        supportOn: "col3"
        support: 3.0
        supportOffset: 4.0      // Centro de viga de 8m
        length: 8.0
        width: 0.25
        height: 0.35
        rotZ: 30                // 30°
        showAxis: true
        showSupportPoint: true
    }
    
    // Viga en el extremo trasero
    Beam {
        id: "at_back"
        orientation: horizontal
        supportOn: "main_rotated"
        support: 1.0            // 1m desde extremo trasero
        supportOffset: 1.5
        length: 3.0
        width: 0.2
        height: 0.3
        rotZ: 120               // Perpendicular a 30°
        showAxis: true
        showSupportPoint: true
    }
    
    // Viga en el centro
    Beam {
        id: "at_center"
        orientation: horizontal
        supportOn: "main_rotated"
        support: 4.0            // Centro (4m desde extremo)
        supportOffset: 1.5
        length: 3.0
        width: 0.2
        height: 0.3
        rotZ: 120
        showAxis: true
        showSupportPoint: true
    }
    
    // Viga en el extremo delantero
    Beam {
        id: "at_front"
        orientation: horizontal
        supportOn: "main_rotated"
        support: 7.0            // Cerca del extremo delantero
        supportOffset: 1.5
        length: 3.0
        width: 0.2
        height: 0.3
        rotZ: 120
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
