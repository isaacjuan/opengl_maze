// ============================================
// TEST SIMPLE: Un solo beam con offset
// ============================================

Structure {
    id: "simple_offset_test"
    
    Floor {
        id: "floor"
        x: 5
        y: 5
        baseZ: 0
        width: 10
        length: 10
        thickness: 0.1
    }
    
    Column {
        id: "col1"
        orientation: vertical
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 3.0
        x: 5
        y: 5
        showAxis: true
    }
    
    Beam {
        id: "beam1"
        orientation: horizontal
        supportOn: col1
        support: 2.5
        supportOffset: 1.0
        length: 3.0
        width: 0.2
        height: 0.3
        rotZ: 0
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
