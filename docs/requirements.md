<!-- markdownlint-disable MD013 --><!-- Tables cannot be split up over lines, hence will break 80 characters per line -->

# Requirements

These are the requirements of Boenken.
The status of a requirement is 'Done' or 'To do'.
Its proof links to the proof that it is done, or to its GitHub issue.

## 1. Requirements

The requirements of these requirements.

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R1.1 | All requirements are kept in `docs/requirements.md`, in a table for each section | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L386) |
| R1.1.1 | A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof' | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L394) |
| R1.1.2 | The status of a requirement is 'Done' or 'To do' | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L403) |
| R1.1.3 | The 'Proof' column links to one or more pieces of proof that the requirement is done: a test in the code, a screenshot or a GitHub issue that has been closed with success | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L412) |
| R1.1.4 | The pieces of proof are numbered, e.g. '1, 2, 3' | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L426) |
| R1.1.5 | The proof for a requirement with the 'To do' status always links to a GitHub issue | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L439) |
| R1.2 | Each requirement has a number, `Ra.b`, where `a` is its section and `b` its place in the section (and `Ra.b.c` for a part of a requirement) | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L448) |
| R1.2.1 | Each requirement that is done, and can be tested by code, is tested by one minimal test, of which the documentation says which requirement it tests, such as `/// Tests R1.2: ...` | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L458) |
| R1.3 | The section headings are numbered successively, starting at 1, such as '1. Requirements'. The requirements of a section start with the number of their section, such as `R1.`, and are numbered successively, as are their parts | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L473) |
| R1.4 | When a requirement mentions another section, such as [the screen](#4-screen) or [the website](#8-website), it links to that section | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L498) |

## 2. Game

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R2.1 | Boenken is a two-player game that is a mix between soccer and billiards | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L524) |
| R2.2 | The goal of a player is to get the green ball in the goal of the other player: this gives one point | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L531) |
| R2.3 | Both players use the same keyboard. Each player has two keys: one to accelerate and one to turn right | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L554) |
| R2.4 | The goal of the game is to be simple and fun and not too serious | Done | [1](boenken.png) |

## 3. Rules

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R3.1 | By default, the red player accelerates with W and turns right with D, the blue player does so with Up and Right | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L564) |
| R3.2 | Accelerating changes the speed of a player by 1 pixel per step, in the direction the player looks at | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L589) |
| R3.3 | Turning right is done by 18 degrees at a time. It does not change where the player is moving to | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L606) |
| R3.4 | The players and the ball bounce off each other as billiard balls do: in a perfectly elastic collision | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L617) |
| R3.5 | The players and the ball bounce off the walls, and always are completely within the arena | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L638) |
| R3.6 | The goalposts and the obstacles do not move. The players and the ball bounce off these | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L661) |
| R3.7 | The friction determines which part of the speed is lost in each step: nothing, 0.1% (low) or 1% (medium) | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L677) |
| R3.8 | Time passes in the game in steps of 20 milliseconds, starting after one second | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L697) |

## 4. Screen

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R4.1 | The game starts with a menu that has the buttons 'Set controls', 'Set players', 'Set arena', 'Start game', 'About' and 'Quit' | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L717), [2](boenken_menu.png) |
| R4.2 | When the players leave the game by pressing Escape, the menu is shown again | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L732) |
| R4.3 | 'About' shows the version of the game, its history and its license | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L744) |
| R4.4 | The arena is black, with a red player at the left, a blue player at the right, green balls and white goalposts | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L758), [2](boenken.png) |
| R4.5 | A line shows in which direction a player looks | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L775), [2](boenken.png) |
| R4.6 | The arena shows the score of both players | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L790), [2](boenken.png) |
| R4.7 | The keys of the players can be changed in the menu | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L809) |
| R4.8 | The size of the arena, the number of balls, the obstacles, the places at which the players start and the friction can be changed in the menu | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L818) |
| R4.9 | The balls, players and goalposts are drawn by the game itself, to prevent copyright issues | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L848), [2](boenken.png) |

## 5. Technical

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R5.1 | The code is at <https://github.com/richelbilderbeek/Boenken> | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L859) |
| R5.2 | Written in C++17 | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L865) |
| R5.3 | The game uses Qt 6 | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L871) |
| R5.4 | The game is free software, with the GPL 3.0 license | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L878) |
| R5.5 | Boenken has a 100% code coverage | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L885) |
| R5.6 | Each requirement that can be tested by code, must be tested by code. Such requirements provide proof by a direct link to the test with which the requirement is tested | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L904) |

## 6. Platforms and release

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R6.1 | The game is cross-platform: it runs on Linux and Windows | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L918) |
| R6.2 | The Windows version can be downloaded and runs without installing Qt | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L925) |
| R6.3 | The game can be played in a web browser | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L932) |
| R6.4 | The game can be played on [itch.io](https://richelbilderbeek.itch.io/boenken) | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L939) |
| R6.5 | Every change to the game is uploaded to itch.io automatically | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L945) |
| R6.6 | The game can be downloaded as a Debian package, for Debian 13 and Ubuntu 24.04 or newer | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L952) |

## 7. Continuous integration

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R7.1 | A CI script checks that the game builds and that its tests pass | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L960) |
| R7.2 | A CI script checks that the code coverage is 100% | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L967) |
| R7.3 | A CI script checks that the desktop versions start and keep running | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L973) |
| R7.4 | A CI script checks that the browser version works, by playing it in a browser | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L979) |
| R7.5 | A CI script checks the style of all Markdown files | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L985) |
| R7.6 | A CI script checks the spelling of all Markdown files | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L991) |
| R7.7 | A CI script checks for broken links | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L997) |
| R7.8 | A CI script checks that the Debian package installs, runs and uninstalls on clean Debian and Ubuntu systems | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L1003) |
| R7.9 | The game's code coverage is displayed as a badge in the root `README.md` file | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L1014) |

## 8. Website

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R8.1 | There is a Zensical website about the game, that is updated by a CI script | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L1022) |
| R8.2 | The 'Play' page has the game, playable in the browser | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L1029) |
| R8.3 | The 'Devlog' page has the posts of the devlog on itch.io, newest first | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L1036) |
| R8.4 | The visitors of each page are counted with GoatCounter, without using cookies | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L1044) |
| R8.5 | The website has a page called 'Screenshots', which shows screenshots of new features in later releases | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L1051), [2](boenken.png) |
| R8.6 | The website of the game matches the theme of the game and uses in-game sprites as elements of that theme | Done | [1](https://github.com/richelbilderbeek/Boenken/blob/main/boenken_test.cpp#L1068), [2](screenshots/website.png) |
| R8.7 | Upon a new release, the devlog post is posted to LinkedIn | To do | [1](https://github.com/richelbilderbeek/Boenken/issues/2) |

<!-- markdownlint-enable MD013 -->
