# Basic Tests and Simple Examples

Fundamental tests and simple examples for learning the system basics.

## Files

### Getting Started
- `structure_simple.qml` - Simplest possible structure
- `structure_box_test.qml` - Basic box element
- `structure_compact_test.qml` - Compact syntax example
- `test_solid.qml` - Solid geometry test

### Property Bindings
- `structure_bindings_test.qml` - Basic property bindings
- `structure_bindings_demo.qml` - Binding demonstrations
- `structure_extended_bindings_test.qml` - Advanced bindings

### Structural Features
- `structure_children_test.qml` - Parent-child relationships
- `structure_container_test.qml` - Container elements
- `structure_test_anchors.qml` - Anchor system (if implemented)

### Error Handling
- `structure_test_errors.qml` - Error detection test
- `structure_test_multiple_errors.qml` - Multiple error scenarios
- `structure_test_real_error.qml` - Real error case

## Quick Start Guide

### 1. Minimal Structure
```qml
Structure {
    Box {
        width: 2
        height: 2
        depth: 2
    }
}
```

### 2. With Position
```qml
Structure {
    Box {
        x: 5
        y: 5
        baseZ: 0
        width: 2
        height: 2
        depth: 2
    }
}
```

### 3. With ID and Reference
```qml
Structure {
    Box {
        id: "box1"
        width: 2
    }
    
    Box {
        x: box1.bbox.centerX + 3
        width: 2
    }
}
```

### 4. Multiple Elements
```qml
Structure {
    Floor {
        width: 10
        length: 10
    }
    
    Column {
        x: 5
        y: 5
        height: 3
    }
    
    Beam {
        supportOn: column
        support: 3.0
    }
}
```

## Property Binding Examples

See `structure_bindings_test.qml` for comprehensive examples:
- Position bindings
- Size bindings
- Bounding box bindings
- Arithmetic expressions

## Error Messages

The system provides helpful error messages:
- Missing required properties
- Invalid property types
- Undefined references
- Out-of-range values

## Next Steps

After mastering these basics, explore:
1. `../support_system/` - Structural support
2. `../offset_demos/` - Support offsets
3. `../lighting_environment/` - Lighting
4. `../grid_repeater/` - Dynamic generation

## See Also

- `QUICK_START_GUIDE.md` - Complete beginner's guide
- `examples/README.md` - Examples overview
