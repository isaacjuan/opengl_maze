// Test con múltiples tipos de errores
Structure {
    id: "test_multiple_errors"
    
    Sun {
        year: 2025
        month: 3
        day: 20
        hour: 12.0
        latitude: 0
        longitude: -78.5
    }
    
    // Box sin llave de apertura - ERROR
    Box
        id: "error1"
        x: 5
    }
    
    // Box normal
    Box {
        id: "floor"
        x: 10
        y: 10
        baseZ: 0
        width: 20
        depth: 20
        height: 0.1
    }
    
    // Box con array sin cerrar - ERROR
    Box {
        id: "error2"
        x: 15
        color: [1.0, 0.5, 0.0
        y: 10
    }
    
    // Box normal
    Box {
        id: "box1"
        x: 20
        y: 10
        baseZ: 0.1
        width: 2
        depth: 2
        height: 1.5
    }
    
    // Box con propiedad sin valor - ERROR
    Box {
        id: "error3"
        x:
        y: 10
    }
    
    // Box normal al final
    Box {
        id: "final_box"
        x: 12
        y: 12
        baseZ: 0
        width: 1
        depth: 1
        height: 3
    }
}
