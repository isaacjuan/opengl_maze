# QML Examples - Organized by Topic

This directory contains all QML example files organized by functionality and features.

## 📁 Directory Structure

### 🔲 `bounding_box/` (9 files)
Examples demonstrating bounding box calculations, visualization, and bindings.
- AABB (Axis-Aligned Bounding Box) system
- Bounding box bindings
- Visual debugging of bounding boxes

### 🔗 `support_system/` (9 files)
Examples of the structural support system with beams and columns.
- Beam-on-beam support
- Support points and offsets
- Rotated support axes
- Support measurement tests

### 🔄 `rotation/` (5 files)
Examples demonstrating 3D rotation functionality.
- Basic rotation tests
- Rotated and stacked cubes
- Rotation with offset
- Container rotation

### ☀️ `lighting_environment/` (9 files)
Examples of lighting system and environment configuration.
- Sun position and time simulation
- Environment ambient lighting
- Shadow strength control
- Day/night cycles

### 🎨 `textures/` (4 files)
Examples using textures and transparency.
- Texture application
- Alpha transparency
- Material properties

### 📐 `offset_demos/` (11 files)
Series of demonstrations of the support offset system.
- Demo 1-7: Progressive complexity
- T-beam structures
- Cantilever beams
- Pergola structures
- Bridge structures

### 📊 `grid_repeater/` (3 files)
Examples using Grid and Repeater components.
- **⭐ NEW**: Repeater with array models and `modelData`
- Grid layout system
- Dynamic element generation

### 🧪 `basic_tests/` (13 files)
Basic functionality tests and simple examples.
- Property bindings
- Children elements
- Error handling tests
- Anchor system tests

### 🚀 `advanced/` (2 files)
Complex and complete structure examples.
- Full feature demonstrations
- Combined systems

## 🎯 Quick Start

### For Beginners
Start with:
1. `basic_tests/structure_simple.qml` - Basic structure
2. `basic_tests/structure_box_test.qml` - Simple box
3. `support_system/structure_simple_support_test.qml` - Support basics

### For Support System
1. `support_system/structure_support_system_demo.qml` - Overview
2. `offset_demos/structure_offset_demo_1.qml` - Offset introduction
3. `support_system/structure_beam_on_beam_test.qml` - Advanced support

### For Lighting
1. `lighting_environment/structure_sun_simple.qml` - Basic sun
2. `lighting_environment/structure_environment_demo.qml` - Environment
3. `lighting_environment/structure_sun_time.qml` - Time simulation

### For Repeater (NEW)
1. `grid_repeater/structure_repeater_array_test.qml` - Array model test
2. `offset_demos/structure_offset_demo_3_T_beam.qml` - Real-world usage

## 📝 Features by Category

### Repeater Component (NEW ⭐)
- **Array models**: `model: [1.5, 2, 2.5, 3]`
- **modelData variable**: Access array values
- **index variable**: Current iteration index
- Dynamic property replacement

### Support System
- `supportOn`: Reference support element
- `support`: Distance along support axis
- `supportOffset`: Asymmetric offset from center
- Rotation around support point
- Rotated axis calculation

### Bounding Box System
- Automatic AABB calculation
- Property bindings: `bbox.width`, `bbox.height`, etc.
- Visual debugging with wireframes
- Support for rotated objects

### Lighting System
- Sun position (elevation, azimuth)
- Environment ambient strength
- Shadow configuration
- Time-of-day simulation

## 🔧 Running Examples

```bash
# From the opengl_maze directory
./build/opengl_maze examples/[category]/[filename].qml

# Example:
./build/opengl_maze examples/offset_demos/structure_offset_demo_3_T_beam.qml
```

## 📚 Documentation

See the main documentation files in the root directory:
- `QUICK_START_GUIDE.md` - Getting started
- `DOCUMENTATION_INDEX.md` - Complete documentation index
- `FINAL_IMPLEMENTATION_COMPLETE.md` - Latest features summary
