# Support Offset Demonstrations

Progressive series of demonstrations showing the support offset system in action.

## Series Overview

### Demo 1 - Basic Offset
`structure_offset_demo_1.qml`
- Simple beam with center offset
- Introduction to supportOffset concept

### Demo 2 - Multiple Offsets
`structure_offset_demo_2.qml`
- Multiple beams with different offsets
- Comparison visualization

### Demo 3 - T-Beam Structure ⭐ NEW (Uses Repeater)
`structure_offset_demo_3_T_beam.qml`
- T-shaped structure with cross-bars
- **Uses Repeater with array model**
- 14 beams generated dynamically
- Real-world structural example

### Demo 4 - Cantilever
`structure_offset_demo_4_cantilever.qml`
- Cantilever beam structure
- Asymmetric load distribution

### Demo 5 - Pergola
`structure_offset_demo_5_pergola.qml`
- Garden pergola structure
- Multiple cross-beams

### Demo 6 - Bridge
`structure_offset_demo_6_bridge.qml`
- Bridge-like structure
- Long spans with supports

### Demo 7 - Extreme Cases
`structure_offset_demo_7_extremes.qml`
- Edge cases and extreme offsets
- Testing system limits

## Additional Files

- `structure_offset_comparison.qml` - Side-by-side comparison
- `structure_offset_simple_test.qml` - Minimal test case
- `structure_offset_test_minimal.qml` - Ultra-minimal test
- `structure_orientation_demo.qml` - Orientation combinations

## Repeater Integration (Demo 3)

Demo 3 showcases the new Repeater functionality:

```qml
Repeater {
    model: [1.2, 2.4, 3.6, 4.8, 6, 7.2, 8.4,
            9.6, 10.8, 12, 13.2, 14.4, 15.6, 16.8]
    Beam {
        supportOn: cross_bar
        support: modelData      // Uses each array value
        supportOffset: 0.4
        width: 0.1
        height: 0.2
        length: 8
        rotX: -20
    }
}
```

This creates 14 beams at precise positions along the cross-bar.

## Running Examples

```bash
# Run any demo from the root directory
./build/opengl_maze examples/offset_demos/structure_offset_demo_3_T_beam.qml

# Or run them in sequence
for i in {1..7}; do
    ./build/opengl_maze examples/offset_demos/structure_offset_demo_${i}_*.qml
done
```

## Key Concepts

- **supportOffset**: Distance perpendicular to the support axis
- **support**: Distance along the support axis
- **Combination**: Both work together for precise positioning
