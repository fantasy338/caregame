# Card Matching Game (Cocos2d-x 3.17)

A classic card matching game built with Cocos2d-x engine, featuring MVC architecture and Command Pattern undo system.

## Gameplay

- Match table cards with the hand-top card (rank difference = 1, A wraps with K)
- Draw from stock pile when no match available
- Unlimited undo via Command Pattern
- Random shuffle — every game is different (J, Q, K included)

## Architecture

```
AppDelegate
  ├── CardGameModel      (data + rules)
  ├── CardGameController (business logic + animation lock)
  ├── CardGameScene      (rendering + touch + animations)
  └── UndoManager        (Command Pattern undo stack)
       ├── MatchCommand
       └── DrawStockCommand
```

## Build

1. Install [Cocos2d-x 3.17](https://www.cocos.com/en/cocos2dx)
2. Create a new project: `cocos new CardGame -p com.example.cardgame -l cpp`
3. Replace `Classes/` and `proj.win32/` with the contents of `源码/`
4. Copy `res/` to project root
5. Open `proj.win32/TempGame.sln` in Visual Studio, build & run

Or run `运行时/TempGame.exe` directly (requires DLLs in same folder).

## Tech Stack

- **Language**: C++11
- **Engine**: Cocos2d-x 3.17
- **IDE**: Visual Studio 2022
- **Patterns**: MVC, Command

## Key Features

| Feature | Implementation |
|---|---|
| Match rule | `abs(rankA - rankB) == 1 \|\| abs(rankA - rankB) == 12` |
| Random deal | Fisher-Yates shuffle |
| Card render | Composite sprite (background + number + suit symbol) |
| Undo | Command Pattern with full state snapshot |
| Deadlock detect | Scan table after each operation |
| Win detect | `tableCards.empty()` check |
