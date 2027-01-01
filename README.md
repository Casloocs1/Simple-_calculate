# Simple Calculator

A lightweight, multi-line desktop calculator built with **C++** and **Raylib**. It features real-time mathematical expression evaluation, syntax highlighting, smooth caret animation, automatic vertical scrolling, and a transparent Windows title bar.

---

## Features

* **Multi-line Note Interface:** Type, edit, split lines (`Enter`), and merge lines (`Backspace`) seamlessly like a minimalist code editor.
* **Real-time Evaluation:** Expressions are parsed and evaluated automatically as you type, edit, split, or merge lines using custom data structures and algorithms.
* **Syntax Highlighting:** Distinct colors for digits/decimals, arithmetic operators (`+`, `-`, `*`, `/`), parentheses (`(`, `)`), and text.
* **Smooth Animated Caret:** Exponentially interpolated cursor movement (`dx`, `dy`) for a fluid typing experience.
* **Caret-Tracking Vertical Scroll:** Row-based scrolling (`scroll_row`) with scissor clipping keeps the active line within the visible viewport without leaving trailing whitespace.
* **Resizable Window:** Adapts the editor layout and result truncation length (`max_digit`) dynamically (minimum size: `400×320`).
* **Modern Windows Styling:** Uses the Windows DWM API (`dwmapi`) for a transparent title bar.

---

## Project Structure

```text
SM/
├── build.bat
└── project_1/
    ├── Algorithm/
    │   ├── Algorithm.cpp         # Core expression parsing & evaluation logic
    │   ├── data_structure.h      # Custom data structure declarations
    │   ├── lib.h                 # Algorithm interface headers
    │   ├── sub_function.cpp      # Helper functions
    │   └── sub_function.h        # Helper function declarations
    └── UI/
        ├── Font/
        │   └── JetBrains_Mono/   # Bundled JetBrains Mono font family & OFL license
        ├── raylib/
        │   ├── include/          # raylib.h, raymath.h, rlgl.h
        │   └── lib/              # libraylib.a, libraylibdll.a, raylib.dll
        ├── UI.cpp                # Main application loop, rendering, input & scroll logic
        ├── win_effect.h          # Windows title bar effect declarations
        └── win_title_bar.cpp     # DWM transparent title bar implementation
```

---

## Prerequisites

* **OS:** Windows 10 / 11 (required for `dwmapi` transparent title bar)
* **Compiler:** MinGW-w64 (`g++`) added to your system `PATH`
* **Dependencies:** Raylib (headers and prebuilt binaries are already bundled inside `project_1/UI/raylib/`)

---

## Build & Run

### Option 1: Using `build.bat`

Simply double-click `build.bat` or run it from a terminal in the project root directory:

```bat
build.bat
```

### Option 2: Manual Compilation (MinGW-w64)

From the root directory (where `build.bat` is located), run:

```bat
g++ project_1/UI/UI.cpp project_1/UI/win_title_bar.cpp project_1/Algorithm/sub_function.cpp project_1/Algorithm/Algorithm.cpp ^
    -I"project_1/UI/raylib/include" -L"project_1/UI/raylib/lib" ^
    -lraylib -lopengl32 -lgdi32 -lwinmm -ldwmapi -o SmartCalculator.exe
```

Then run:

```bat
SmartCalculator.exe
```

> **Note:** If you update the font path inside `UI.cpp` to use the bundled font instead of `C:/Windows/Fonts/consola.ttf`, make sure the relative path matches the working directory from which you launch the `.exe` (for example, `project_1/UI/Font/JetBrains_Mono/static/JetBrainsMono-Regular.ttf`).

---

## Controls

| Key | Action |
| --- | --- |
| `0–9`, `.`, `+`, `-`, `*`, `/`, `(`, `)` | Insert character & recalculate current line |
| `Left` / `Right` | Move caret horizontally within the current line |
| `Up` / `Down` | Move caret vertically between lines (auto-scrolls viewport) |
| `Enter` | Split the current line at the caret & recalculate both lines |
| `Backspace` | Delete previous character, or merge with the line above when at column 0 |

---

## License

* The bundled **JetBrains Mono** font is licensed under the SIL Open Font License (see `project_1/UI/Font/JetBrains_Mono/OFL.txt`).
* **Raylib** is licensed under the zlib/libpng license.
