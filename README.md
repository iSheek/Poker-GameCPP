# 🃏 Poker-GameCPP

A multiplayer **Texas Hold'em** poker game written in **C++20**, built on a **client-server architecture** over TCP.
It features a pixel-art **OpenGL** graphical client, a singleplayer mode against bots driven by **Monte Carlo** hand-strength estimation, and a networked multiplayer mode where any client can host a game.

The project was developed as an engineering thesis: *"Implementation of a multiplayer poker game in a client-server architecture"*.

![Showdown](media/fourth_image.png)

---

## ✨ Features

### Gameplay
- **Full No-Limit Texas Hold'em rules**: blinds, dealer rotation, pre-flop/flop/turn/river betting rounds, minimum raise rules, all-ins.
- **Side pots**: correct main/side pot splitting when players go all-in for different amounts, including returning uncalled bets.
- **Hand evaluator**: all poker hands from high card to royal flush, kicker comparison, split pots (odd chips go to the first winner left of the dealer).
- **2–8 players** at the table.

### Singleplayer
- Play against **1–7 bots**.
- Each bot has a random **aggression level** (1–10) that shapes its play style.
- Bot decisions are based on **Monte Carlo simulation** of hand equity against the remaining opponents, compared with **pot odds**, and then sampled from weighted probabilities. This makes bots reasonable but not predictable.
- Bots "think" for a random amount of time to feel more natural.

### Multiplayer
- **Host** a game directly from the client (the server runs on a separate thread) or **join** a game by address and port.
- TCP networking with **Boost.Asio**, game state serialized as **JSON** (nlohmann/json).
- Nickname validation (unique, letters only).
- **Move timer** (30 s) in multiplayer. When time runs out, the player checks if possible, otherwise folds.
- Players who run out of chips stay as **spectators** until the game ends.

### Graphical client (OpenGL)
- Pixel-art cards and chips rendered with **OpenGL 3.3** via a virtual-resolution framebuffer (sharp scaling to 720p / 1080p / fullscreen).
- UI built with **Dear ImGui**: main menu, settings (resolution, fullscreen), pause menu, help screen with hand rankings.
- **Raise panel** with slider, mouse-wheel stepping and quick buttons (min, ½ pot, pot, all-in).
- Live **"your hand"** indicator with highlighted cards, last-action labels for every player, showdown results with highlighted winning cards.

### Console client (prototype)
- A text-based client (`PokerClientCPP`) kept as the first prototype of the project, using the same game library.

---

## 📸 Screenshots

| Table | Raise panel |
|---|---|
| ![Table](media/first_image.png) | ![Raise panel](media/second_image.png) |

| Flop with hand indicator | Main menu |
|---|---|
| ![Flop](media/third_image.png) | ![Main menu](media/menu_image.png) |

---

## 💻 Compatibility & Requirements

| Platform | Graphical client (`PokerGUI`) | Console client (`PokerClientCPP`) |
|---|---|---|
| Windows 10/11 (x64) | ✅ Supported and tested | ✅ Supported and tested |
| Linux | ❓ Not tested (the CMake setup is prepared for other platforms) | ❌ Not supported (uses WinAPI for console handling) |

