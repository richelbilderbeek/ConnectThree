<!-- markdownlint-disable MD013 --><!-- Tables cannot be split up over lines, hence will break 80 characters per line -->

# Requirements

These are the requirements of Connect Three.
The status of a requirement is 'Done' or 'To do'.
Its proof links to the proof that it is done, or to its GitHub issue.

## 1. Requirements

The requirements of these requirements.

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R1.1 | All requirements are kept in `docs/requirements.md`, in a table for each section | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L312) |
| R1.1.1 | A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof' | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L320) |
| R1.1.2 | The status of a requirement is 'Done' or 'To do' | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L329) |
| R1.1.3 | The 'Proof' column links to one or more pieces of proof that the requirement is done: a test in the code, a screenshot or a GitHub issue that has been closed with success | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L338) |
| R1.1.4 | The pieces of proof are numbered, e.g. '1, 2, 3' | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L352) |
| R1.1.5 | The proof for a requirement with the 'To do' status always links to a GitHub issue | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L365) |
| R1.2 | Each requirement has a number, `Ra.b`, where `a` is its section and `b` its place in the section (and `Ra.b.c` for a part of a requirement) | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L374) |
| R1.2.1 | Each requirement that is done, and can be tested by code, is tested by one minimal test, of which the documentation says which requirement it tests, such as `/// Tests R1.2: ...` | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L384) |
| R1.3 | The section headings are numbered successively, starting at 1, such as '1. Requirements'. The requirements of a section start with the number of their section, such as `R1.`, and are numbered successively, as are their parts | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L399) |
| R1.4 | When a requirement mentions another section, such as [the screen](#4-screen) or [the website](#8-website), it links to that section | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L424) |

## 2. Game

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R2.1 | Connect Three is a turn-based tic-tac-toe-like game for one, two or three players | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L450) |
| R2.2 | The goal of a player is to get three of his/her symbols in a row, horizontally or vertically. Diagonally does not count | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L456) |
| R2.3 | The game is played by clicking with the mouse | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L470) |
| R2.4 | The goal of the game is to be simple and fun and not too serious | Done | [1](connect_three.png) |

## 3. Rules

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R3.1 | The game starts with an empty board of 16 x 8 squares | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L480) |
| R3.2 | The players take turns: first red, then blue, then green. In a turn, a player puts his/her symbol on an empty square | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L493) |
| R3.3 | A square that has a symbol cannot be used again | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L509) |
| R3.4 | A player that gets three in a row wins, which ends the game | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L526) |
| R3.5 | The game ends in a draw when the board is full and nobody has three in a row | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L541) |
| R3.6 | Each of the three players can be a human or a computer | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L555) |
| R3.7 | A computer wins when it can. Else, it prevents another player from winning in the next turn: humans first, then the next player | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L577) |
| R3.8 | Computers play a different game each time | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L600) |

## 4. Screen

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R4.1 | The game starts with a menu that has the buttons 'Start', 'About' and 'Quit' and in which the user selects which players are human | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L619), [2](screenshots/menu.png) |
| R4.2 | Each player has a color and a symbol: a red circle, a blue triangle and a green square | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L642), [2](connect_three.png) |
| R4.3 | The game shows whose turn it is: the symbols of the other players are grey | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L657), [2](connect_three.png) |
| R4.4 | At the end, the game shows who has won, or that it is a draw. After that, the menu is shown again | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L672), [2](screenshots/winner.png) |
| R4.5 | 'About' shows the version of the game, its history and its license | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L695) |
| R4.6 | The symbols are simple geometric shapes, to prevent copyright issues | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L708), [2](connect_three.png) |
| R4.7 | The console version shows a game between three computers in the terminal | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L725) |

## 5. Technical

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R5.1 | The code is at <https://github.com/richelbilderbeek/ConnectThree> | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L738) |
| R5.2 | Written in C++17 | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L744) |
| R5.3 | The game uses Qt 6 | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L750) |
| R5.4 | The game is free software, with the GPL 3.0 license | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L757) |
| R5.5 | Connect Three has a 100% code coverage | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L764) |
| R5.6 | Each requirement that can be tested by code, must be tested by code. Such requirements provide proof by a direct link to the test with which the requirement is tested | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L783) |

## 6. Platforms and release

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R6.1 | The game is cross-platform: it runs on Linux and Windows | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L797) |
| R6.2 | The Windows version can be downloaded and runs without installing Qt | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L804) |
| R6.3 | The game can be played in a web browser | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L811) |
| R6.4 | The game can be played on itch.io | To do | [1](https://github.com/richelbilderbeek/ConnectThree/issues/1) |
| R6.5 | Every change to the game is uploaded to itch.io automatically | To do | [1](https://github.com/richelbilderbeek/ConnectThree/issues/1) |
| R6.6 | The game can be downloaded as a Debian package, for Debian 13 and Ubuntu 24.04 or newer | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L818) |

## 7. Continuous integration

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R7.1 | A CI script checks that the game builds and that its tests pass | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L826) |
| R7.2 | A CI script checks that the code coverage is 100% | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L833) |
| R7.3 | A CI script checks that the desktop versions start and keep running | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L839) |
| R7.4 | A CI script checks that the browser version works, by playing it in a browser | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L845) |
| R7.5 | A CI script checks the style of all Markdown files | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L851) |
| R7.6 | A CI script checks the spelling of all Markdown files | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L857) |
| R7.7 | A CI script checks for broken links | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L863) |
| R7.8 | A CI script checks that the Debian package installs, runs and uninstalls on clean Debian and Ubuntu systems | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L869) |
| R7.9 | The game's code coverage is displayed as a badge in the root `README.md` file | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L880) |

## 8. Website

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R8.1 | There is a Zensical website about the game, that is updated by a CI script | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L888) |
| R8.2 | The 'Play' page has the game, playable in the browser | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L895) |
| R8.3 | The 'Devlog' page has the posts of the devlog on itch.io, newest first | To do | [1](https://github.com/richelbilderbeek/ConnectThree/issues/1) |
| R8.4 | The visitors of each page are counted with GoatCounter, without using cookies | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L902) |
| R8.5 | The website has a page called 'Screenshots', which shows screenshots of new features in later releases | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L909), [2](connect_three.png) |
| R8.6 | The website of the game matches the theme of the game and uses in-game sprites as elements of that theme | Done | [1](https://github.com/richelbilderbeek/ConnectThree/blob/main/connect_three_test.cpp#L926), [2](screenshots/website.png) |
| R8.7 | Upon a new release, the devlog post is posted to LinkedIn | To do | [1](https://github.com/richelbilderbeek/ConnectThree/issues/2) |

<!-- markdownlint-enable MD013 -->
