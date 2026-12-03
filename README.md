# Advent of Code 2026 in C++ and WebAssembly

This project builds C++20 solutions for the command line and for a page on lunarised.com. Hugo renders the page and its normal head, navigation, and footer. This repository supplies a Hugo template and the static WebAssembly assets. Visitors can run a solution against their own input and read its source; the input stays in their browser.

`day00.cpp` is a setup demo, not an Advent of Code answer. It counts nonempty lines and sums one integer per line.

## Requirements

- CMake 3.21 or later and a C++20 compiler for native builds.
- [Emscripten SDK](https://emscripten.org/docs/getting_started/downloads.html) 7.0.1 and Ninja for WebAssembly builds.
- Hugo for the website build.

Emscripten is installed in this checkout at `.tools/emsdk/` for this machine. That directory is Git-ignored. On another machine, install 7.0.1 and activate its environment before building.

## Native build

```sh
cmake -S . -B build/native -DCMAKE_BUILD_TYPE=Release
cmake --build build/native --config Release
./build/native/aoc2026 day00 examples/day00.txt
```

On Windows, use `aoc2026.exe`. With a Visual Studio generator it is under `build/native/Release/`; with Ninja it is directly under `build/native/`. You can also pipe input to standard input. Put personal inputs in `inputs/`, which is Git-ignored.

The runner shows a separate solve time for each part. Timing starts after the input has been split into lines, so it excludes file reading and input preparation.
For fast browser solves, the runner repeats the solver for about 50 ms and shows the average time per call and the number of timed runs. This avoids displaying `0.000 ms` when a single call is shorter than the browser clock's resolution. Solver functions should be deterministic and avoid side effects because the browser may call them more than once.

## WebAssembly and Hugo package

Activate Emscripten in your terminal first. On macOS/Linux, source `emsdk_env.sh`. On Windows, use Command Prompt and run `call .tools\emsdk\emsdk_env.bat` from the project root. Then:

```sh
emcmake cmake -S . -B build/web -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/web
```

The result is `build/web/hugo/`. It contains:

```text
content/aoc/_index.md        Page title and URL
layouts/aoc/list.html        Hugo page template
static/aoc/                  JavaScript, WebAssembly, CSS, day list, samples, and C++ source
```

Copy the **contents** of `build/web/hugo/` into the root of the lunarised.com Hugo repository. For example, from this project root:

```sh
cmake -E copy_directory build/web/hugo /path/to/lunarised.com
```

Then run `hugo server` in the website repository and open `/aoc/`. Hugo uses its existing `head.html`, `header.html`, and `footer.html` partials; the puzzle stylesheet only styles the workbench. The website repository already has the Advent of Code navigation link. This copy step is for local preview; the live site is built automatically.

## GitHub automation

This project lives at [lunarised/AdventOfCode2026](https://github.com/lunarised/AdventOfCode2026) on the `main` branch. Push a new day here; you do not need to commit its generated files to the website repository.

The workflow in `.github/workflows/notify-website.yml` sends an `aoc-updated` event to the private `lunarised/lunarised.com` repository after a push to `main`. Its `SITE_DISPATCH_TOKEN` secret authorizes that event. The website workflow then runs on the web server, checks out both repositories, builds the WebAssembly package with Emscripten, overlays its Hugo files, builds the site, and publishes it to nginx. A new day needs only a commit and push in this repository.

The AoC repository is public, so the website workflow can check it out without a separate credential. Keep personal inputs in the ignored `inputs/` directory.

## Add a day

1. Copy `templates/dayNN.cpp` to `src/days/day01.cpp` (then `day02.cpp`, and so on).
2. Change its namespace to match the filename, such as `namespace day01`.
3. Implement `std::string solve1(const aoc::Input& input)` and `std::string solve2(const aoc::Input& input)`, returning one answer from each. `aoc::Input` is a vector of strings, one per input line. Empty lines are retained, and a final newline does not add an extra line.
4. Add optional variants such as `std::string solve1Branchless(const aoc::Input& input)` or `solve2Fast` in the same day namespace. Any function whose name starts with `solve1` or `solve2` and has that signature is discovered when CMake configures and is run with its own answer and solve time.
5. Put a public sample in `examples/dayNN.txt` to prefill the browser input for that day. Keep personal puzzle inputs in the ignored `inputs/` directory.
6. Rebuild the native executable and Hugo package. Editing a day source or adding a sample causes CMake to rescan on the next build.

CMake discovers `day00.cpp` through `day12.cpp` automatically. Each rebuilt package includes the current day's code for the page's source viewer. Keep private puzzle inputs out of `src/`; only source files are copied into the public package.

The source viewer highlights C++ in the browser with `web/highlight.js`; its token colours are scoped to the AoC page in `web/style.css`. To check the highlighter, run `node --test web/highlight.test.mjs`.
