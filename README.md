# Kitty - Virtual Cat Simulator 🐱

A delightful command-line virtual pet simulator where you take care of your own digital kitty! Watch your cat's moods change, keep them happy and healthy, and enjoy ASCII art representations of different cat behaviors.

## Features

- **Interactive Pet Care**: Feed, pet, play with, and groom your virtual cat
- **Dynamic Cat States**: Your cat will sleep, eat, play, hunt, groom, and purr based on their needs
- **Real-time Status Tracking**: Monitor happiness, hunger, energy, and cleanliness levels
- **Charming ASCII Art**: Different visual representations for each cat state
- **Autonomous Behavior**: Your cat will act independently based on their current needs
- **Customizable Names**: Give your cat a personalized name when starting the game

## Installation

### Prerequisites
- GCC compiler
- Make utility

### Building from Source

1. Clone the repository:
   ```bash
   git clone https://github.com/Tortured-Metaphor/kitty.git
   cd kitty
   ```

2. Compile the program:
   ```bash
   make
   ```

3. (Optional) Install system-wide:
   ```bash
   sudo make install
   ```

## Usage

### Basic Usage
```bash
./kitty
```

### Custom Cat Name
```bash
./kitty "YourCatName"
```

### Game Commands
- `p` or `pet` - Pet your cat to increase happiness
- `f` or `feed` - Feed your cat to reduce hunger
- `play` - Play with your cat (costs energy, increases happiness)
- `g` or `groom` - Help your cat stay clean
- `w` or `wait` - Wait and observe your cat's behavior
- `q` or `quit` - Exit the game

## Cat States

Your virtual cat can be in one of several states:

- **😴 Sleeping** - Restoring energy (appears when energy is low)
- **👀 Awake** - Alert and ready for interaction
- **😸 Purring** - Happy and content (occurs when well cared for)
- **🍽️ Eating** - Enjoying a meal
- **🎾 Playing** - Energetic and playful
- **🧼 Grooming** - Cleaning themselves
- **🦅 Hunting** - Stalking imaginary prey

## Status Indicators

Monitor your cat's well-being through four key metrics:

- **Happiness** ♥ - Affected by petting, playing, and overall care
- **Hunger** 🍽 - Increases over time, reduced by feeding
- **Energy** ⚡ - Decreases with activity, restored by sleeping
- **Cleanliness** ✨ - Decreases over time, improved by grooming

## Development

### Project Structure
```
kitty/
├── main.c      # Main game loop and initialization
├── cat.c       # Cat behavior logic and command handling
├── display.c   # ASCII art and user interface
├── kitty.h     # Header file with structures and function declarations
├── Makefile    # Build configuration
└── README.md   # This file
```

### Building for Development
```bash
# Clean build
make clean
make

# Debug build with additional flags
make CFLAGS="-Wall -Wextra -std=c99 -g -DDEBUG"
```

### Uninstalling
```bash
sudo make uninstall
```

## Contributing

Contributions are welcome! Please feel free to submit pull requests or open issues for bugs and feature requests.

## License

This project is licensed under the MIT License - see the LICENSE file for details.

## Acknowledgments

- Inspired by classic Tamagotchi-style virtual pets
- ASCII art designed for maximum terminal compatibility