**To run** a prebuilt release:
- Windows 10/11 x64
- GPU with **OpenGL 3.3** support
- [Microsoft Visual C++ Redistributable (x64)](https://learn.microsoft.com/cpp/windows/latest-supported-vc-redist), if Visual Studio is not installed

---

## 📦 Download

Prebuilt Windows binaries are available on the [**Releases**](https://github.com/iSheek/Poker-GameCPP/releases) page.
Unzip and run `PokerGUI.exe`. The `res` and `data` folders must stay next to the executable.

---

## 🛠 Building from source

### Prerequisites
- **Visual Studio 2022** with the *Desktop development with C++* workload (it includes MSVC, CMake, Ninja and vcpkg),
  **or** MSVC + [CMake](https://cmake.org/) ≥ 3.21 + [Ninja](https://ninja-build.org/) + [vcpkg](https://github.com/microsoft/vcpkg)
- The **`VCPKG_ROOT`** environment variable pointing to your vcpkg installation
  (for the vcpkg bundled with Visual Studio: `C:\Program Files\Microsoft Visual Studio\2022\Community\VC\vcpkg`)

All libraries are installed automatically by vcpkg in **manifest mode** (`vcpkg.json`) during the first configure:

| Library | Used for |
|---|---|
| Boost.Asio | TCP networking |
| nlohmann/json | network serialization |
| GLFW | window and input |
| glad (bundled in `PokerGUI/third_party`) | OpenGL loader |
| glm | math |
| Dear ImGui (GLFW + OpenGL3 backends) | user interface |
| stb_image | texture loading |
| whereami | locating the executable directory |
| GoogleTest | unit tests |

### Clone
```
git clone https://github.com/iSheek/Poker-GameCPP.git
cd Poker-GameCPP
```

### Option A: Visual Studio
1. **File → Open → Folder…** and select the repository folder (there is no `.sln`, the project is CMake-only).
2. Choose a preset from the configuration dropdown: `ninja` (Debug) or `ninja-release` (Release).
3. Wait for CMake to configure (the first run downloads and builds dependencies, which can take a while).
4. **Build → Build All**, then select `PokerGUI.exe` as the startup item and run it.

### Option B: command line
Run from a *Developer PowerShell for VS* (so that MSVC is available):
```
cmake --preset ninja-release
cmake --build build/ninja-release
```
The executables are placed in `build/<preset>/PokerGUI/` and `build/<preset>/PokerClientCPP/`. The `res` and `data` folders are copied next to them automatically.

Available presets:

| Preset | Generator | Configuration |
|---|---|---|
| `ninja` | Ninja | Debug |
| `ninja-release` | Ninja | Release |
| `default` | Visual Studio 17 2022 | multi-config (`--config Debug/Release`) |

In Debug builds the move timer is 10 s instead of 30 s and bots use fewer Monte Carlo samples to keep the game responsive.

### Running tests
Unit tests (GoogleTest) cover the hand evaluator, betting rules, pot calculator, deck and Monte Carlo equity.
They are visible in Visual Studio's **Test Explorer**, or from the command line:
```
ctest --test-dir build/ninja --output-on-failure
```

---

## 🎮 How to play

| Key | Action |
|---|---|
| Mouse | All actions (buttons, raise slider; mouse wheel changes the raise amount) |
| `Esc` | Pause menu (in singleplayer the game is paused; in multiplayer the game keeps running) |
| `F11` | Toggle fullscreen |

**Multiplayer over the internet:** the host's TCP port must be reachable by other players, either through port forwarding on the router or a TCP tunneling service (e.g. [Pinggy](https://pinggy.io/)). Players then join using the public address and port.

---

## 🗂 Project structure

```
PokerGameStaticLib/   game logic library (shared by all clients and tests)
  include/ src/
    app/          game session setup (singleplayer / multiplayer)
    cards/        cards and deck
    hand/         hand evaluation
    manager/      Texas Hold'em game flow, betting rules, pot calculation
    player/       human and bot players, Monte Carlo
    network/      server, network channel, client network manager
    interfaces/   input/output interfaces implemented by clients
    utils/        constants and helpers
  tests/          GoogleTest unit tests
PokerGUI/             OpenGL + ImGui graphical client
  src/  rendering/ scene/ ui/
  res/  data/
PokerClientCPP/       console client (prototype)
  src/  console/
```

---

## 📋 Documentation

Code documentation is generated with **Doxygen** and published automatically to GitHub Pages:
**https://isheek.github.io/Poker-GameCPP/**

---

## ⚠️ Known limitations

- Windows only for the console client; the graphical client has not been tested on Linux (see *Compatibility*).
- Your hole cards are shown when it is your turn to act (they are sent together with the action request).
- The move timer is enforced on the client side; the server does not time out players.
- An incomplete all-in raise reopens the betting for all players (simplification of the official rules).
- The showdown banner shows the main pot winner; side pot results are shown as chip gains next to the players.

---

## 🙏 Credits

**Assets**
- Card textures: [Kenney – Playing Cards Pack](https://kenney.nl/assets/playing-cards-pack) (CC0)
- Chip, card frame and application icon: self-made
- Font: ProggyClean (default Dear ImGui font)

**Libraries**
- [Boost.Asio](https://www.boost.org/doc/libs/release/doc/html/boost_asio.html)
- [nlohmann/json](https://github.com/nlohmann/json)
- [GLFW](https://www.glfw.org/)
- [glad](https://github.com/Dav1dde/glad)
- [glm](https://github.com/g-truc/glm)
- [Dear ImGui](https://github.com/ocornut/imgui)
- [stb_image](https://github.com/nothings/stb)
- [whereami](https://github.com/gpakosz/whereami)
- [GoogleTest](https://github.com/google/googletest)

---

## 🤖 Use of AI

During development I used an AI assistant as a mentor: for explanations of concepts, part of documentation, code reviews, debugging help and small boilerplate (test data, helper scripts for file reorganization, the draft of this README).
The design and implementation of the game, its architecture and the code itself were done by me.
