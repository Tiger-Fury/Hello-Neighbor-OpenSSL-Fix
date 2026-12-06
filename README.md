# Hello Neighbor — OpenSSL Startup Fix

**Made by Tiger Fury**

![Hello Neighbor artwork](assets/hello-neighbor.webp)

Repairs the old OpenSSL SHA-1 implementation embedded in the inspected Steam build of Hello Neighbor. The broken routine overwrites RAX, which it later uses to restore saved registers and the stack. This ASI applies the two-instruction correction published by OpenSSL, using R8 for the next-input pointer instead.

## Download

Download the ASI package from [Releases](https://github.com/Tiger-Fury/Hello-Neighbor-OpenSSL-Fix/releases). Version 0.1.0 passed synthetic validation and was confirmed working in-game by the user.

## Install

1. Close the game.
2. Copy **winmm.dll**, **winmm.ini**, and **HelloNeighborOpenSSLFix.asi** into:

   `Hello Neighbor\HelloNeighbor\Binaries\Win64`

   They must sit beside **HelloNeighbor-Win64-Shipping.exe**, not beside the small HelloNeighbor.exe launcher in the installation root.
3. Remove the previous `OPENSSL_ia32cap` Steam launch option for this test, then launch the game normally from Steam. The ASI does not require that option or the CMD launcher.

If you already use a winmm.dll or an ASI loader here, keep a backup and resolve that loader conflict before installing. The inspected installation had no DLL in this directory.

## What it changes

- Applies two guarded, one-byte instruction changes in the loaded EXE only.
- Retains the accelerated SHA implementation, applying its upstream bug fix rather than disabling CPU features globally.
- Leaves the on-disk EXE, system environment settings, saves, graphics settings and other games unchanged.
- Validates the x64 PE timestamp, image size, complete instruction sequence and matching epilogue before writing. Unsupported builds are skipped.

This is an OpenSSL startup repair, not a renderer or general stability patch. The rest of the old OpenSSL library is not upgraded.

## Supported inspected build

- HelloNeighbor-Win64-Shipping.exe, file version 4.20.2.0
- PE timestamp: 0x5db99258; SizeOfImage: 0x351c000
- SHA-256: `acf4fc4f5a3e366f11229d0206ea8b3c82193673f446aa15f584870dd5dee536`

Other editions/revisions are untested. The plugin uses module-relative addresses with the above guards and supports ASLR.

## Validation and diagnosis

Compiled for x64 with a static C++ runtime. A synthetic image harness verified the exact two-byte change, repeated-call handling, changed-code rejection, changed-version rejection, bounds and null inputs. Neither the game nor the downloaded ASI loader was executed by the build tools. The user subsequently tested the ASI in-game and confirmed it works correctly.

The plugin exports InitializeASI and GetFixStatus. Debug output reports whether the repair was applied. Status values: 1 applied, 2 already repaired, 3 unsupported image, 4 memory protection failure, 5 final protection/cache operation failure.

The included loader configuration loads the ASI during loader initialization, before the game's startup code can hit OpenSSL. The plugin does not create threads, load additional libraries or show dialogs from its initialization routine.

## Remove

Delete the three added files. You can restore the previous Steam launch option if needed. No game file restoration is required.

## Source and credits

Source is included in Source/. Build using Source/build.cmd with Visual Studio C++ x64 tools and a Windows SDK installed. This also runs the synthetic tests, not the game. No Python is required to use or rebuild this plugin.

- ASI implementation and packaging: Tiger Fury.
- Underlying fix: [OpenSSL upstream commit 7123aa81](https://github.com/openssl/openssl/commit/7123aa81e9fb19afb11fdf3850662c5f7ff1f19c), Andy Polyakov; reviewed by Tim Hudson.
- Loader: [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader), ThirteenAG and contributors. Official x64 release v10.1.2, included as winmm.dll. Its MIT license is included separately.
- Background: [Intel's OpenSSL SHA crash explanation](https://www.intel.com/content/www/us/en/developer/articles/troubleshooting/openssl-sha-crash-bug-requires-application-update.html).

This is an unofficial community fix, not affiliated with the game developer or publisher.
