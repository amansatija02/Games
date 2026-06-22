# Connect 4 Game in C++

## Overview

Connect 4 is a console-based two-player strategy game implemented in C++. Players take turns dropping their pieces into columns, and the first player to connect four consecutive pieces horizontally, vertically, or diagonally wins the game. The project demonstrates the practical application of multiple data structures and algorithmic concepts in an interactive environment.

---

## Features

* Two-player gameplay
* Dynamic 6 × 7 game board
* Horizontal, vertical, and diagonal win detection
* Input validation for invalid entries and full columns
* Score tracking across multiple rounds
* Draw detection when the board becomes full
* Option to replay the game
* Move history generation

---

## Data Structures Used

### Array-Based Matrix

A two-dimensional board structure is used to represent the playing grid and store player moves.

### Stack

A stack is maintained to record move order, demonstrating Last-In-First-Out behavior.

### Queue

A queue is used to display the move history sequentially in the order the moves were made.

### Linked List

A singly linked list stores complete information about each move, including row, column, and player details.

---

## Algorithms Implemented

* Board traversal
* Input validation
* Win detection using directional searching
* Move insertion with gravity simulation
* Draw checking
* Score maintenance

---

## Winning Conditions

A player wins by connecting four identical symbols in:

* Horizontal direction
* Vertical direction
* Diagonal (top-left to bottom-right)
* Diagonal (bottom-left to top-right)

If all positions are occupied without a winner, the game ends in a draw.

---

## Concepts Demonstrated

* Arrays and matrices
* Stacks
* Queues
* Linked lists
* Dynamic memory allocation
* Traversal techniques
* Time and space complexity awareness
* Modular programming

---

## Future Enhancements

* Single-player mode with computer opponent
* Undo functionality
* Difficulty levels
* File handling for score persistence
* Graphical user interface implementation

---