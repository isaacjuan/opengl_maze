// ============================================
// TEST: ROTACIÓN CON SUPPORTOFFSET
// Verificar que la rotación se hace alrededor del punto de apoyo
// ============================================

Structure {
    id: "rotation_offset_test"
    
    Floor {
        id: "floor"
        x: 10
        y: 10
        baseZ: 0
        width: 20
        length: 20
        thickness: 0.1
    }
    
    // Columna central
    Column {
        id: "col1"
        orientation: vertical
        x: 10
        y: 10
        baseZ: 0
        width: 0.4
        height: 0.4
        length: 3.0
        showAxis: true
    }
    
    // Viga SIN rotación, con supportOffset en el centro
    Beam {
        id: "beam_no_rot"
        orientation: horizontal
        supportOn: col1
        support: 3.0
        supportOffset: 2.0       // Centro de la viga
        length: 4.0
        width: 0.2
        height: 0.3
        rotZ: 0
        showAxis: true
        showSupportPoint: true
    }
    
    // Viga CON rotación 45°, mismo supportOffset
    Beam {
        id: "beam_rot45"
        orientation: horizontal
        supportOn: col1
        support: 2.5
        supportOffset: 2.0       // Centro de la viga
        length: 4.0
        width: 0.2
        height: 0.3
        rotZ: 45                 // Rotar 45° alrededor del punto de apoyo
        showAxis: true
        showSupportPoint: true
    }
    
    // Viga CON rotación 90°, mismo supportOffset
    Beam {
        id: "beam_rot90"
        orientation: horizontal
        supportOn: col1
        support: 2.0
        supportOffset: 2.0       // Centro de la viga
        length: 4.0
        width: 0.2
        height: 0.3
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    // Viga con supportOffset ASIMÉTRICO + rotación
    Beam {
        id: "beam_asym"
        orientation: horizontal
        supportOn: col1
        support: 1.5
        supportOffset: 1.0       // Apoyo a 1m del extremo (voladizo largo adelante)
        length: 4.0
        width: 0.2
        height: 0.3
        rotZ: 30
        showAxis: true
        showSupportPoint: true
    }
    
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
