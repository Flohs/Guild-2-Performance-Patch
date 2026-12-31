# Performance Patch for The Guild 2: Renaissance

Long games of *The Guild 2: Renaissance* drop to about one picture per second when you switch to the fastest game speed. This patch fixes the three biggest causes. In the same save, at the same busy hour, the game went from **about 1 to about 33 pictures per second**, with the same paths and the same market prices as before.

It also repairs a bug of the game that makes [workers run in circles](#workers-running-in-circles) in front of their workplace.

It is a single file. It changes no game rules and no balance, and your saves work with and without it.

**[Download sentry.dll](https://github.com/Flohs/Guild-2-Performance-Patch/releases/latest/download/sentry.dll)** (latest version, see [all releases](https://github.com/Flohs/Guild-2-Performance-Patch/releases)), then follow the [install guide](#install).

> Unofficial fan project, not connected with the developer or publisher of the game. Use it at your own risk, and keep the original file as described below.

## What it does

The game calculates the world in fixed steps: 10 per second at normal speed, 80 per second at the fastest. Drawing has to wait until those steps are done, because both run on the same processor core. In an old save with many people the steps use up almost all the time, and hardly any pictures are left. Three things wasted most of it:

| Cause | In the original | With the patch |
|---|---|---|
| **Crash reporter** | writes a small file every time a script function starts, hundreds of times per second | switched off |
| **Path finding** | keeps its lists in slow search trees and looks things up that it never uses | same search, same order, faster bookkeeping |
| **Market prices** | for every single price it searches all market slots one by one and counts all people of the town again; computer players ask for the price of 2, 4, 6, ... goods and start from zero each time | one pass over the used slots, a tight count, and each step continues from the last one |

The patch takes the place of `sentry.dll`, the file of the crash reporter, because the game loads it at every start. It then replaces a few functions in the running program. `GuildII.exe` itself is not changed on disk.

**Good to know:** while the patch is installed, the developer receives no automatic crash reports from your game.

## Workers running in circles

*Since version 1.0.1.* Workers leave their workplace, are teleported back inside, and leave again, over and over. They never get to work.

- **Cause:** if the entrance of a building lies on a spot nobody can walk on, the game teleports its workers in. After that, it sends them outside again before every errand, even if they only want to go to the anvil in the same smithy.
- **With the patch:** they leave the building only if they really have to go somewhere else. In a save with such a smithy, workers were teleported 13 times in ten minutes of game time, when they arrived and when they went home. Without the repair it was 136 times in only two minutes.
- **Still visible:** the entrance itself stays blocked, so you see one short teleport when a worker arrives or leaves.

The repair happens in memory while the game reads its script `Scripts/Library/f.lua`. The file on your disk stays as it is. If a mod has changed these lines, the patch leaves them alone.

## Measurements

One save with about 1,500 people, fastest game speed (8x), Intel i9-9900KF, 30 December 2026. The game was modded, and the mod was the same in all runs.

**Same save, same busy hour**, two to three runs each:

| Version | Pictures per second |
|---|---|
| Original | 0.9 – 1.7 |
| Crash reporter off | 1.7 – 4.1 |
| + faster path finding | 14.8 – 15.3 |
| **+ faster market prices (this patch)** | **33.0 – 34.5** |

**Time per simulation step** for the two replaced parts:

| Part | Original | Patch |
|---|---|---|
| Path finding | 2.5 ms | 0.8 ms |
| Market prices | 2.4 ms | 0.36 ms |

**Ten minutes at 8x**, old and new price code in turns, faster path finding always on: 23 pictures per second on average with the old code, 37 with the new. In the busiest quarter of that time: 12 and 32.

Expect a smaller difference at normal speed, in young games and in small towns. There is less to save there, and it has not been measured.

### Are the results really the same?

Old and new code were run side by side on real requests from the running game:

- more than 40,000 path searches: no difference
- 4.8 million price requests and 13.6 million stock lookups: no difference
- every good on all five markets, buying and selling, in 12 amounts from 1 to 100: no difference
- a save made with the patch loads and runs in the original game, without script errors

### Not tested yet

Sessions of several hours, multiplayer, a freshly started game, other versions than the one below, and Linux (Proton/Wine). Reports are welcome in the issues.

## Install

Made for `GuildII.exe` 5.23 (Steam). Close the game first. If you already use an older version of the patch, see [Update](#update).

1. Open the game folder. In Steam: right-click the game → *Manage* → *Browse local files*.
2. Rename `sentry.dll` to `sentry.dll.original`. Do not delete it.
3. Download [`sentry.dll`](https://github.com/Flohs/Guild-2-Performance-Patch/releases/latest/download/sentry.dll) from the latest release and put it into the game folder. The name has to be exactly `sentry.dll`, not `sentry (1).dll`.
4. Start the game as usual. There is nothing to set up.

If the game gets slow again later, Steam may have put the original file back, for example after an update or a file check. Repeat steps 2 and 3.

### Update

Close the game and replace `sentry.dll` in the game folder with the new one. Do not rename the old patch to `sentry.dll.original`: that name belongs to the original file of the game.

### Is it the right file?

The patch compares the program with the version it was made for. Functions it does not recognise are left as they are.

The file is not signed, and it changes a running program, so your browser or virus scanner may complain. You can check that you have the right file, or [build it yourself](src/README.md):

```
SHA-256 of sentry.dll, version 1.0.1
26dba57941eef525968636cab92ac2a81120221a020ec25548b9e0a68f61ba0b
```

In PowerShell: `Get-FileHash sentry.dll`

## Uninstall

1. Close the game.
2. Delete `sentry.dll` in the game folder.
3. Rename `sentry.dll.original` back to `sentry.dll`.

If you no longer have the original, let Steam fetch it: right-click the game → *Properties* → *Installed Files* → *Verify integrity of game files*. Your saves work with and without the patch.

## For developers

Source code, build script, explanation and test tools are in [`src`](src/README.md).

## License

[MIT](LICENSE). It covers the code and the DLL in this repository, not the game itself.
