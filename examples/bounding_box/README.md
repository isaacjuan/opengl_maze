# Bounding Box Examples

Examples demonstrating the automatic bounding box calculation and visualization system.

## Features

- **Automatic AABB**: Axis-Aligned Bounding Box calculation
- **Property bindings**: Access bbox dimensions in QML
- **Visual debugging**: Wireframe visualization
- **Rotation support**: Correct AABB for rotated objects

## Files

### Basic Examples
- `bbox_example_simple.qml` - Simple bounding box usage
- `simple_bounding_box_test.qml` - Minimal test
- `test_bounding_box_simple.qml` - Another simple test

### Visualization
- `bbox_demo.qml` - Interactive demo with visualization
- `bbox_visible_demo.qml` - Visual debugging demo

### Bindings
- `structure_bbox_bindings_test.qml` - Property binding tests
- `structure_bounding_box_test.qml` - Complete binding example

### Debugging
- `test_bbox_debug.qml` - Debug output test
- `test_bbox_simple.qml` - Simple debug test

## Property Bindings

Access bounding box properties in QML:

```qml
Box {
    id: "myBox"
    width: 2
    height: 3
    depth: 4
}

// Use bbox properties
AnotherBox {
    x: myBox.bbox.centerX
    y: myBox.bbox.centerY
    width: myBox.bbox.width + 1
}
```

## Available Properties

- `bbox.width` - Width of bounding box
- `bbox.height` - Height of bounding box  
- `bbox.depth` - Depth of bounding box
- `bbox.centerX` - X coordinate of center
- `bbox.centerY` - Y coordinate of center
- `bbox.centerZ` - Z coordinate of center
- `bbox.minX`, `bbox.maxX` - X bounds
- `bbox.minY`, `bbox.maxY` - Y bounds
- `bbox.minZ`, `bbox.maxZ` - Z bounds

## Rotation Handling

The system correctly calculates AABB for rotated objects by transforming all 8 vertices and finding the axis-aligned bounds.

## See Also

- `BOUNDING_BOX_SYSTEM.md` - Technical documentation
- `BBOX_BINDINGS_SYSTEM.md` - Binding implementation details
