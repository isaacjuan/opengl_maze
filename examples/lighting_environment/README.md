# Lighting and Environment Examples

Examples demonstrating the dynamic lighting system with sun position, shadows, and environment configuration.

## Files

### Sun Position
- `structure_sun_simple.qml` - Basic sun configuration
- `structure_sun_demo.qml` - Interactive sun demo
- `structure_sun_time.qml` - Time-of-day simulation
- `sun_examples.qml` - Multiple sun configurations

### Environment
- `structure_environment_demo.qml` - Environment settings overview
- `structure_environment_bright.qml` - Bright environment preset
- `structure_environment_dark.qml` - Dark environment preset
- `test_environment.qml` - Environment testing

### Lighting
- `structure_lighting_demo.qml` - Complete lighting demonstration

## Sun Configuration

```qml
Sun {
    elevation: 60    // Height above horizon (0-90 degrees)
    azimuth: 135     // Compass direction (0-360 degrees)
}
```

### Sun Presets

- **Dawn**: `elevation: 10, azimuth: 90`
- **Noon**: `elevation: 90, azimuth: 0`
- **Afternoon**: `elevation: 60, azimuth: 135`
- **Sunset**: `elevation: 10, azimuth: 270`

## Environment Configuration

```qml
Environment {
    ambientBaseStrength: 0.4    // Base ambient light (0-1)
    skyLightBase: 0.3           // Sky contribution (0-1)
    shadowStrength: 0.5         // Shadow intensity (0-1)
}
```

### Environment Presets

**Bright Day**:
```qml
ambientBaseStrength: 0.6
skyLightBase: 0.5
shadowStrength: 0.3
```

**Overcast**:
```qml
ambientBaseStrength: 0.5
skyLightBase: 0.4
shadowStrength: 0.2
```

**Night**:
```qml
ambientBaseStrength: 0.1
skyLightBase: 0.05
shadowStrength: 0.8
```

## Time Simulation

The `structure_sun_time.qml` example shows how to simulate different times of day by combining sun elevation and azimuth with appropriate environment settings.

## Shadow System

Shadows are calculated based on:
- Sun direction (derived from elevation/azimuth)
- Shadow strength setting
- Object geometry

## See Also

- `DYNAMIC_LIGHTING_SYSTEM.md` - Technical documentation
- `LIGHTING_SYSTEM.md` - Implementation details
- `ENVIRONMENT_SYSTEM.md` - Environment configuration
