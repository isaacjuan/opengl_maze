# Rotation Examples

Examples demonstrating 3D rotation functionality with various axes and combinations.

## Files

### Basic Rotation
- `structure_rotation_test.qml` - Basic rotation tests (rotX, rotY, rotZ)

### Stacked Cubes
- `structure_rotated_cubes_fixed.qml` - Fixed rotation with stacking
- `structure_rotated_cubes_stacked.qml` - Multiple rotated and stacked cubes

### Advanced
- `structure_rotation_offset_test.qml` - Rotation combined with offset
- `test_container_rotation.qml` - Container rotation tests

## Rotation Axes

```qml
Box {
    rotX: 45    // Rotate around X axis (pitch)
    rotY: 30    // Rotate around Y axis (yaw)
    rotZ: 60    // Rotate around Z axis (roll)
}
```

## Rotation Order

Rotations are applied in the order: Z → Y → X (same as OpenGL)

## Rotation Around Support Point

When an element has a `supportOn` property, rotations are applied **around the support point** instead of the element's center:

```qml
Beam {
    supportOn: column
    support: 4.0
    rotX: -20    // Rotates around support point
}
```

This creates physically correct structural behavior.

## Coordinate System

- **X**: Horizontal (left-right)
- **Y**: Horizontal (front-back)  
- **Z**: Vertical (up-down)

## See Also

- `ROTATION_SYSTEM.md` - Technical documentation
- `ROTATION_AROUND_SUPPORT_POINT.md` - Support point rotation details
- `CAMBIOS_ROTACION_3D.md` - 3D rotation implementation
