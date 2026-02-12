# Description
"So Long" is a basic 2D game made using the MiniLibX Graphics Library. It is an introductory project in graphics programming, emphasising on the implementations of textures and images that will be displayed onto the screen. This project's learning outcome is for the students to become familiarised with window management, hooks and events, sprites and maps and the MiniLibX Graphics Library for future projects.

The game can either be in a top-down or platformer format, with the premise being that the player has to collect all of the items scattered all over the map before making their way to the exit. The exit will only be accessible once all collectibles have been obtained.

# Project Requirements
### Map Validation
Any map is considered valid as long as it follows these specific rules:

1. The map's file extension is **`.ber`**.
2. It contains the following objects:

|   Character   |         Object        |
|---------------|-----------------------|
|   1           |   Wall                |
|   0           |   Empty Space         |
|   C           |   Collectable         |
|   E           |   Exit                |
|   P           |   Starting Position   |

3. The map must be rectangular, surrounded by 1.
4. It must contain only **ONE** exit and player, and at least one collectible.

### Example
```
1111111111111111111
1E10000010C00100C01
1010000C10000100001
1011011110000110011
1000000000000000001
1111111000000000001
1000001000000000001
10C0001000000000001
1000000000000000001
1111111000000000001
1000000000000000001
1P0000C000000000001
1111111111111111111
```
<div align="center">
  <img src="screenshot/example.png" width="500" height="500">
</div>

### Controls
The player must be able to move with either the **WASD** or arrow keys.
> [!CAUTION]
> The player should not be able to walk into walls.

The player must be able to exit the game properly with the **ESC** button or by clicking **X** on the window's tab.

### Installation

For a detailed explaination about the installation process, check out Codam's [MLX42](https://github.com/codam-coding-college/MLX42) website!

> [!NOTE]
> I recommend that you check out the library's GitHub beforehand to make sure you have the necessary dependencies on your device.
> If you are on macOS and your system does not have GLFW nor CMake, I recommend you use brew to install them (More details [here](https://github.com/codam-coding-college/MLX42?tab=readme-ov-file#for-macos)).

To install it, just copy and paste the provided commands
into the terminal inside the main **`/so-long`** folder below:

**Linux & macOS**
```
git clone https://github.com/codam-coding-college/MLX42.git
cd MLX42
cmake -B build
cmake --build build
```

The output library file is called **`libmlx42.a`** and is located in the build folder.

### Launching the Game

```
make # Compile the project with make
```

To launch the game, run **`./so_long`** followed by the map:

```
# Test valid maps
./so_long maps/valid/...

# Test invalid maps
./so_long maps/error/...
```

Feel free to create your own map too (Remember to make it in a **`.ber`** file)!

# MLX42 Documentation
* https://github.com/codam-coding-college/MLX42/blob/master/include/MLX42/MLX42.h
