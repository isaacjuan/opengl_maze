Structure {
    id: "support_on_test"
    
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
    
    // Columna vertical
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
    
    // Viga apoyada en la columna usando supportOn
    Beam {
        id: "beam1"
        orientation: horizontal
        supportOn: col1
        support: 2.8
        width: 0.2
        height: 0.25
        length: 4.0
        showAxis: true
        showSupportPoint: true
    }
    
    Sun {
        elevation: 50
        azimuth: 135
    }
}
