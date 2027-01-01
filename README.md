# Decay

A turn-based ASCII adventure by Jorge Baptista. You made an oath to rid a village of goblins. Follow their tracks, risk a roll of the dice and bring the villagers home. Every step costs an hour. At night, you see less and goblins move more often.

![A game of Decay in the browser](preview.png)

## Play

[Play Decay on itch.io](https://jorgebaptista.itch.io/decay) · [Download the latest release](https://github.com/jorgebaptista/game-decay/releases/latest)

Open the browser build's `index.html`, or extract the Windows ZIP and run `Decay.exe` on 64-bit Windows 10 or 11. Both versions work offline. The browser build also has touch controls. Each run starts fresh.

| Action | Key |
| --- | --- |
| Easy, Normal, Hard | E, N, H |
| North, south, east, west | Arrow keys in Windows and browser, or N, S, E, W |
| Roll dice or continue | Enter or Space |
| Accept or decline | Y or N |
| Guide, restart, quit | ?, R, Q |

You are `P`. Defeat every `@` to win. A `?` hides equipment or a trap. Walking into a wall (`#`) costs two stamina. Each of the six items has its own ASCII drawing above the open chest. Compare your current and proposed skill, maximum stamina and maximum luck before equipping it. The numbers in parentheses include the cost of giving up your old item. You can carry one item. Anything you leave behind is lost.

Day and night each last 12 moves. The clock counts down to dusk or dawn. The visible map shrinks at night, but the tiles keep their size. In the browser, a small oil lamp casts light around `P`. The glow is cosmetic. With reduced motion enabled, the light stays steady and the chest opens instantly.

Goblins are the only enemy. Each run starts with 4–7 on Easy, 7–12 on Normal or 15–25 on Hard. Each goblin has its own skill and stamina. At night their chance to attempt a move rises from 30% to 90% per step. A goblin that enters combat at night gains 1 skill and starts with 4 less stamina. The displayed stats already include both changes. Combat takes no world time, so the bonus lasts for the whole fight.

In combat, each side adds two dice to its skill. The higher score deals two damage. Ties do nothing. Spend one luck point to try to improve the outcome. A roll at or below your luck before spending succeeds. A miss makes the outcome worse. Winning a fight restores some stamina. At zero stamina, your run ends.

## Build and test

The console and web versions share a C++17 game. Run these commands from the repository root with Python 3.10+ and a recent GCC (`g++`). Windows packaging uses MSYS2 UCRT64 with static GCC runtimes.

```sh
python build.py test
python build.py native
python build.py web --docker
```

The last command uses Docker and the pinned Emscripten SDK. With Emscripten 4.0.10 already active, use `python build.py web` instead. For Visual Studio 2022 or 2026 with Desktop development with C++, open `decay.sln` and choose Release x64.

- `build/Decay-windows.zip` contains the Windows executable and license. Never distribute a Debug build.
- `build/Decay-web.zip` contains a self-contained `index.html` at the archive root and the license. On itch.io choose **HTML**, mark this ZIP playable in the browser and set the embed to 900 × 640. Enable mobile support. Attach the other ZIP as a Windows download.
- To replay a win and a loss in a sandboxed iframe with Chrome installed, run `uv run --with playwright python tests/browser.py` after building the web ZIP.

## Origins

Decay started as a C++ university project in 2021. The [original prototype](https://github.com/jorgebaptista/game-decay/tree/b891ccab967aae5c3eed17cca34935ce32fc32f8) preserves the coursework-era class design. This edition uses one turn-based game loop with separate console and browser interfaces. The game draws the title landscape with colored ASCII characters. The browser build embeds Decay Woodcut, a fixed-width alphabet drawn for this game and included under the project's MIT license. Codex assisted with the new implementation, artwork and text.

[MIT license](LICENSE)
