# Terminal Library

A simple stb-style terminal manipulation library written in C. Features include:

- Writing colorful symbols.
- Buffered writing.
- Write only differing symbols between draw calls.
- Keyboard input handling.

Todo:

- Mouse input handling.
- Better support.

## Terminal support

This library started with modern features in mind, focusing mainly on Kitty support, so:

1. Input uses Kitty keyboard protocol (won't work on all terminal emulators).
2. Color selection uses 24-bit format (also won't work on all terminal emulators)

## Compiling examples

```bash
gcc nob.c -o nob

./nob

./build/main
```
