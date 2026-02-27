# Coordinate System Documentation

## Overview
The project now uses an intuitive coordinate system standard in architecture and many 3D applications.

## Coordinate Convention

### NEW SYSTEM (Current)
- **X-axis**: Horizontal axis 1 (left-right)
- **Y-axis**: Horizontal axis 2 (front-back) 
- **Z-axis**: Vertical axis (up-down / height)

Think of X,Y as the floor plan when viewing from above, and Z as the height/elevation.

### OLD SYSTEM (Deprecated)
- **X-axis**: Horizontal axis 1
- **Z-axis**: Horizontal axis 2
- **Y-axis**: Vertical axis

## QML Property Changes

### Floor
- **OLD**: `y: 0` (vertical position)
- **NEW**: `z: 0` (vertical position)

### Column
- **Horizontal position**:
  - **OLD**: `x: 5, z: 10` (position on floor)
  - **NEW**: `x: 5, y: 10` (position on floor)
- **Vertical base**:
  - **OLD**: `baseY: 0` (base height)
  - **NEW**: `baseZ: 0` (base height)

### Beam
- **Horizontal position**:
  - **OLD**: `x: 10, z: 5` 
  - **NEW**: `x: 10, y: 5`
- **Vertical position**:
  - **OLD**: `y: 3.0` (height)
  - **NEW**: `z: 3.0` (height)

### Grid
- **Horizontal grid position**:
  - **OLD**: `x: 2.0, z: 2.0`
  - **NEW**: `x: 2.0, y: 2.0`

## Dimension Properties
These remain unchanged but their interpretation is clearer:

- **width**: Size along X-axis (horizontal)
- **depth**: Size along Y-axis (horizontal)
- **height**: Size along Z-axis (vertical)

## Example Conversions

### Before (OLD system):
```qml
Floor {
    y: 0
    thickness: 0.05
}

Column {
    x: 5
    z: 10
    baseY: 0
    height: 3.0
}

Beam {
    x: 10
    y: 2.5
    z: 10
}
```

### After (NEW system):
```qml
Floor {
    z: 0  // Floor height
    thickness: 0.05
}

Column {
    x: 5      // Horizontal position X
    y: 10     // Horizontal position Y
    baseZ: 0  // Base height
    height: 3.0
}

Beam {
    x: 10     // Horizontal X
    y: 10     // Horizontal Y
    z: 2.5    // Height
}
```

## Implementation Details

All updated files:
- `src/StructureBuilder.cpp` - All process* methods updated
- `structure_grid.qml` - 5x5 grid example
- `structure_grid_simple.qml` - 3x3 grid example
- `structure_advanced.qml` - 4x4 grid with perimeter beams
- `structure_simple.qml` - 4 manual columns
- `structure_textures.qml` - Example with per-element textures

## Benefits
1. **Intuitive**: X,Y represent the floor plan (like looking down from above)
2. **Standard**: Matches convention in Unity, Blender, AutoCAD, and many other 3D tools
3. **Clear**: Height/elevation is always Z, making vertical positioning obvious
4. **Architectural**: Natural for building/structure design where floor plans are X,Y
