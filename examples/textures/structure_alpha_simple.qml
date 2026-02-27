Structure {
    id: "alpha_simple"

    Sun {
        year: 2025
        month: 6
        day: 20
        hour: 12
        latitude: 0
        longitude: -78.5
    }

    // Piso opaco
    Box {
        id: "floor"
        x: 10
        y: 10
        baseZ: 0
        width: 20
        depth: 20
        height: 0.1
    }

    // Caja completamente opaca (alpha = 1.0)
    Box {
        id: "opaque"
        x: 5
        y: 10
        baseZ: 0
        width: 2
        depth: 2
        height: 3
        alpha: 1.0
    }

    // Caja semi-transparente (alpha = 0.7)
    Box {
        id: "semi"
        x: 10
        y: 10
        baseZ: 0
        width: 2
        depth: 2
        height: 3
        alpha: 0.7
    }

    // Caja más transparente (alpha = 0.5)
    Box {
        id: "transparent"
        x: 15
        y: 10
        baseZ: 0
        width: 2
        depth: 2
        height: 3
        opacity: 0.5
    }
}
