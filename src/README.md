# Building and understanding the patch

A 32-bit DLL without C library and without Windows SDK. The game loads it under the name `sentry.dll`. In `DllMain` it checks the program, then redirects single functions of `GuildII.exe` to its own code.

## Files

| File | Content |
|---|---|
| `g2path.c` | path finding, start-up (`DllMain`), redirecting |
| `g2price.c` | market prices, stock and people counts; included by `g2path.c` |
| `g2script.c` | repair of the script `Library/f.lua` while the game reads it; included by `g2path.c` |
| `build.sh` | builds `build/g2path.dll` |
| `tools/bench.py` | replays recorded path searches with old and new code and compares them |
| `tools/prices.py` | compares and measures the price part |
| `tools/scripts.py` | shows whether the script was repaired |
| `tools/g2dll.py` | shared access to the DLL in a running test copy |

## Build

You need Git Bash and clang with lld.

- **LLVM:** install it from [llvm.org](https://llvm.org) to the usual folder, or set `LLVM_BIN` to the folder that holds `clang.exe` and `lld.exe`.
- **Unity:** an installation with WebGL support brings a suitable clang along. The script finds it by itself.

```bash
bash src/build.sh
```

Then copy `src/build/g2path.dll` into the game folder as `sentry.dll`.

The `sentry.dll` on the [releases page](https://github.com/Flohs/Guild-2-Performance-Patch/releases) was built with clang 22 from Unity 6000.5.1f1. With the same compiler, your file differs from it only in the build time in the file header (offset 0x80 and following). Other compilers have not been tried, so check the result with the tools below.

Two of the options matter for identical results:

- **`-mlong-double-80 -mno-sse`:** the game calculates with the x87 unit in 64-bit precision. With SSE or 53-bit values, a few paths come out differently.
- **`-ffp-contract=off`**, and no `-ffast-math`: the order of the calculations has to stay as it is.

## Program version

Made for `GuildII.exe` 5.23 from Steam, always loaded at 0x400000:

```
SHA-256 4bf81144729bf7b914f978a24002b4d8155635385625295197f6fa0ead367662
```

`DllMain` compares the first bytes of every function before it changes anything. If a path function does not match, nothing is replaced at all. If a price function does not match, only the price part is left out, and the same goes for the script repair. For another version, find the functions again and adjust the addresses, the compared bytes, the two import addresses in `build.sh` (`GetProcAddress`, `GetModuleHandleA`) and the constants used as `F(0x...)`.

## How it works

**Loading.** The game expects Sentry functions in `sentry.dll`. It does not find them, releases the DLL and goes on without a crash reporter. The DLL therefore pins itself with `GetModuleHandleExA`. It then writes a `jmp` over the first bytes of each function. Small trampolines (`tStep`, `tA`, ...) keep the originals callable.

**Path finding.**

| Address | Function |
|---|---|
| 0x68d3d0 | one step of a search (A*) |
| 0x68c9a0 | clear a search |
| 0x68de30 | start a search |
| 0x633980 | the path finder's work for one simulation step |

The method of the game is sound: first A* over blocks of 16×16 cells, then cell by cell from waypoint to waypoint, spread over several steps. The bookkeeping was slow, with red-black trees for visited cells and for terrain costs. Now there is one small hash table per search and a table of terrain costs that is read again in every simulation step. Rare cases (errors, limits, the end of a search) still go to the original code.

**Market prices.**

| Address | Function |
|---|---|
| 0x7c77a0 | price of *n* goods |
| 0x7c73a0 | demand for a good |
| 0x781610 | people of a town |
| 0x7cd7b0 | stock of one good in a store |
| 0x7f11e0 | compares the goods of one building with one market |

- The stock is counted in one walk over the used slots instead of one tree search per slot number.
- People are counted in a tight loop with the type check stored per class.
- Stock, people and demand are remembered only while 0x7f11e0 runs, because they cannot change during one comparison.
- The price of the first *n* goods is continued for *n* + 2. It depends only on the stored values, so it cannot become outdated.
- Calls from any other thread go to the original.

**Script repair.** The game reads its scripts line by line in 0x5fa910. Both calls of `fgets` there (0x5fa983 and 0x5facf9) now go to `myGets`, which replaces three lines in `MoveTo` of `Library/f.lua`, if all three are the original ones.

Every save contains the text of the scripts, and for each running script the number of the instruction it has reached. Two rules follow from this. Break one, and scripts stop after loading with `attempt to concatenate a function value`:

- Never change a script text that comes from a save. That is why the repair is not in the Lua loader (0x860cd0), which gets those texts as well.
- The new lines must compile to exactly as many instructions as the old ones, with the call of `f_ExitCurrentBuilding` at the same place. In both versions `MoveTo` has 236 instructions.

The number of lines has to stay the same, too, because the game finds the file and line of an error by counting.

**Oddities copied on purpose.** Do not "repair" these, or the results will differ:

- For a cell that was already visited, the path finder compares the distance to the goal instead of the step to that cell.
- In a town above level 11, the demand formula adds the wrong value (0x7c74ed).
- Some comparisons use the unrounded value and then return the rounded one.

## Test

The tools need 64-bit Python 3 and a **separate copy** of the game folder. They read and write the memory of the running program, so they accept only programs named `G2Perf*.exe`.

1. Copy the game folder. In the copy, rename `GuildII.exe` to `G2PerfTest.exe` and put your DLL in as `sentry.dll`.
2. Start the copy with the argument `-fromLauncher`, load a save and note the process number (`<pid>`).
3. Run the tools from `src/tools`:

```bash
python bench.py <pid> 8192 1 03       # replay the last 8192 path searches, old against new
python prices.py <pid> 10 15 1 1      # 10 s: calculate every price both ways, then ask for all goods on all markets
python prices.py <pid> 10 15 0 0      # checking off again: measure
python scripts.py <pid>               # was the script repaired?
```

`bench.py` should report `different results: 0`, and `prices.py` should show `0` after every slash. `scripts.py` should show `repaired: 2`, because the game reads the file twice when it loads a save. After every change to the script repair, also load an old save, save again, load that save with and without the DLL, and look for `error while running script` in `logfile.log`.

Always switch the checking off before you compare frame rates, because it runs the old code as well.

The third number of `prices.py` switches the parts: 1 stock, 2 people, 4 price, 8 remembering within one comparison, 15 all, 0 as in the original.
