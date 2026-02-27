# Repeater with Array Models ⭐ NEW

This directory contains examples of Grid and Repeater components, including the new array model functionality.

## Files

### `structure_repeater_array_test.qml`
Test file for the new Repeater array model feature.
- Demonstrates `model: [1.5, 2, 2.5, 3]` syntax
- Shows `modelData` variable usage
- Tests `index` variable replacement

### `structure_grid.qml`
Complete Grid layout example with multiple elements.

### `structure_grid_simple.qml`
Simple Grid layout demonstration.

## New Repeater Features

### Array Models
```qml
Repeater {
    model: [1.5, 2, 2.5, 3]
    Beam {
        support: modelData  // Will be 1.5, 2, 2.5, 3
    }
}
```

### Index Variable
```qml
Repeater {
    model: 5
    Box {
        x: index * 2  // Will be 0, 2, 4, 6, 8
    }
}
```

### Combined Usage
```qml
Repeater {
    model: [1.2, 2.4, 3.6, 4.8]
    Beam {
        id: "beam_${index}"  // beam_0, beam_1, beam_2, beam_3
        support: modelData    // 1.2, 2.4, 3.6, 4.8
        width: 0.1
    }
}
```

## Real-World Example

See `../offset_demos/structure_offset_demo_3_T_beam.qml` for a practical use case:
- Creates 14 beams along a cross-bar
- Each beam at different support positions
- Uses array model for precise positioning

## Running Examples

```bash
cd /home/juan/Sync/opengl_maze
./build/opengl_maze examples/grid_repeater/structure_repeater_array_test.qml
```
