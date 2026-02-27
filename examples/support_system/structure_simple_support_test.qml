Structure {
    id: "simple_support_test"
    
    // Floor
    Floor {
        id: "floor"
        x: 5
        y: 5
        baseZ: 0
        width: 10
        length: 10
        thickness: 0.1
    }
    
    // Columna vertical con eje visible
    Column {
        id: "col1"
        orientation: vertical
        x: 5
        y: 5
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 3.0
        showAxis: true
        showSupportPoint: true
    }
    
    // Test: Viga usando sistema legacy (sin supportOn)
    Beam {
        id: "beam_legacy"
        orientation: horizontal
        x: 7
        y: 5
        z: 2.5
        width: 0.2
        height: 0.25
        length: 3.0
        showAxis: true
    }
    
    Sun {
        elevation: 50
        azimuth: 135
    }
}
