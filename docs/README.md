# Connect Three

Connect Three is a turn-based tic-tac-toe-like game
for one, two or three players
and one of [Richèl Bilderbeek's games](https://richelbilderbeek.github.io/games/).

![Connect Three](connect_three.png)

- [Play it in your browser](play.md)
- [Download the Windows version](https://richelbilderbeek.github.io/ConnectThree/connect_three_windows.zip): unzip it and run `connect_three.exe`
- [Download the Debian package](https://richelbilderbeek.github.io/ConnectThree/connect_three.deb), for Debian 13 and Ubuntu 24.04 or newer:
  see [how to install it](#install-on-debian-and-ubuntu)
- [Manual](manual.md)
- [History](history.md)

## Install on Debian and Ubuntu

Download and install the package:

```bash
wget https://richelbilderbeek.github.io/ConnectThree/connect_three.deb
sudo apt install ./connect_three.deb
```

Then start Connect Three from the menu, or run `connect_three`.
To remove it again, run `sudo apt remove connect-three`.
