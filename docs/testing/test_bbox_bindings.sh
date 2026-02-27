#!/bin/bash

echo "==================================================================="
echo "TEST: Sistema de Bindings con Bounding Box"
echo "==================================================================="
echo ""
echo "Este test demuestra que los bindings (left, right, front, back, top, bottom)"
echo "ahora usan automáticamente el bounding box calculado con rotaciones."
echo ""
echo "Qué observar:"
echo "  1. Caja central rotada 45° en Z con bounding box visible (líneas verdes)"
echo "  2. 4 cajas alrededor (left, right, front, back) SIN superposición"
echo "  3. Caja superior apilada sobre el punto más alto del bbox"
echo "  4. Caja con rotación múltiple (30°X, 20°Y, 45°Z) con bbox visible"
echo "  5. Caja sobre la rotación múltiple SIN superposición"
echo ""
echo "Controles:"
echo "  - V: Toggle vista en planta (top-down)"
echo "  - L: Toggle sombras"
echo "  - F: Toggle wireframe"
echo "  - Mouse: Rotar cámara"
echo "  - WASD: Mover cámara"
echo "  - Q/E: Subir/bajar"
echo ""
echo "Presiona ENTER para iniciar..."
read

cd "$(dirname "$0")/build"
./opengl_maze ../structure_bbox_bindings_test.qml

echo ""
echo "Test completado."
