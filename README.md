# Pong Game

A classic Pong game built with C++ , SFML and TGUI. Made this in about 3 hours as a quick project.

## Features

- Play against an AI bot
- Three difficulty levels (Easy, Medium, Hard)
- Menu system with pause functionality
- First to 5 points wins
- Score tracking

## Controls

- **W/S** - Move paddle up/down
- **ESC** - Pause game

## Libraries Used

- SFML 3.0 - Graphics and window management
- TGUI 1.x - UI components

## Building

This project uses the Zig build system.

### Prerequisites

**Install Zig:**
- Download from [ziglang.org/download](https://ziglang.org/download/)
- Or use your package manager:
  - Linux: See [Zig installation guide](https://github.com/ziglang/zig/wiki/Install-Zig-from-a-Package-Manager)

**Install Dependencies:**

You need to have SFML 3.0+ and TGUI 1.x installed on your system.


**Linux (Ubuntu/Debian):**
```bash
sudo apt-get install libsfml-dev libtgui-dev
```

**Arch Linux:**
```bash
sudo pacman -S sfml tgui
```

### Build and Run

```bash
# Build the project
zig build

# Run the game
zig build run

# Or run the executable directly
./zig-out/bin/pong
```

## License

See LICENSE file.
