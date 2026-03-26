# 👾 PAC-MAN — Built with raylib

> *Waka waka waka...* A classic reimagined in C using [raylib](https://www.raylib.com/).

<p align="center">
  <img src="https://img.shields.io/badge/Language-C-blue?style=for-the-badge&logo=c"/>
  <img src="https://img.shields.io/badge/Library-raylib-orange?style=for-the-badge"/>
  <img src="https://img.shields.io/badge/Status-In%20Development-yellow?style=for-the-badge"/>
  <img src="https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-green?style=for-the-badge"/>
</p>

---

## 🎮 About the Game

This is a faithful recreation of the classic **PAC-MAN** arcade game, built from scratch in **C** using the **raylib** graphics library. Navigate the maze, eat all the pellets, dodge the ghosts — and if you grab a Power Pellet, turn the tables on them!

Built as a project by two developers who love retro games and low-level programming.

---

## 👨‍💻 Developers

| Name | Role |
|------|------|
| **Yasir** | Core gameplay, maze rendering, collision detection |
| **Muaz** | Ghost AI, scoring system, sound & UI |

---

## ✨ Features

- 🟡 Smooth PAC-MAN movement with grid-based navigation
- 👻 4 ghosts with unique AI behaviors (Blinky, Pinky, Inky, Clyde)
- 💊 Power Pellets — eat ghosts for bonus points!
- 🔢 Score tracking with high score persistence
- 🎵 Classic sound effects via raylib audio
- 🌀 Multiple levels with increasing difficulty
- ❤️ Lives system and game over screen
- 🏆 Win condition when all pellets are cleared

---

## 🚀 Getting Started

### Prerequisites

- [raylib](https://github.com/raysan5/raylib) installed on your system
- A C compiler: `gcc` or `clang`
- `make` (optional but recommended)

### Build & Run

```bash
# Clone the repo
git clone https://github.com/yasir-muaz/pacman-raylib.git
cd pacman-raylib

# Compile manually
gcc -o pacman main.c -lraylib -lm -lpthread -ldl

# Or use the Makefile
make

# Run the game
./pacman
```

### Windows (MinGW)

```bash
gcc -o pacman.exe main.c -lraylib -lopengl32 -lgdi32 -lwinmm
```

---

## 🕹️ Controls

| Key | Action |
|-----|--------|
| `Arrow Keys` / `WASD` | Move PAC-MAN |
| `P` | Pause / Resume |
| `R` | Restart |
| `ESC` | Quit |

---

## 📁 Project Structure

```
pacman-raylib/
├── src/
│   ├── main.c          # Entry point & game loop
│   ├── pacman.c/.h     # Player movement & animation
│   ├── ghost.c/.h      # Ghost AI & behavior
│   ├── maze.c/.h       # Maze layout & rendering
│   ├── pellets.c/.h    # Pellet logic & power-ups
│   └── ui.c/.h         # Score, lives, HUD
├── assets/
│   ├── sounds/         # WAV / OGG audio files
│   └── sprites/        # Sprite sheets (if any)
├── Makefile
└── README.md
```

---

## 🧠 Ghost AI

Each ghost has a distinct personality:

- 🔴 **Blinky** — Directly chases PAC-MAN
- 🩷 **Pinky** — Tries to get ahead of PAC-MAN
- 🩵 **Inky** — Unpredictable, uses Blinky as reference
- 🟠 **Clyde** — Chases when far, retreats when close

---

## 📸 Screenshots

> *(Add gameplay screenshots here)*

---

## 🛣️ Roadmap

- [x] Basic maze and movement
- [x] Ghost AI
- [x] Scoring system
- [ ] Animated sprites
- [ ] Intro screen & high score board
- [ ] Level progression
- [ ] Mobile/web build (via Emscripten)

---

## 📜 License

This project is open source under the [MIT License](LICENSE).

---

## 🙏 Acknowledgements

- [Ramon Santamaria (@raysan5)](https://github.com/raysan5) for the incredible **raylib** library
- The original **PAC-MAN** by Namco (1980) for the timeless design
- The raylib community for examples, cheatsheets, and support

---

<p align="center">Made with ❤️ by <b>Yasir</b> & <b>Muaz</b></p>
