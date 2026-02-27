// Demo de interacción con ratón
// Objetivos:
// 1. Mostrar raycasting funcionando
// 2. Click cambia propiedades (Color, Rotación)

Structure {
    
    Environment {
        ambientBaseStrength: 0.3
        skyLightBase: 0.4
    }

    Floor {
        width: 10
        depth: 10
        centerX: 5
    }

    // Caja Roja (Cambia a Verde al clickar)
    // Posicionada en X=2.5, Y=0 (Frente a cámara default)
    Box {
        id: clickBox
        x: 2.5
        y: 0
        z: 1
        width: 1
        height: 1
        depth: 1
        color: "red"
        dynamic: true

        MouseArea {
            onClicked: "clickBox.color = green"
        }
    }

    // Caja Azul (rota 45 grados al clickar)
    // Posicionada en X=4.5, Y=0
    Box {
        id: rotateBox
        x: 4.5
        y: 0
        z: 1
        width: 1
        height: 1
        depth: 1
        color: "blue"
        dynamic: true

        MouseArea {
            onClicked: "rotateBox.rotZ = 45"
        }
    }
}
