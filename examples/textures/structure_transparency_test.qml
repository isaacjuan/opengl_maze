Structure {
    id: "transparency_test"

    Sun {
        year: 2025
        month: 6
        day: 20
        hour: 12
        latitude: 0
        longitude: -78.5
    }

    // Piso completamente opaco - MÁS GRANDE para ser visible
    Box {
        id: "floor"
        x: 0
        y: 0
        baseZ: 0
        width: 40
        depth: 40
        height: 0.2
        alpha: 10  // Completamente opaco
    }

    // Caja roja opaca
    Box {
        id: "box_opaque"
        x: -10
        y: 0
        baseZ: 0
        width: 3
        depth: 3
        height: 4
        alpha: 1.0
    }

    // Caja semi-transparente (70%)
    Box {
        id: "box_semi"
        x: 0
        y: 0
        baseZ: 0
        width: 3
        depth: 3
        height: 4
        alpha: 0.7
    }

    // Caja más transparente (50% opacidad)
    Box {
        id: "box_transparent"
        x: 10
        y: 0
        baseZ: 0
        width: 3
        depth: 3
        height: 4
        opacity: 0.5  // Usando el alias 'opacity'
    }

    // Torre transparente alta
    Box {
        id: "tower"
        x: 0
        y: -10
        baseZ: 0
        width: 2
        depth: 2
        height: 6
        opacity: 0.6
    }

    // Cubo pequeño dentro de la torre (para ver el efecto)
    Box {
        id: "inner_cube"
        x: 0
        y: -10
        baseZ: 2
        width: 1
        depth: 1
        height: 1
        alpha: 1.0  // Opaco dentro de la torre transparente
    }

    // Muro transparente para demostrar superposición
    Box {
        id: "glass_wall"
        x: 0
        y: 10
        baseZ: 0
        width: 8
        depth: 0.3
        height: 5
        alpha: 0.4
    }

    // Caja detrás del muro
    Box {
        id: "behind_wall"
        x: 0
        y: 13
        baseZ: 0
        width: 3
        depth: 3
        height: 3
        alpha: 1.0
    }
}
