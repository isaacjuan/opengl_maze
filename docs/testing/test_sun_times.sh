#!/usr/bin/env fish

# Script para probar diferentes momentos del día con iluminación solar
# Muestra cómo el sol cambia de posición a lo largo del día

echo "=========================================="
echo "  Prueba de Iluminación Solar"
echo "=========================================="
echo ""

set test_times "7.0" "9.0" "12.0" "15.0" "18.0"
set time_names "Amanecer" "Mañana" "Mediodía" "Tarde" "Atardecer"

for i in (seq (count $test_times))
    set hour $test_times[$i]
    set name $time_names[$i]
    
    echo "Probando: $name (hora $hour:00)"
    
    # Crear archivo QML temporal con la hora actual
    cat > /tmp/test_sun_$hour.qml << EOF
Structure {
    id: "test_time_$hour"
    
    Sun {
        year: 2025
        month: 6
        day: 21
        hour: $hour
        latitude: 40.4
        longitude: -3.7
        intensity: 1.0
    }
    
    Box {
        width: 30
        depth: 30
        height: 0.1
        texture: "wall.jpg"
    }
    
    Box {
        x: 11
        y: 11
        baseZ: 0
        width: 1.0
        depth: 1.0
        height: 5.0
        texture: "wall.jpg"
    }
}
EOF
    
    # Ejecutar y mostrar información del sol
    echo ""
    ./opengl_maze /tmp/test_sun_$hour.qml 2>&1 | grep -A 5 "Processing Sun"
    echo ""
    echo "Presiona Ctrl+C para salir, o espera 3 segundos..."
    sleep 3
    killall opengl_maze 2>/dev/null
    echo ""
    echo "=========================================="
    echo ""
end

echo "Prueba completada!"
echo ""
echo "Para probar manualmente:"
echo "  ./opengl_maze ../structure_sun_time.qml"
echo ""
echo "Edita structure_sun_time.qml y cambia 'hour' para ver diferentes momentos."
