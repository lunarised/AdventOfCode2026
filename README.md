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
static/aoc/                  JavaScript, WebAssembly, CSS, day list, and C++ source
```

Copy the **contents** of `build/web/hugo/` into the root of the lunarised.com Hugo repository. For example, from this project root:

```sh
cmake -E copy_directory build/web/hugo /path/to/lunarised.com
```

Then run `hugo server` in the website repository and open `/aoc/`. Hugo uses its existing `head.html`, `header.html`, and `footer.html` partials; the puzzle stylesheet only styles the workbench. Add `<a href="/aoc/">Advent of Code</a>` to the website repository's `layouts/partials/header.html` to show the new page in the site's navigation.

The website's normal Hugo build produces the pages for nginx. Until the website deployment workflow is configured, rebuild this package and copy it into the website source whenever solutions change.

## GitHub automation

This folder is a local Git repository on `main`, with `origin` set to `https://github.com/lunarised/advent-of-code-2026.git`. Create an empty GitHub repository with that owner and name, choose its visibility, and leave GitHub's README, licence, and `.gitignore` options unchecked. Configure the secret below before the first push, then run `git push -u origin main`.

The workflow in `.github/workflows/notify-website.yml` requests a lunarised.com rebuild after a push to this repository's `main` branch. It needs a `SITE_DISPATCH_TOKEN` secret with access to the private `lunarised/lunarised.com` repository. The website workflow must accept the `aoc-updated` `repository_dispatch` event, check out both repositories, build this project with Emscripten, copy `build/web/hugo/` into the website checkout, build Hugo, and deploy the result. The dispatch workflow alone does not deploy the site.

If this AoC repository is private, the website workflow also needs a credential to check it out. Making the AoC repository public simplifies that step; keep personal inputs in the ignored `inputs/` directory either way.

## Add a day

1. Copy `templates/dayNN.cpp` to `src/days/day01.cpp` (then `day02.cpp`, and so on).
2. Change its namespace to match the filename, such as `namespace day01`.
3. Implement `aoc::Result solve(std::string_view input)` and return both answers as strings.
4. Rebuild the native executable and Hugo package.

CMake discovers `day00.cpp` through `day12.cpp` automatically. Each rebuilt package includes the current day's code for the page's source viewer. Keep private puzzle inputs out of `src/`; only source files are copied into the public package.
