# Advanced Examples

Complex examples demonstrating multiple features working together.

## Files

### `structure.qml`
The original full-featured structure example.
- Multiple structural elements
- Complex support relationships
- Combined feature usage

### `structure_advanced.qml`
Advanced demonstration of system capabilities.
- Advanced support configurations
- Multiple coordinate systems
- Complex hierarchies

## What Makes These "Advanced"?

These examples combine multiple features:
- Support systems with offset
- Rotation with structural support
- Bounding box bindings
- Dynamic positioning
- Lighting and environment
- Texture application

## Recommended Prerequisites

Before exploring these examples, make sure you understand:

1. **Basic Elements** (`../basic_tests/`)
   - Box, Column, Beam, Floor

2. **Support System** (`../support_system/`)
   - supportOn property
   - support distance
   - supportOffset

3. **Rotation** (`../rotation/`)
   - Rotation axes
   - Rotation around support points

4. **Property Bindings** (`../basic_tests/structure_bindings_*.qml`)
   - Reference other elements
   - Use bbox properties
   - Arithmetic expressions

## Study Approach

1. **Read the file** - Understand the structure
2. **Run it** - See it in action
3. **Modify values** - Experiment with properties
4. **Break it** - Remove elements to understand dependencies
5. **Rebuild it** - Create your own variation

## Creating Your Own Advanced Structures

Tips for building complex structures:

1. **Start simple** - Add one element at a time
2. **Use IDs** - Name all important elements
3. **Test incrementally** - Run after each addition
4. **Use visualization** - Enable `showAxis` and `showSupportPoint`
5. **Comment your code** - Document complex relationships

## Example Advanced Patterns

### Cascading Support
```qml
Column {
    id: "post"
    length: 5
}

Beam {
    id: "beam1"
    supportOn: post
    support: 5.0
}

Beam {
    id: "beam2"
    supportOn: beam1
    support: 3.0
}
```

### Symmetric Structures
```qml
Repeater {
    model: 4
    Column {
        x: 5 + (index * 3)
        y: 5 + (index * 3)
    }
}
```

### Dynamic Sizing
```qml
Box {
    id: "base"
    width: 10
}

Column {
    x: base.bbox.centerX
    height: base.bbox.width / 2
}
```

## See Also

- All other example categories for specific features
- Documentation files in root directory
- `DOCUMENTATION_INDEX.md` for complete documentation
