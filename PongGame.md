# Pong Game (C++)

## Overview

This project is a console-based two-player Pong game developed in C++. The game follows the classic Pong concept, where two players control paddles and attempt to prevent the ball from passing their side. Unlike the original arcade version, this implementation is turn-based, allowing each player to enter a move before the ball updates.

---

## Features

* Two-player turn-based gameplay
* Custom board dimensions
* Configurable winning score
* Automatic ball movement and collision detection
* Paddle movement with boundary checking
* Ball collision with paddles and walls
* Score tracking
* Winner announcement
* Input validation for all user entries
* Clean console interface

---

## Controls

### Player 1

| Key | Action    |
| --- | --------- |
| W   | Move Up   |
| S   | Move Down |
| N   | Stay      |
| Q   | Quit Game |

### Player 2

| Key | Action    |
| --- | --------- |
| I   | Move Up   |
| K   | Move Down |
| N   | Stay      |
| Q   | Quit Game |

---

## Game Rules

1. Both players enter one move each turn.
2. After both moves are entered, the ball moves automatically.
3. The ball bounces off:

   * Top wall
   * Bottom wall
   * Either paddle
4. If the ball passes:

   * Left boundary → Player 2 scores.
   * Right boundary → Player 1 scores.
5. The ball resets to the center after each point.
6. The first player to reach the chosen winning score wins the game.

---

## Object-Oriented Design

### Paddle Class

Stores:

* Paddle position
* Paddle height
* Player score

Functions:

* Move Up
* Move Down

---

### Ball Class

Stores:

* Ball position
* Horizontal direction
* Vertical direction

Functions:

* Reset ball after scoring

---

### Board Class

Responsible for:

* Creating the game board
* Drawing borders
* Drawing paddles
* Drawing the ball
* Rendering the complete game

---

### Game Class

Controls:

* Game initialization
* Player inputs
* Ball updates
* Collision detection
* Score updates
* Win condition
* Complete game loop

---

## Input Validation

The program validates all user inputs.

### Integer Inputs

Checks:

* Numeric values only
* Values within allowed range

Examples:

* Board width
* Board height
* Winning score

---

### Move Inputs

Checks:

* Exactly one character
* Only valid movement keys accepted

Invalid entries prompt the user to enter input again.

---

## Game Flow

1. Start the program.
2. Enter board width.
3. Enter board height.
4. Enter winning score.
5. Players alternately enter their moves.
6. Ball position updates.
7. Scores update automatically.
8. Continue until one player reaches the winning score or a player quits.

---

## Sample Output

```
=== TWO PLAYER PONG (TURN-BASED) ===

Enter board width (20-60): 40
Enter board height (10-30): 15
Enter winning score (1-20): 5

PLAYER 1 move (w=up, s=down, n=stay, q=quit):
PLAYER 2 move (i=up, k=down, n=stay, q=quit):

PLAYER 1 [1]      PONG      [0] PLAYER 2

+--------------------------------------+
|                                      |
| |                              |     |
| |              O               |     |
| |                              |     |
|                                      |
+--------------------------------------+
```

---

## Future Improvements

* Real-time gameplay without turn-based input
* Computer (AI) opponent
* Increasing ball speed over time
* Colored console graphics
* Sound effects
* Pause and resume functionality
* Multiple difficulty levels
* High score system
* Cross-platform graphical interface using SFML or SDL2

---

## Learning Outcomes

This project demonstrates:

* Object-Oriented Programming in C++
* Console game development
* Collision detection
* Input validation
* State management
* Grid-based rendering
* Game loop implementation
