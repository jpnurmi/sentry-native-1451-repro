# sentry-native-1451-repro

Starting point for reproducing [getsentry/sentry-native#1451](https://github.com/getsentry/sentry-native/issues/1451):
a crash (`crashpad::'anonymous namespace'::HandleAbortSignal`) reported by the
Crashpad handler on clean shutdown when Sentry Native is used alongside SDL and
PhysFS.

**This project does not currently reproduce the crash** — it shuts down
cleanly. It's intended as a scaffold for the original reporter (or anyone
else) to extend until the failure surfaces.

## What it does

`main.cpp` initializes Sentry, SDL, and PhysFS, opens a dummy SDL window,
pumps the event loop for two seconds (so SDL/Crashpad background threads
actually spin up), and returns. Shutdown runs via `std::atexit` handlers in
reverse init order: `PHYSFS_deinit` → `SDL_Quit` → `sentry_close` — mirroring
the shutdown sequence from the original bug report.

## Pinned versions

Selected as the latest stable releases available when the issue was filed
(2025-11-15):

| Dependency      | Version                                       |
| --------------- | --------------------------------------------- |
| sentry-native   | `0.12.1` (as in getsentry/sentry-native#1451) |
| SDL             | `release-3.2.26` (2025-10-30)                 |
| PhysFS          | `release-3.2.0` (2022-09-30)                  |

## Build

```sh
gh repo clone jpnurmi/sentry-native-1451-repro -- --recurse-submodules
cd sentry-native-1451-repro
cmake -B build
cmake --build build
```

Pass `-DBUILD_SHARED_LIBS=ON` to build SDL, PhysFS, and Sentry as shared
libraries.

## Run

```sh
./build/sentry-native-1451-repro
```
