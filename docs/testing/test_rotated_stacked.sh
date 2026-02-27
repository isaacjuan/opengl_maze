#!/bin/bash
# Script para ejecutar el ejemplo de cubos rotados apilados

cd /home/juan/Sync/opengl_maze/build

echo "=================================================="
echo "  Ejemplo: Cubos Rotados 45° Apilados"
echo "=================================================="
echo ""
echo "Escena:"
echo "  • Base plana 20x20"
echo "  • Dos cubos rotados 45° en eje X"
echo "  • Apilados usando binding 'top' (con bbox)"
echo "  • Bounding boxes visibles (wireframe blanco)"
echo ""
echo "Controles:"
echo "  V - Vista en planta (ver desde arriba)"
echo "  F - Toggle wireframe"
echo "  L - Toggle sombras"
echo "  ESC - Salir"
echo ""
echo "Verifica:"
echo "  ✓ Los cubos NO se superponen"
echo "  ✓ El segundo cubo está SOBRE el punto más alto"
echo "  ✓ Bounding boxes correctos (consideran rotación)"
echo ""
echo "=================================================="
echo ""

./opengl_maze ../structure_rotated_cubes_stacked.qml
