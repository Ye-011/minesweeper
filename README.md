# Minesweeper in C

This is a classic command-line implementation of the popular game **Minesweeper**, written in C.

## Features
- **9x9 Grid** with 10 hidden mines.
- **Console Interface** with visual representation of the board.
- **Recursive Reveal**: Automatically reveals empty adjacent cells when an empty cell is selected.
- **Flagging**: Mark suspected mines with a flag (`F`).
- **Win/Loss Conditions**: Win by revealing all non-mine cells; lose by hitting a mine.

## How to Play

1. Compile the code using a C compiler (like `gcc`):
   ```bash
   gcc minesweeper.c -o minesweeper
   ```
2. Run the executable:
   ```bash
   ./minesweeper
   ```

### Controls

During your turn, you will be prompted to enter an action and coordinates:
- `r` followed by `row` and `column` to **reveal** a cell (e.g., `r 3 4`)
- `f` followed by `row` and `column` to **flag** or **unflag** a cell (e.g., `f 3 4`)

### Example Input
```
Enter action (r/f) followed by row and column (0-8): r = reveal, f = flag
r 0 5
```

## Game Rules
- You are presented with a grid of unrevealed cells (`-`).
- When you reveal a cell, it may contain a mine (`*`), which ends the game immediately.
- If it doesn't contain a mine, it will show a number indicating how many mines are adjacent to that cell.
- Use these numbers to deduce where the mines are and flag them!
- You win the game by safely revealing all cells that do not contain a mine.
