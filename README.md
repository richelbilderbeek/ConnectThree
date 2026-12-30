# Connect Three

<!-- markdownlint-disable MD013 --><!-- Badges cannot be split up over lines, hence will break 80 characters per line -->

[![Build game](https://github.com/richelbilderbeek/ConnectThree/actions/workflows/build_game.yaml/badge.svg?branch=main)](https://github.com/richelbilderbeek/ConnectThree/actions/workflows/build_game.yaml)
[![Check build](https://github.com/richelbilderbeek/ConnectThree/actions/workflows/check_build.yaml/badge.svg?branch=main)](https://github.com/richelbilderbeek/ConnectThree/actions/workflows/check_build.yaml)
[![check_links](https://github.com/richelbilderbeek/ConnectThree/actions/workflows/check_links.yaml/badge.svg?branch=main)](https://github.com/richelbilderbeek/ConnectThree/actions/workflows/check_links.yaml)
[![Check Markdown](https://github.com/richelbilderbeek/ConnectThree/actions/workflows/check_markdown.yaml/badge.svg?branch=main)](https://github.com/richelbilderbeek/ConnectThree/actions/workflows/check_markdown.yaml)
[![Check spelling](https://github.com/richelbilderbeek/ConnectThree/actions/workflows/check_spelling.yaml/badge.svg?branch=main)](https://github.com/richelbilderbeek/ConnectThree/actions/workflows/check_spelling.yaml)
[![codecov](https://codecov.io/gh/richelbilderbeek/ConnectThree/branch/main/graph/badge.svg)](https://app.codecov.io/gh/richelbilderbeek/ConnectThree/tree/main)
[![Create Zensical website](https://github.com/richelbilderbeek/ConnectThree/actions/workflows/create_zensical_website.yaml/badge.svg?branch=main)](https://github.com/richelbilderbeek/ConnectThree/actions/workflows/create_zensical_website.yaml)

<!-- markdownlint-enable MD013 -->

A turn-based tic-tac-toe-like game for one, two or three players, in C++ and Qt 6.

![Connect Three](docs/connect_three.png)

* [Go to the nicely rendered website](https://richelbilderbeek.github.io/ConnectThree/)
* [Play it in your browser](https://richelbilderbeek.github.io/ConnectThree/play/)

## Build

On Debian or Ubuntu:

```bash
sudo apt install build-essential qt6-base-dev
qmake6 connect_three.pro
make
./connect_three
```

To build and run the tests:

```bash
qmake6 connect_three_test.pro
make
./connect_three_test
```

To build the Debian package:

```bash
sudo apt install build-essential debhelper qt6-base-dev
dpkg-buildpackage --build=binary --no-sign
```
