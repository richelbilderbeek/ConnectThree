#!/usr/bin/env python3
"""Play the WebAssembly game on the 'Play' page of a built website.

Usage: test_play_page.py <URL of the play page>

The game must show its menu. Then, three humans play a game, which red wins.
After that, the menu must be shown again. Then, a human plays
against two computers, which must do their moves.
"""
import sys
import time

import cv2
import numpy
from playwright.sync_api import sync_playwright

TIMEOUT_SECS = 60
# How well an image is recognized, at most 1.0
MIN_MATCH = 0.98
SQUARE_SIZE = 50
N_COLS = 16
N_ROWS = 8
# The players take turns: after the last move, red has three in a row
RED_WINS = ((0, 0), (0, 2), (0, 4), (1, 0), (3, 2), (3, 4), (2, 0))


def read_sprite(name):
    return cv2.imread(f"ConnectThree{name}.png")


def main():
    url = sys.argv[1]
    errors = []
    with sync_playwright() as playwright:
        browser = playwright.chromium.launch()
        page = browser.new_page(viewport={"width": 1280, "height": 900})
        page.on("pageerror", lambda error: errors.append(str(error)))
        page.on("console", lambda m: print(f"console: {m.text}"))
        page.goto(url)
        frame = page.locator("iframe")

        def find(name):
            """Get the places in the game at which this image is."""
            data = numpy.frombuffer(frame.screenshot(), numpy.uint8)
            shot = cv2.imdecode(data, cv2.IMREAD_COLOR)
            # Compare absolute colors, as an empty square is nearly even
            diff = cv2.matchTemplate(shot, read_sprite(name),
                                     cv2.TM_SQDIFF_NORMED)
            # Best matches first, ignore the shifted copies of these
            rows, columns = numpy.where(diff < 1.0 - MIN_MATCH)
            places = []
            for i in numpy.argsort(diff[rows, columns], kind="stable"):
                x, y = int(columns[i]), int(rows[i])
                if all(max(abs(x - a), abs(y - b)) > SQUARE_SIZE // 2
                       for a, b in places):
                    places.append((x, y))
            return places

        def wait_for(name, number):
            print(f"Waiting for {number} x {name}")
            deadline = time.time() + TIMEOUT_SECS
            places = find(name)
            while time.time() < deadline and len(places) != number:
                time.sleep(0.2)
                places = find(name)
            assert len(places) == number, f"{name} at {places}"
            return places

        def click(x, y):
            frame.click(position={"x": x + SQUARE_SIZE // 2,
                                  "y": y + SQUARE_SIZE // 2})

        def start():
            """Click 'Start', which is left of the players."""
            print("Clicking 'Start'")
            x, y = find("Player1")[0]
            click(x - 95, y)
            board = wait_for("Empty", N_COLS * N_ROWS)
            return min(p[0] for p in board), min(p[1] for p in board)

        # The menu: all players are human
        wait_for("ComputerGrey", 3)
        assert not errors, errors
        left, top = start()
        for i, (column, row) in enumerate(RED_WINS):
            wait_for("Empty", N_COLS * N_ROWS - i)
            click(left + column * SQUARE_SIZE, top + row * SQUARE_SIZE)

        print("Clicking on the winner, which is shown in the middle")
        time.sleep(1)
        size = frame.bounding_box()
        frame.click(position={"x": size["width"] // 2,
                              "y": size["height"] // 2})

        computers = wait_for("ComputerGrey", 3)
        print("Making blue and green computers")
        for x, y in sorted(computers, key=lambda place: place[1])[1:]:
            click(x, y)
        wait_for("Computer2", 1)
        wait_for("Computer3", 1)
        left, top = start()
        click(left, top)
        # After the move of red, both computers do one move
        wait_for("Empty", N_COLS * N_ROWS - 3)
        # It is the turn of red again: there also is a symbol below the board
        wait_for("Player1", 2)
        assert not errors, errors
        browser.close()
    print("OK: the game can be played")


if __name__ == "__main__":
    main()
