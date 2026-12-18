# Game Boy Abstracted
_For a long time i've been postergating learning C and more about computers, even more with these AI situation, I've been pushing it too further. I think Gameboy and C is a nice place to start._

> [!TIP]
> It's called _"Abstracted"_ because **ZGB** abstracts many **GBDK** operations, I don't even need to compare to **RGBDS**.

This repo is more like a _"lab"_ to learn **C**, **Retro Gaming**, developing **Game Boy** and **Game Boy Color** games _(prototype)_. I've choose to use [ZGB](https://github.com/Zal0/ZGB) instead of [GBDK](https://gbdk.org/) and [RGBDS](https://rgbds.gbdev.io/) because my lack of experience in low-level programming and computer knowledge.

Even tho, I'm having a great time _(not easy)_ following the tutorial and making my experiments with ZGB and C language.

It's not important but I'm using Linux, so I nedded to compile many tools by myself, like: `gbm2c`, `gbr2c`, `gbr2png` and `mod2gbt`, otherwise, `make` will fail.

## Run
If you have compiled those tools that will fail to run on Linux _(not applied on Windows)_, you just need to set an environment variable with the path of your ZGB and make from the `src` directory:
```bash
# In your shell, eg:
export ZGB_PATH="$HOME/Applications/bin/ZGB-2023.0/common"

# Inside game_dir/src
make
```

_No AI bullshit._
