# Support System Examples

Examples demonstrating the structural support system with beams, columns, and advanced support features.

## Key Features

- **Beam-on-beam support**: Beams can support other beams
- **Support offset**: Asymmetric positioning along beam length
- **Rotated axes**: Correct calculation when support element is rotated
- **Support points**: Visual debugging of support positions

## Files

### Basic Support
- `structure_simple_support_test.qml` - Basic supportOn usage
- `structure_support_on_test.qml` - Support reference system
- `structure_support_system_demo.qml` - Complete support overview

### Advanced Support
- `structure_beam_on_beam_test.qml` - Cascade of beams supporting beams
- `structure_rotated_support_test.qml` - Support on rotated elements
- `structure_complete_support_demo.qml` - All features combined

### Support Offset
- `structure_support_offset_demo.qml` - Offset demonstrations
- `structure_support_measurement_test.qml` - Measurement system

### Visualization
- `structure_axis_test.qml` - Axis and support point visualization

## Key Properties

```qml
Beam {
    supportOn: vertical_post  // Element providing support
    support: 5.0              // Distance along support axis (0 to length)
    supportOffset: 0.4        // Offset perpendicular to axis
    showAxis: true            // Show local axes
    showSupportPoint: true    // Show support point indicator
}
```

## Important Notes

### Rotation Around Support Point
When a beam has a `supportOn` property, rotations (rotX, rotY, rotZ) are applied **around the support point**, not the beam's center. This creates physically correct behavior.

### Rotated Support Axes
When the support element is rotated, the system correctly calculates the rotated axis to determine the support point position.

## See Also

- `../offset_demos/` - Series of offset demonstrations
- `BEAM_ON_BEAM_SUPPORT.md` - Technical documentation
- `ROTATED_AXIS_SUPPORT.md` - Rotated axis calculations
