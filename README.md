# Unreal Engine 3D Character Controller

A comprehensive third-person character controller built in Unreal Engine 5 using C++. This project demonstrates advanced character movement mechanics, camera systems, and interaction frameworks suitable for modern game development.

![Unreal Engine](https://img.shields.io/badge/Unreal%20Engine-5.4-blue)
![C++](https://img.shields.io/badge/C++-17-red)
![Platform](https://img.shields.io/badge/Platform-Windows-lightgrey)

## Features

### 🎮 Enhanced Movement System
- **Multi-speed locomotion**: Walk, run, and crouch with smooth transitions
- **Responsive jumping**: Configurable jump height with air control
- **Smooth camera follow**: Third-person camera with customizable boom arm
- **Mouse look**: Full 360-degree camera control with sensitivity settings

### 🔧 Interaction System
- **Line trace detection**: Real-time object detection for interactions
- **Debug visualization**: Visual feedback for interaction ranges
- **Extensible framework**: Easy to add new interactable objects

### ⚙️ Technical Implementation
- **Blueprint-exposed properties**: Runtime tweaking of movement parameters
- **Modular architecture**: Clean separation of concerns
- **Performance optimized**: Efficient tick functions and collision detection
- **Professional code structure**: Well-commented, maintainable C++ code

## Getting Started

### Prerequisites
- Unreal Engine 5.4 or later
- Visual Studio 2022 with C++ support
- Windows 10/11

### Installation
1. Clone this repository:
   ```bash
   git clone https://github.com/yourusername/Unreal-3D-CharacterController.git
   ```
2. Open `U3DCharacterCtrl.uproject` in Unreal Engine
3. Compile the project (Build → Compile)
4. Play in editor to test the character controller

### Controls
- **WASD**: Move forward/backward and strafe
- **Mouse**: Look around
- **Shift**: Run/Sprint
- **Ctrl**: Crouch
- **Space**: Jump
- **E**: Interact with objects (when in range)

## Code Structure

### Core Classes
- **`ACustomCharacterController`**: Main character class with movement and camera logic
- Enhanced movement component integration
- Blueprint-callable functions for runtime modifications

### Key Features Implementation
```cpp
// Movement speed configuration
UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
float WalkSpeed = 300.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
float RunSpeed = 600.0f;

// Interaction system
void CheckForInteractables();
void Interact();
```

## Configuration

All movement parameters can be adjusted in the Blueprint editor:
- **Walk Speed**: Base movement speed (default: 300)
- **Run Speed**: Sprint movement speed (default: 600)
- **Crouch Speed**: Crouched movement speed (default: 150)
- **Jump Height**: Jump velocity (default: 600)
- **Mouse Sensitivity**: Camera rotation sensitivity (default: 1.0)
- **Interaction Distance**: Range for object interaction (default: 200)

## Development Roadmap

- [ ] Advanced animation blueprints integration
- [ ] Parkour system (wall running, climbing)
- [ ] Multiplayer networking support
- [ ] Advanced physics interactions
- [ ] Save/load system for character settings

## Technical Details

### Architecture
- **Component-based design**: Leverages Unreal's component system
- **Event-driven interactions**: Clean separation between input and actions
- **Memory efficient**: Proper object lifecycle management
- **Thread-safe operations**: Careful handling of tick functions

### Performance Considerations
- Line traces are performed only when needed
- Debug rendering is editor-only
- Efficient collision queries
- Optimized for 60+ FPS gameplay

## Contributing

This project is part of a game development portfolio. Suggestions and improvements are welcome!

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## Acknowledgments

- Built with Unreal Engine 5
- Inspired by modern third-person action games
- Part of a comprehensive game development portfolio

---

**Portfolio Project**: This character controller demonstrates proficiency in:
- Unreal Engine C++ development
- Game architecture and design patterns
- Performance optimization
- Professional code documentation
- Version control with Git
