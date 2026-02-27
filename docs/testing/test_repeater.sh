#!/bin/bash
# Script de prueba para ejemplos con Repeater
# Fecha: 22 de Diciembre de 2024

echo "========================================="
echo "Pruebas de Repeater con Arrays"
echo "========================================="
echo ""

cd "$(dirname "$0")"

if [ ! -f "build/opengl_maze" ]; then
    echo "❌ Error: ejecutable no encontrado"
    echo "Ejecuta: cd build && cmake .. && make"
    exit 1
fi

echo "✅ Ejecutable encontrado"
echo ""

# Test 1: Demo de offset con Repeater
echo "📦 Test 1: T-Beam con Repeater (14 vigas)"
echo "Archivo: examples/offset_demos/structure_offset_demo_3_T_beam.qml"
echo "Características:"
echo "  - Array model con 14 valores"
echo "  - modelData para posición de apoyo"
echo "  - Estructura tipo pérgola"
echo ""
echo "Presiona Enter para ejecutar (Ctrl+C para saltar)..."
read

./build/opengl_maze examples/offset_demos/structure_offset_demo_3_T_beam.qml

echo ""
echo "========================================="
echo ""

# Test 2: Test simple de Repeater
echo "📦 Test 2: Repeater Array Test"
echo "Archivo: examples/grid_repeater/structure_repeater_array_test.qml"
echo ""

if [ -f "examples/grid_repeater/structure_repeater_array_test.qml" ]; then
    echo "Presiona Enter para ejecutar (Ctrl+C para saltar)..."
    read
    ./build/opengl_maze examples/grid_repeater/structure_repeater_array_test.qml
else
    echo "⚠️  Archivo no encontrado - saltando"
fi

echo ""
echo "========================================="
echo ""

# Test 3: Grid simple
echo "📦 Test 3: Grid Simple (comparación)"
echo "Archivo: examples/grid_repeater/structure_grid_simple.qml"
echo ""

if [ -f "examples/grid_repeater/structure_grid_simple.qml" ]; then
    echo "Presiona Enter para ejecutar (Ctrl+C para terminar)..."
    read
    ./build/opengl_maze examples/grid_repeater/structure_grid_simple.qml
else
    echo "⚠️  Archivo no encontrado - saltando"
fi

echo ""
echo "========================================="
echo "✅ Pruebas completadas"
echo "========================================="
echo ""
echo "Documentación:"
echo "  - examples/grid_repeater/README.md"
echo "  - REPEATER_ARRAY_IMPLEMENTATION.md"
echo "  - examples/README.md"
echo ""
