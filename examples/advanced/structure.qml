// Ejemplo de estructura definida con lenguaje tipo QML
Structure {
    id: "warehouse"
    width: 20
    depth: 20
    
    // Modelo de datos para las posiciones de columnas
    ListModel {
        id: columnPositions
        // Generado dinámicamente por el Repeater
    }
    
    // Piso
    Floor {
        id: mainFloor
        anchors.fill: parent
        thickness: 0.05
        y: 0
    }
    
    // Columnas usando Repeater
    Repeater {
        model: 12
        delegate: Column {
            x: -1.0 + (21.0 * index / 11)
            z: -1.0
            width: 0.3
            depth: 0.3
            height: 2.0
            baseY: 0
        }
    }
    
    // Segunda fila de columnas (lado trasero)
    Repeater {
        model: 12
        delegate: Column {
            x: -1.0 + (21.0 * index / 11)
            z: 21.0
            width: 0.3
            depth: 0.3
            height: 2.0
            baseY: 0
        }
    }
    
    // Columnas centrales (cada 2)
    Repeater {
        model: 6
        delegate: Column {
            visible: index % 1 == 0  // Todos visibles, cambiar a % 2 para cada 2
            x: -1.0 + (21.0 * (index * 2) / 11)
            z: 10.0
            width: 0.3
            depth: 0.3
            height: 2.0
            baseY: 0
        }
    }
    
    // Cumbrero (viga horizontal en la cima)
    Beam {
        id: ridgeBeam
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.top: parent.top
        x: 10.0
        y: 5.5
        z: 10.0
        width: 22.0
        height: 0.2
        depth: 0.1
        orientation: "horizontal-x"
    }
    
    // Vigas inclinadas (cerchas) usando Repeater
    Repeater {
        model: 12
        delegate: Row {
            spacing: 0
            
            // Viga frontal (subiendo)
            Rafter {
                x: -1.0 + (21.0 * index / 11)
                startY: 2.0
                startZ: -1.0
                endY: 5.5
                endZ: 10.0
                width: 0.1
                depth: 0.2
            }
            
            // Viga trasera (bajando)
            Rafter {
                x: -1.0 + (21.0 * index / 11)
                startY: 5.5
                startZ: 10.0
                endY: 2.0
                endZ: 21.0
                width: 0.1
                depth: 0.2
            }
        }
    }
    
    // Configuración de iluminación
    Light {
        type: "directional"
        position: [10.0, 20.0, 15.0]
        color: [1.0, 0.98, 0.9]
        direction: [0.3, 1.0, 0.8]
    }
    
    // Configuración de ambiente
    Environment {
        skyColor: [0.53, 0.81, 0.92]
    }
}
