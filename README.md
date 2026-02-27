# OpenGL 3D Structure Viewer

A powerful 3D rendering system for wooden structures with QML-like declarative syntax. Built with OpenGL 3.3+, GLFW, and GLEW.

## 🌟 Features

### Core Rendering
- **Modern OpenGL 3.3+**: Shaders and modern rendering pipeline
- **First-Person Camera**: WASD movement and mouse look
- **Dynamic Lighting**: Sun position, shadows, and environment configuration
- **Texture Mapping**: Multiple texture support with transparency
- **High Performance**: Optimized rendering with unlimited FPS

### Structure System
- **QML-like Syntax**: Declarative structure definition
- **Structural Elements**: Beams, Columns, Floors, Boxes
- **Support System**: Beam-on-beam support with offsets
- **Rotation System**: 3D rotation around support points
- **Bounding Boxes**: Automatic AABB calculation with property bindings

### Dynamic Generation
- **Repeater Component**: Generate multiple elements dynamically
- **Array Models**: Use arrays as data sources
- **Property Bindings**: Reference other elements' properties
- **Grid Layouts**: Organize elements in grids

### Visualization & Debug
- **Axis Indicators**: Show local coordinate systems
- **Support Points**: Visual debugging of support positions
- **Bounding Box Wireframes**: Debug AABB calculations
- **FPS Counter**: Real-time performance monitoring

## 🚀 Quick Start

### Example Structure

```qml
Structure {
    Floor {
        width: 20
        length: 20
    }
    
    Column {
        id: "post"
        x: 10
        y: 10
        length: 5
    }
    
    Beam {
        supportOn: post
        support: 5.0
        supportOffset: 0.4
        length: 8
    }
    
    Repeater {
        model: [1.5, 2.5, 3.5, 4.5]
        Beam {
            supportOn: post
            support: modelData
            length: 6
        }
    }
}
```

### Running

```bash
./build/opengl_maze examples/offset_demos/structure_offset_demo_3_T_beam.qml
```

## 📋 Controls

- **W/A/S/D**: Move forward/left/backward/right
- **Mouse**: Look around
- **ESC**: Exit

## Dependencies

- OpenGL 3.3+
- GLFW3
- GLEW
- GLM (OpenGL Mathematics)
- CMake 3.20+

## Building

### Ubuntu/Debian

Install dependencies:
```bash
sudo apt install build-essential cmake libglfw3-dev libglew-dev libglm-dev
```

Build:
```bash
mkdir build
cd build
cmake ..
cmake --build .
./opengl_maze
```

### Arch Linux

Install dependencies:
```bash
sudo pacman -S base-devel cmake glfw glew glm
```

Build:
```bash
mkdir build
cd build
cmake ..
cmake --build .
./opengl_maze
```

## 📁 Project Structure

```
opengl_maze/
├── src/                      # C++ source code
│   ├── main.cpp             # Main application
│   ├── QMLParser.h/cpp      # QML structure parser
│   ├── StructureBuilder.h/cpp # Structure building system
│   ├── Camera.h/cpp         # Camera controller
│   ├── SunCalculator.h/cpp  # Lighting system
│   └── ...
├── shaders/                 # GLSL shaders
│   ├── basic.vert/frag      # Main rendering shaders
│   ├── shadow.vert/frag     # Shadow mapping
│   └── ...
├── examples/                # 📚 QML example files (65+ files)
│   ├── README.md           # Examples documentation
│   ├── basic_tests/        # 🧪 Basic examples (13 files)
│   ├── support_system/     # 🔗 Support demos (9 files)
│   ├── offset_demos/       # 📐 Offset series (11 files)
│   ├── grid_repeater/      # 📊 Repeater examples (3 files)
│   ├── rotation/           # 🔄 Rotation demos (5 files)
│   ├── lighting_environment/ # ☀️ Lighting (9 files)
│   ├── bounding_box/       # 🔲 BBox examples (9 files)
│   ├── textures/           # 🎨 Texture demos (4 files)
│   └── advanced/           # 🚀 Advanced (2 files)
├── docs/                    # 📖 Complete documentation (50+ files)
│   ├── README.md           # Documentation index
│   ├── core_systems/       # System documentation
│   ├── implementations/    # Implementation details
│   ├── support_system/     # Support system docs
│   ├── summaries/          # Feature summaries
│   ├── testing/            # Test documentation
│   ├── visual_systems/     # Visual features
│   └── images/             # Screenshots and diagrams
│       ├── screenshots/    # 11 screenshots
│       └── diagrams/       # 2 technical diagrams
├── assets/                  # Texture files
├── build/                   # Build output
├── CMakeLists.txt          # Build configuration
├── QUICK_START_GUIDE.md    # 📘 Beginner's guide
└── README.md               # This file
```

