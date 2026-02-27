// ============================================
// TEST: VERIFICACIÓN DE MEDICIÓN DE SUPPORT
// Verificar que support se mide desde el extremo trasero
// ============================================

Structure {
    id: "support_measurement_test"
    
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
    // COLUMNA BASE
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
    // VIGA PRINCIPAL (8m de longitud)
    // Centro en Y=10, entonces:
    // - Extremo trasero: Y = 10 - 8/2 = 6
    // - Extremo delantero: Y = 10 + 8/2 = 14
    // ============================================
    
    Beam {
        id: "main_beam"
        orientation: horizontal
        supportOn: "col1"
        support: 5.0
        supportOffset: 4.0      // Centro de la viga
        length: 8.0
        width: 0.3
        height: 0.4
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // MARCADORES PARA VERIFICAR POSICIONES
    // ============================================
    
    // Marcador en extremo trasero de main_beam (Y=6)
    Box {
        id: "marker_back"
        x: 10
        y: 6
        baseZ: 5.5
        width: 0.2
        height: 0.2
        depth: 0.2
        alpha: 0.8
        showBoundingBox: true
    }
    
    // Marcador en centro de main_beam (Y=10)
    Box {
        id: "marker_center"
        x: 10
        y: 10
        baseZ: 5.5
        width: 0.2
        height: 0.2
        depth: 0.2
        alpha: 0.8
        showBoundingBox: true
    }
    
    // Marcador en extremo delantero de main_beam (Y=14)
    Box {
        id: "marker_front"
        x: 10
        y: 14
        baseZ: 5.5
        width: 0.2
        height: 0.2
        depth: 0.2
        alpha: 0.8
        showBoundingBox: true
    }
    
    // ============================================
    // VIGAS SECUNDARIAS CON DIFERENTES VALORES DE SUPPORT
    // ============================================
    
    // Viga 1: support=0 → debe apoyarse en el extremo trasero (Y=6)
    Beam {
        id: "test_beam_0"
        orientation: horizontal
        supportOn: "main_beam"
        support: 0.0            // En extremo trasero
        supportOffset: 1.0      // Centro de viga de 2m
        length: 2.0
        width: 0.2
        height: 0.3
        rotZ: 90                // Perpendicular
        showAxis: true
        showSupportPoint: true
    }
    
    // Viga 2: support=2 → debe estar en Y=6+2=8
    Beam {
        id: "test_beam_2"
        orientation: horizontal
        supportOn: "main_beam"
        support: 2.0            // 2m desde extremo trasero
        supportOffset: 1.0
        length: 2.0
        width: 0.2
        height: 0.3
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    // Viga 3: support=4 → debe estar en Y=6+4=10 (centro)
    Beam {
        id: "test_beam_4"
        orientation: horizontal
        supportOn: "main_beam"
        support: 4.0            // 4m desde extremo trasero = centro
        supportOffset: 1.0
        length: 2.0
        width: 0.2
        height: 0.3
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    // Viga 4: support=6 → debe estar en Y=6+6=12
    Beam {
        id: "test_beam_6"
        orientation: horizontal
        supportOn: "main_beam"
        support: 6.0            // 6m desde extremo trasero
        supportOffset: 1.0
        length: 2.0
        width: 0.2
        height: 0.3
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    // Viga 5: support=8 → debe estar en Y=6+8=14 (extremo delantero)
    Beam {
        id: "test_beam_8"
        orientation: horizontal
        supportOn: "main_beam"
        support: 8.0            // En extremo delantero
        supportOffset: 1.0
        length: 2.0
        width: 0.2
        height: 0.3
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // ETIQUETAS VISUALES (usando Box pequeños)
    // ============================================
    
    // Etiqueta "BACK" en Y=6
    Box {
        id: "label_back"
        x: 9
        y: 6
        baseZ: 6.0
        width: 0.1
        height: 0.5
        depth: 0.1
        alpha: 0.7
    }
    
    // Etiqueta "CENTER" en Y=10
    Box {
        id: "label_center"
        x: 9
        y: 10
        baseZ: 6.0
        width: 0.1
        height: 0.5
        depth: 0.1
        alpha: 0.7
    }
    
    // Etiqueta "FRONT" en Y=14
    Box {
        id: "label_front"
        x: 9
        y: 14
        baseZ: 6.0
        width: 0.1
        height: 0.5
        depth: 0.1
        alpha: 0.7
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
