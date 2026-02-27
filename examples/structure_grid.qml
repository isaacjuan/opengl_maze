Rectangle {
    width: 20
    height: 20
    color: "gray"

    // Floor
    Box {
        x: 10; y: 10; z: 0
        width: 20; height: 1; depth: 20
        texture: "assets/floor.jpg"
    }

    // Grid of Columns
    Grid {
        x: 2; y: 2; z: 1
        rows: 5; columns: 5
        spacing: 4
        
        Repeater {
            model: 25
            Column {
                width: 0.5; height: 4; depth: 0.5
                texture: "assets/wall.jpg"
            }
        }
    }
    
    // Some Walls
    Box {
        x: 10; y: 0; z: 2
        width: 20; height: 4; depth: 0.5
        texture: "assets/wall.jpg"
    }
    
    // Sky/Sun Config
    Sun {
        elevation: 60
        azimuth: 180
    }
    
    Environment {
        ambientBaseStrength: 0.3
        shadowStrength: 0.8
    }
}