## 🎯 Documentation

### For Beginners
- **[QUICK_START_GUIDE.md](QUICK_START_GUIDE.md)** - Start here!
- **[examples/README.md](examples/README.md)** - 65+ example files organized by topic
- **[examples/basic_tests/](examples/basic_tests/)** - Simple examples to learn the basics

### For Developers
- **[docs/README.md](docs/README.md)** - Complete documentation index (50+ documents)
- **[docs/core_systems/](docs/core_systems/)** - System architecture
- **[docs/implementations/](docs/implementations/)** - Implementation details
- **[docs/support_system/](docs/support_system/)** - Support system documentation

### Key Features Documentation
- **Repeater with Arrays** ⭐ NEW - `docs/implementations/REPEATER_ARRAY_IMPLEMENTATION.md`
- **Support System** - `docs/support_system/BEAM_ON_BEAM_SUPPORT.md`
- **Rotated Axes** - `docs/support_system/ROTATED_AXIS_SUPPORT.md`
- **Bounding Boxes** - `docs/core_systems/BOUNDING_BOX_SYSTEM.md`
- **Lighting** - `docs/core_systems/LIGHTING_SYSTEM.md`

### Visual Documentation
- **[docs/images/screenshots/](docs/images/screenshots/)** - 11 screenshots showing features
- **[docs/images/diagrams/](docs/images/diagrams/)** - Technical diagrams

## 📊 Examples by Category

- **Basic Tests** (13 files) - Learn the fundamentals
- **Support System** (9 files) - Beam-on-beam support
- **Offset Demos** (11 files) - Support offset series
- **Grid & Repeater** (3 files) - Dynamic generation ⭐ NEW
- **Rotation** (5 files) - 3D rotation examples
- **Lighting** (9 files) - Sun and environment
- **Bounding Box** (9 files) - AABB system
- **Textures** (4 files) - Texture and transparency
- **Advanced** (2 files) - Complex structures

## 🆕 Latest Features (December 2024)

### Repeater with Array Models ⭐
```qml
Repeater {
    model: [1.5, 2, 2.5, 3]
    Beam {
        support: modelData  // Uses array values
        supportOffset: 0.4
    }
}
```

### Rotated Support Axes
The system now correctly calculates support points when the supporting element is rotated.

### Rotation Around Support Points
Beams with `supportOn` rotate around their support point, not their center.

## ⚡ Performance

The application runs with V-Sync disabled for unlimited frame rates:
- **500-1000+ FPS** on mid-range GPUs
- **1000-2000+ FPS** on high-end GPUs
- Optimized for real-time structural visualization

## 🤝 Contributing

Feel free to:
- Add new example structures
- Improve documentation
- Report issues
- Suggest features

## 📄 License

Free to use and modify.

---

**Quick Links:**
- 📘 [Quick Start Guide](QUICK_START_GUIDE.md)
- 📚 [Examples Directory](examples/README.md)
- 📖 [Complete Documentation](docs/README.md)
- 🖼️ [Screenshots](docs/images/screenshots/)

