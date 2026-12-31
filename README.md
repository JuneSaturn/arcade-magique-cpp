![Snake](.github/images/snake-colorful.gif)

# Magic Arcade: Console Editions
Minigame bundles that run in the terminal, written in C and part of the [Magic Arcade](https://github.com/JuneSaturn/arcade-magique) project.

These projects are in early development.

## Editions

| Edition | Status |
| --- | --- |
| [Monochrome Console Edition](https://github.com/JuneSaturn/arcade-magique-cpp/tree/main/monochrome) | 🛠️ ONGOING |
| [Colorful Console Edition](https://github.com/JuneSaturn/arcade-magique-cpp/tree/main/colorful) | 🛠️ ONGOING  |

## Build
**Snake** is available now as a [pre-release](https://github.com/JuneSaturn/arcade-magique-cpp/releases/tag/v0.1.3). You can also build it yourself from the source code: clone this repository, then follow the steps below. Tested on **macOS Golden Gate**, **Windows 11**, and **Ubuntu 22.04 (Docker)**.

**For macOS and Linux:**
``` bash
cc -std=c11 colorful/src/snake.c colorful/src/core/*.c locales/*.c -o snake
./snake
```

**For Windows:**
``` shell
gcc -std=c11 colorful/src/snake.c colorful/src/core/keyinput.c colorful/src/core/save.c locales/locale.c locales/ko_KR.c locales/en_US.c locales/en_GB.c locales/fr_FR.c locales/fr_CA.c -o snake.exe
.\snake.exe
```

To build with the icon and metadata, use the Windows resource file (`.rc`):
``` shell
windres colorful/res/snake.rc -o snake_res.o
gcc -std=c11 colorful/src/snake.c locales/locale.c locales/ko_KR.c locales/en_US.c locales/en_GB.c locales/fr_FR.c locales/fr_CA.c snake_res.o -o snake.exe
.\snake.exe
```

* Replace `gcc` with `clang` if you use Clang from MSYS2.
* For the Monochrome edition, replace `colorful` with `monochrome` in both commands.
* Add `-O2 -static -s` to the `gcc` command to make a smaller, standalone build. (e.g., `gcc -std=c11 -O2 -static -s colorful/src/snake.c ...`)