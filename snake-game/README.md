<div align="center">

# 🐍 Snake Game

**A classic Snake game — two versions in one repo**

[![Build C Snake](https://github.com/YOUR_USERNAME/snake-game/actions/workflows/build.yml/badge.svg)](https://github.com/YOUR_USERNAME/snake-game/actions/workflows/build.yml)
[![Deploy to Pages](https://github.com/YOUR_USERNAME/snake-game/actions/workflows/deploy.yml/badge.svg)](https://github.com/YOUR_USERNAME/snake-game/actions/workflows/deploy.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)
[![C99](https://img.shields.io/badge/C-99-blue.svg)]()
[![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20macOS%20%7C%20Windows-lightgrey)]()

Built by **[JoshTech Technologies](https://github.com/YOUR_USERNAME)** — Nairobi, Kenya

[▶ Play in Browser](https://YOUR_USERNAME.github.io/snake-game) · [📦 Download C Binary](#installation) · [📖 Docs](#architecture)

</div>

---

## 📸 Screenshots

### Terminal Version (C)
```
+----------------------------------------+
|                                        |
|        *                               |
|                                        |
|          OOO@                          |
|             O                          |
|             OOOO                       |
|                                        |
+----------------------------------------+
 Score: 40      High Score: 120    [Hard]
 WASD / Arrows: move   P: pause   Q: quit
```

### Web Version (Browser)
```
┌─────────────────────────────────┐
│  SNAKE          JoshTech Tech   │
│  Score: 40  Best: 120  Len: 7   │
├─────────────────────────────────┤
│  · · · · · · · · · · · · · · ·  │
│  · · · · ● · · · · · · · · · ·  │  ← food (red, pulsing)
│  · · · · · · · · · · · · · · ·  │
│  · · · · · OOO@ · · · · · · ·  │  ← snake (green glow)
│  · · · · · · · · · · · · · · ·  │
└─────────────────────────────────┘
```

---

## ✨ Features

| Feature | C Terminal | Web Browser |
|---|:---:|:---:|
| Real-time movement | ✅ | ✅ |
| Food spawning | ✅ | ✅ |
| Score tracking | ✅ | ✅ |
| High-score saving | ✅ File | ✅ localStorage |
| Collision detection | ✅ | ✅ |
| 4 Difficulty levels | ✅ | ✅ |
| Pause / Resume | ✅ | ✅ |
| Play again loop | ✅ | ✅ |
| Mobile touch controls | ❌ | ✅ |
| Swipe gestures | ❌ | ✅ |
| Glowing visuals | ❌ | ✅ |
| No dependencies | ✅ | ✅ |

---

## 🚀 Quick Start

### Play in the browser
👉 **[https://YOUR_USERNAME.github.io/snake-game](https://YOUR_USERNAME.github.io/snake-game)**

No install needed — works on desktop and mobile.

---

### Run the C terminal version

**Linux / macOS**
```bash
git clone https://github.com/YOUR_USERNAME/snake-game.git
cd snake-game
make
./snake
```

**Windows (Git Bash / MinGW)**
```bash
git clone https://github.com/YOUR_USERNAME/snake-game.git
cd snake-game
gcc -Wall -std=c99 -I include -O2 src/main.c src/game.c src/render.c \
    src/terminal.c src/input.c src/highscore.c src/utils.c -o snake.exe
./snake.exe
```

---

## 🎮 Controls

| Key | Action |
|---|---|
| `W` / `↑` | Move up |
| `S` / `↓` | Move down |
| `A` / `←` | Move left |
| `D` / `→` | Move right |
| `P` | Pause / Resume |
| `Q` | Quit |
| `Space` | Play / Pause (web) |

Mobile: tap the on-screen D-pad or **swipe** on the game canvas.

---

## 📁 Project Structure

```
snake-game/
│
├── src/                     # C source files
│   ├── main.c               # Entry point & game loop
│   ├── game.c               # Snake logic, collision, food
│   ├── render.c             # Delta back-buffer renderer
│   ├── terminal.c           # Cross-platform terminal control
│   ├── input.c              # Difficulty menu & prompts
│   ├── highscore.c          # File-based score persistence
│   └── utils.c              # sleep, rand, difficulty helpers
│
├── include/
│   └── snake.h              # All types, constants & declarations
│
├── web/
│   └── index.html           # Self-contained browser version
│
├── .github/
│   └── workflows/
│       ├── build.yml        # CI: build C on Linux + Windows
│       └── deploy.yml       # CD: deploy web/ to GitHub Pages
│
├── Makefile                 # Build targets
├── LICENSE                  # MIT
└── README.md
```

---

## 🏗 Architecture

### C Version — Game Loop

```
┌──────────────────────────────────────────────┐
│                  main loop                   │
│                                              │
│  poll keyboard ──► game_handle_input()       │
│                         │                    │
│                    game_update()             │
│                    ├─ move head              │
│                    ├─ check wall collision   │
│                    ├─ check self collision   │
│                    └─ check food collision   │
│                         │                    │
│                    render_frame()            │
│                    (delta buffer — no flicker)│
│                         │                    │
│                    sleep_us(delay)           │
└──────────────────────────────────────────────┘
```

### C Version — Delta Renderer

Two `BOARD_HEIGHT × BOARD_WIDTH` character grids are kept in memory.
Each frame only cells that **changed** are written to stdout — zero flicker, no ncurses needed.

### Cross-Platform Terminal Layer

```c
term_init()          // raw mode on, atexit cleanup registered
term_restore()       // cooked mode restored
term_clear()         // clear screen
term_hide_cursor()   // suppress cursor flicker
term_move_cursor()   // position cursor (1-based)
term_kbhit()         // non-blocking key check
term_getch()         // non-blocking key read
```
Compiles to POSIX `termios`/`select` on Linux/macOS and Win32 Console API on Windows.

---

## ⚡ Difficulty Levels

| Level | Base Speed | Mid-game Acceleration |
|---|---|---|
| Easy   | 180 ms/frame | No  |
| Medium | 110 ms/frame | No  |
| Hard   |  65 ms/frame | Yes (+2 ms every 5 food) |
| Insane |  32 ms/frame | Yes (+2 ms every 5 food) |

Score: **+10 per food**. Snake grows **3 segments** per food eaten.

---

## 🛠 Makefile Targets

```
make           Build release binary  → ./snake
make debug     Build with -g3 + AddressSanitizer
make run       Build and launch immediately
make install   Install to /usr/local/bin  (Linux/macOS)
make uninstall Remove from /usr/local/bin
make clean     Remove all build artefacts
make help      Show this list
```

---

## 💾 High Score

- **C version:** saved to `.snake_highscore` (plain text integer) in the working directory.
- **Web version:** saved to `localStorage` in the browser — persists across sessions.

---

## 🤝 Contributing

Pull requests are welcome!

```bash
# Fork the repo, then:
git clone https://github.com/YOUR_USERNAME/snake-game.git
cd snake-game
git checkout -b feature/my-feature
# make changes
git commit -m "feat: describe your change"
git push origin feature/my-feature
# open a Pull Request on GitHub
```

---

## 📄 License

MIT License — see [LICENSE](LICENSE) for details.

---

<div align="center">

Made with ❤️ by **Joshua Mwenda**  
[JoshTech Technologies](https://github.com/YOUR_USERNAME) · Nairobi, Kenya  
📧 joshuamwenda36@gmail.com · 📱 +254 737 748 796

</div>
