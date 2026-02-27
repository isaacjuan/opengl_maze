Structure {
    id: "test_solid"

    Sun {
        year: 2025
        month: 12
        day: 20
        hour: 12
        latitude: 0
        longitude: -78.5
    }

    // Piso grande y visible - cámara inicia en (2.5, 2.5, 1.6)
    Box {
        id: "floor"
        x: 5
        y: 5
        baseZ: 0
        width: 20
        depth: 20
        height: 0.3
        alpha: 1 // Completamente opaco
    }

    // Tres cajas completamente opacas frente a la cámara
    Box {
        id: "box1"
        x: 2
        y: 5
        baseZ: 0
        width: 2
        depth: 2
        height: 3
    }

    Box {
        id: "box2"
        x: 5
        y: 8
        baseZ: 0
        width: 2
        depth: 2
        height: 3
    }

    Box {
        id: "box3"
        x: 8
        y: 5
        baseZ: 0
        width: 2
        depth: 2
        height: 3
    }
}
