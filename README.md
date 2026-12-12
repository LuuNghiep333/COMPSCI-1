# Project Ideas
A standard 5x5 Tic-Tac-Toe. Two players choose a symbol (such as X or O) and then take turns making their moves. In the game rules, you have at least 16 outcomes to win Tic-Tac-Toe by aligning four of your symbols in any horizontal row, vertical column, or diagonal line. Below the table are all possible wins in Tic-Tac-Toe 5x5. However, if both players fill every space on the board, the game will automatically reset. One player must win to end the reset cycle, unless the winner wants to play another round. To prevent continuous play without breaks, either player can end this game after each match.

|                     | Horizontal Lines | Vertical Lines | Left Diagonal Lines | Right Diagonal Lines |
| ------------------- | ---------------- | -------------- | ------------------- | -------------------- |
| 4 Symbols in 1 Line | 5                | 5              | 3                   | 3                    |
| 5 Symbols in 1 Line | 5                | 5              | 1                   | 1                    |

In this setup, I use a fixed 2D array to create a board grid, with each cell assigned a hashtag. Players can place their symbols by providing row and column indices. For a clean interface, I separate cells with 1 tab space and place 2 row gaps between each board row, rather than using characters like " - " or " | " to create a frame. Because this design uses only a hashtag and whitespace to construct the board, players can choose any symbol they prefer, such as a digit, an uppercase letter, a lowercase letter, or a special character besides a hashtag.

This program will require 3 header files (Input.h, Player.h, and TicTacToe.h) instead of writing all functions in the main file. With these changes, I can shorten the main file and debug other files separately. Input.h handles simple user inputs. Player.h will only relate to player definition. TicTacToe.h will only relate to board definition. The main file, on the other hand, focuses on game rules. In practice, separating the code lines into different header files prevents users from copying the entire program. Like building a vehicle, you cannot drive it if one component is missing, and in coding, you can only run a program when you have all required header files.

# Program Components
## A. Input.h
| Variables / Functions                 | Purposes                                                                                |
| ------------------------------------- | --------------------------------------------------------------------------------------- |
| char get_symbol(string input)         | Extract and return the first input.                                                     |
| int get_int(int number, string input) | Extract the digits inside the input number to create an integer.                        |

## B. Player.h
The structure "Player" defines player information and includes functions to set and view the player's own information.
| Variables / Functions | Purposes                                                                                                     |
| --------------------- | ------------------------------------------------------------------------------------------------------------ |
| char symbol           | Store the player's symbol. By default, it's empty.                                                           |
| int score = 0         | Store the player's score. By default, it's zero.                                                             |
| void set()            | Use a do-while loop to ask both players to enter their player’s symbol correctly if it’s  “#” or whitespace. |
| void info()           | Review the player’s score when it is triggered.                                                              |

## C. TicTacToe.h
The structure "Board" defines how players place their symbol on the board and how to check winning conditions. It also includes functions to view players’ moves and reset the game.
| Variables / Functions                          | Purposes                                                                                                 |
| ---------------------------------------------- | -------------------------------------------------------------------------------------------------------- |
| const static int scale = 5                     | Determine the actual board grid size. It must also be static to set the 2D array.                        |
| char grid[scale][scale]                        | Store the players’ symbols and is updated after each player’s move.                                      |
| void reset(bool restart)                       | Set all cell values in the grid to “#” after the game is finished, allowing players to play another round. If either player doesn’t restart the game, the function ends the program. |
| void set(char symbol, int rowID, int columnID) | Allow a player to place a character in a board cell. The “rowID” and “columnID” indicate the position of a specific cell on that board. If that player enters a cell index that is outside the range of the 2D array, this function will prompt them to enter it again. |
| void check()                                   | Check all winning outcomes by scanning each cell. If any outcome is possible, the player who made it will get 1 bonus point. If the match results in a draw, both players will get 1 bonus point. |
| void print()                                   | Display the game board interface. Each time a player makes a successful move, it updates the interface to show both players' moves. |

| Global Variables    | Purposes                                                                                                                            |
| ------------------- | ----------------------------------------------------------------------------------------------------------------------------------- |
| char currentSymbol  | Determine who begins the game. By default, the first player is the current player. When this player makes a move, the turn passes to the second player. Then it switches between players with each move. |
| int rowID, columnID | Find the location of a board cell and will be reset to zero once a player completes their turn.                                     |
| int currentMoves    | Counts both players’ total moves, and the match is auto-reset if this variable equals the total moves allowed on the board.         |

# Limitation
First, both players must share a single screen to input data and interact because it’s written entirely in C++ and can only output data to a terminal. In addition, it can crash, display output incorrectly, or accidentally trigger an infinite loop during gameplay if you enter a random string with multiple whitespace characters between characters to assign your symbol, or enter a row or column index, because it cannot handle those unexpected inputs. Another note is that many online compilers (such as OnlineGDB, Programiz, etc.) might receive input slowly, making the program output display incorrectly even with correct inputs.

Second, the board configuration is intentionally limited to a 5x5 grid, as adding more cells would confuse the rules, especially if you decide to play on a 9x9 grid. Choosing a 3x3 or 4x4 grid, on the other hand, makes this game less competitive and predictable.

Lastly, because players can choose their symbol, they may end up selecting an unreadable symbol, such as a quotation mark, an approximation symbol, or a dot, to challenge the opponent's recognition. Although this issue results from my idea, it makes the game more hyped and challenging for opponents.
