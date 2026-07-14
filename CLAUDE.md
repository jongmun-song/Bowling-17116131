# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project

Implementation of the classic Bowling Game Kata (Uncle Bob) in C++. Spec:
https://gist.github.com/jeonghwan-seo/662e65f320fe0f0f3ce654ed464e89a8

- Input: a valid sequence of rolls for one game (no validation of illegal rolls/frame counts required).
- Required API: a `Game` class with
  - `void roll(int pins)` — called once per roll
  - `int score()` — returns the total score for the game
- Scoring rules: 10 frames; spare = 10 pins over 2 rolls (+ next 1 roll bonus); strike = 10 pins on
  first roll (+ next 2 rolls bonus); 10th frame allows up to 3 rolls when a spare/strike is rolled.

## Build

Visual Studio solution/project (no CMake). Build with MSBuild directly:

```
"C:\Program Files\Microsoft Visual Studio\18\Community\MSBuild\Current\Bin\MSBuild.exe" bowling.vcxproj /p:Configuration=Debug /p:Platform=x64
```

- Valid `Configuration` values: `Debug`, `Release`.
- Valid `Platform` values: `Win32`, `x64` (the gtest NuGet package below ships binaries for both, plus arm/arm64).
- Output binary: `x64\Debug\bowling.exe` (path varies with the Platform/Configuration used).

## Test

Tests use **GoogleTest (gtest)**, written directly in `main.cpp` with `TEST(...)` macros — there is no
separate test project/executable; the single `bowling.exe` target *is* the test binary.

Run all tests by executing the built binary:

```
x64\Debug\bowling.exe
```

To run a single test, use gtest's built-in filter flag:

```
x64\Debug\bowling.exe --gtest_filter=AssertionTest.BasicEquality
```

### gtest dependency

gtest is installed via NuGet: `Microsoft.googletest.v140.windesktop.msvcstl.static.rt-dyn` (v1.8.1.8),
referenced through `packages.config` (not `PackageReference`). This package ships prebuilt static libs
per PlatformToolset (v140–v145) and links `gtest_main.lib`, so **do not** define your own `main()` in
this project — linking a custom `main` alongside `gtest_main.lib` causes a duplicate-symbol link error.
Just write `TEST(...)` blocks; the linked `gtest_main` provides the entry point and calls
`RUN_ALL_TESTS()`.

If you see MSVC compile errors referencing `std::tr1::tuple`, it means an old, ABI-incompatible gtest
package (e.g. plain `gtest` 1.7.0, prebuilt for VS2013) got reintroduced — that package cannot link
against this project's modern toolset. Use the `Microsoft.googletest.v140...` package instead, since
its binaries are ABI-compatible across the v140–v145 toolset family.

## Adding new source files

New `.cpp`/`.h` files must be registered in both `bowling.vcxproj` (`ClCompile`/`ClInclude` items) and
`bowling.vcxproj.filters` — MSBuild does not glob source directories automatically.
