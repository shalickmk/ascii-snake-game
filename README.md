# ASCII Snake Game

A classic Snake and Apple game for the Windows console, written in C++.

## Controls

| Key | Move  |
|-----|-------|
| W   | Up    |
| A   | Left  |
| S   | Down  |
| D   | Right |

Press any of these keys to start moving. Use lowercase (Caps Lock off).

## How to play

- Eat the apple `*` to grow longer and score a point.
- `0` is the snake's head and `O` is its body.
- The game ends if you hit a wall or your own tail.

## How to run

Requires Windows and Visual Studio with the **Desktop development with C++** workload.

1. Clone the repository:
   ```
   git clone https://github.com/shalickmk/ascii-snake-game.git
   ```
2. Open `Test Programs.sln` in Visual Studio.
3. Press **Ctrl+F5** to build and run.

## What I practised

- Game loop and frame timing with `<chrono>`
- Non-blocking keyboard input with `_kbhit()` and `_getch()`
- Tracking the snake's body with `std::vector`
- Flicker-free drawing by resetting the console cursor
