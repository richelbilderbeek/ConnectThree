# Manual

The goal is to get three of your symbols in a row,
horizontally or vertically.

These are three in a row:

![Three in a row, vertically](pics/ConnectThreeGood1.png)
![Three in a row, horizontally](pics/ConnectThreeGood2.png)

This is not, as diagonally does not count:

![Three on a diagonal](pics/ConnectThreeWrong.png)

## Menu

![The menu](screenshots/menu.png)

Select for each player if it is a human (left) or a computer (right).
Then click 'Start'.

## Game

The players take turns: first red, then blue, then green.
The symbols below the board show whose turn it is.
In your turn, click on an empty square to put your symbol there.

The game ends when a player has three in a row, or in a draw when the board is full.

## Console version

The console version shows a game between three computers in the terminal.
To build and run it, on Debian or Ubuntu:

```bash
sudo apt install build-essential qt6-base-dev
qmake6 connect_three_console.pro
make
./connect_three_console
```
