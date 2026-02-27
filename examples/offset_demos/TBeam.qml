Container {
    // Logic: 
    // This container holds the T-Beam structure.
    // It is centered around (0,0) locally, or relies on parent transform.
    // Origin is at 10,10 of the floor if placed at 0,0 relative to floor?
    // Let's assume this component encapsulates the T-beam logic.
    
    // Default properties (can be overridden)
    // scaleX: 1  <-- defined by usage

    // Move logic from original file here
    
    // Columna vertical (el "palo" de la T)
    Column {
        id: "vertical_post"
        orientation: vertical
        x: 1
        y: 16
        baseZ: 0
        width: 0.4
        height: 0.4
        length: 5.0
        showAxis: true
        texture: "assets/wall.jpg"
        dynamic: true
    }
    Column {
        id: "vertical_post1"
        orientation: vertical
        x: 8
        y: 16
        baseZ: 0
        width: 0.4
        height: 0.4
        length: 5.0
        showAxis: true
        texture: "assets/wall.jpg"
        dynamic: true
    }
    Column {
        id: "vertical_post2"
        orientation: vertical
        x: 16
        y: 16
        baseZ: 0
        width: 0.4
        height: 0.4
        length: 5.0
        showAxis: true
        texture: "assets/wall.jpg"
        dynamic: true
    }
    
    // Viga perpendicular (crear cruz)
    Beam {
        id: "cross_bar"
        orientation: horizontal
        supportOn: vertical_post
        support: 5
        supportOffset: 0.4      // Centro de viga de 8m
        width: 0.3
        height: 0.4
        length: 17
        rotZ: 90              // Perpendicular
        showAxis: false
        showSupportPoint: true
        texture: "assets/wall.jpg"
        dynamic: true
    }
    
    Repeater{
        model : [1.2, 2.4, 3.6, 4.8, 6, 7.2, 8.4,
        9.6, 10.8, 12, 13.2, 14.4, 15.6, 16.8]
        Beam {
            id: "horizontal_barx"
            orientation: horizontal
            supportOn: cross_bar
            support: modelData         // Casi en el tope
            supportOffset: 0.4      // Centro de viga de 8
            width: 0.1
            height: 0.2
            length: 8
            showAxis: false
            showSupportPoint: true
            texture: "assets/wall2.jpg"
            rotX: -20
            dynamic: true
        }
    }

}
