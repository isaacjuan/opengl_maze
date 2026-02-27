# Texture and Transparency Examples

Examples demonstrating texture application and alpha transparency.

## Files

- `structure_textures.qml` - Basic texture application
- `structure_textures2.qml` - Advanced texture examples
- `structure_transparency_test.qml` - Transparency testing
- `structure_alpha_simple.qml` - Simple alpha channel demo

## Texture Application

```qml
Box {
    width: 2
    height: 2
    depth: 2
    texture: "textures/wood.jpg"
}
```

### Available Textures

Common texture paths:
- `textures/wood.jpg` - Wood grain
- `textures/brick.jpg` - Brick pattern
- `textures/metal.jpg` - Metal surface
- `textures/concrete.jpg` - Concrete texture

## Transparency

```qml
Box {
    texture: "textures/glass.jpg"
    alpha: 0.5    // 0.0 = fully transparent, 1.0 = fully opaque
}
```

### Alpha Values

- `1.0` - Fully opaque (default)
- `0.8` - Slightly transparent
- `0.5` - Semi-transparent
- `0.3` - Mostly transparent
- `0.0` - Fully transparent (invisible)

## Combined Usage

```qml
Box {
    texture: "textures/brick.jpg"
    alpha: 0.7
    // Semi-transparent brick wall
}
```

## Rendering Order

Transparent objects are rendered after opaque objects to ensure correct blending.

## Texture Coordinates

Textures are automatically mapped to object surfaces using UV coordinates. The system handles:
- Proper scaling
- Aspect ratio preservation
- Seamless tiling (if texture supports it)

## See Also

- OpenGL texture documentation
- `examples/basic_tests/` for combined feature examples
