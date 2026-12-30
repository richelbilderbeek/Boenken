# Boenken

Boenken is a two-player game that is a mix between soccer and billiards,
and one of [Richèl Bilderbeek's games](https://richelbilderbeek.github.io/games)

![Boenken](boenken.png)

- [Play Boenken in your browser](play.md) or at [itch.io](https://richelbilderbeek.itch.io/boenken)
- [Download the Windows version](https://richelbilderbeek.github.io/Boenken/boenken_windows.zip):
  unzip it and run `boenken.exe`
- [Download the Debian package](https://richelbilderbeek.github.io/Boenken/boenken.deb),
  for Debian 13 and Ubuntu 24.04 or newer: see [how to install it](#install-on-debian-and-ubuntu)

## How to play

Each player controls a ball and tries to push the green ball
into the goal of the other player.
A player can only accelerate and turn right:

Player |Accelerate|Turn right
-------|----------|----------
Red    |W         |D
Blue   |Up        |Right

The keys can be changed in the 'Set controls' menu.
Press Escape to go back to the menu.

![The Boenken menu](boenken_menu.png)

## Install on Debian and Ubuntu

Download and install the package:

```bash
wget https://richelbilderbeek.github.io/Boenken/boenken.deb
sudo apt install ./boenken.deb
```

Then start Boenken from the menu, or run `boenken`.
To remove it again, run `sudo apt remove boenken`.
