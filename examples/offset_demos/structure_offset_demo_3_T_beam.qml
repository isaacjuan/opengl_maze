Structure {
    id: "offset_demo_3_T_beam"
    
    Floor {
        id: "floor"
        x: 10
        y: 10
        baseZ: 0
        width: 20
        length: 20
        thickness: 0.1
    }
    
    // ============================================
    // ESTRUCTURA TIPO "T" CON OFFSET CENTRAL
    // ============================================
    
    
        
        Container {
            id: mainContainer
            // property int mirror: modelData <- Not supported
            
            // Aplicar escala X basada en el modelo
            // Si mirror es -1, todo se espeja en X alrededor del origen del contenedor (0,0)
            // Como el centro del piso es (10,10), si queremos espejar respecto al centro del piso,
            // deberíamos mover el contenedor al centro, escalar, y mover los hijos.
            // Pero el usuario pidió "mirror to duplicate".
            // Vamos a asumir espejado respecto al eje X=10 (centro del sitio).
            
            // Truco: Mover al origen (10, 10), escalar, y los hijos relativos a eso.
            // Pero los hijos tienen coordenadas absolutas (ej x: 8).
            // Si escalamos el contenedor, las posiciones de los hijos también se escalan.
            // x=8 -> x=-8.
            // Si el pivote es x=0, -8 queda lejos.
            // Queremos x=8 -> x=12 (espejado respecto a 10).
            // Mathematics: x' = center + (x - center) * scale.
            // Esto es transformación local.
            
            // Solución simple: Poner el contenedor en x=10, y=10.
            // Restar 10 a los hijos para que sean locales al centro.
            // Pero eso requiere editar todos los hijos.
            
            // Solución "Lazy": Dejar hijos como están, usar "scaleX: -1" y "x: 20" para compensar?
            // x' = x * -1. 
            // Si x=8, x'=-8. Queremos 12. Offset = 20.
            // Si x=12, x'=-12. Queremos 8. Offset = 20.
            // Entonces: scaleX: -1, x: 20.
            
            //x: modelData == -1 ? 20 : 0
            //scaleX: modelData
            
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
    
    
    Sun {
        elevation: 60
        azimuth: 135
    }
    
    Environment {
        ambientBaseStrength: 0.4
        skyLightBase: 0.3
        shadowStrength: 0.5
    }
}
