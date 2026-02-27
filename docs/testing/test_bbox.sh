#!/bin/bash
# Script para verificar los cálculos de bounding box

echo "=== TEST DE BOUNDING BOX ==="
echo ""
echo "Para un cubo de 1x1x1:"
echo "- Sin rotación: boundWidth=1.0, boundDepth=1.0, boundHeight=1.0"
echo "- Rotado 45° en Y: boundWidth=sqrt(2)≈1.414, boundDepth=sqrt(2)≈1.414, boundHeight=1.0"
echo "- Rotado 45° en X: boundWidth=1.0, boundDepth=sqrt(2)≈1.414, boundHeight=sqrt(2)≈1.414"
echo "- Rotado 45° en Z: boundWidth=sqrt(2)≈1.414, boundDepth=1.0, boundHeight=sqrt(2)≈1.414"
echo ""
echo "sqrt(2) = $(python3 -c 'import math; print(math.sqrt(2))')"
echo ""
echo "Ejecutando programa para verificación visual..."
cd /home/juan/Sync/opengl_maze/build
timeout 5 ./opengl_maze test_bounding_box_simple.qml &
PID=$!
sleep 3
echo "Programa ejecutándose (PID: $PID). Presiona Ctrl+C para salir."
wait $PID 2>/dev/null
