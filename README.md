# The Verbalizer for the M-VAVE FM-1

Unofficial firmware that turns the M-VAVE FM-1 into **The Verbalizer**, a four-voice vocal-tract synthesizer that speaks phonemes and words from the keys. It is not made, endorsed or supported by M-VAVE. Installing it is at your own risk; how to go back to M-VAVE's firmware is described below.

![The Verbalizer on the FM-1's screen](fmhub-screen.png)

The Verbalizer was first built on a Parallax Propeller. Its sound engine is a C port of Chip Gracey's `VocalTract`, which matches the original sample for sample, with his `StereoSpatializer` spreading the four voices from left to right. PLAY sings five songs written for it, SHANTY, LOUNGE, CHIP, FOLK and WEAVE, whose key, chords, groove, words and echo the knobs bend, and four loops (SEQ 1 to 4) with three voices written and the fourth left for the player to sing or record. It also sings his two "singing monks" demos, and an arranger takes them apart: SEQ opens pages where the hymn's four parts are re-voiced (on words or keystrokes too), muted, re-ordered, written and recorded over from the keys with REC, and saved as six arrangements, which PLAY plays, the keys play over (on the Parts page in a part's voice), and MIDI clock and transport keep in time. SEL shows a title page about it.

This repository is the **complete source of the firmware**: M-VAVE's open FM-1 firmware, [fm1_open](https://github.com/m-vave/fm1_open) V14 (commit `4c7496d`), with the Verbalizer built in and the stock instrument taken out. The Verbalizer itself is developed in [antfriend/MVAVE-FM1-Verbalizer](https://github.com/antfriend/MVAVE-FM1-Verbalizer): the engine, its tests, the documentation and the installer that produces this tree.

## Playing it

- How to play: [controls](https://github.com/antfriend/MVAVE-FM1-Verbalizer/blob/main/docs/controls.md) and the [firmware notes](https://github.com/antfriend/MVAVE-FM1-Verbalizer/blob/main/firmware/README.md).
- Installing, and going back to M-VAVE's V15: the [Install section](https://github.com/antfriend/MVAVE-FM1-Verbalizer#install) of the development repository.

Good to know before you install:

- Installing replaces the FM-1's own instrument, sequencer, projects and samples. Back them up first with M-VAVE's tools.
- The words and consonants added to the original are rough: they have not been tuned by ear yet.
- Known issue: hundreds of notes a second over USB MIDI, far beyond playing by hand, can restart the FM-1. It comes back by itself with the saved sound.
- Tested on one FM-1: USB, DIN and Bluetooth MIDI, Bluetooth audio, SAVE, battery, and installing from and back to M-VAVE's V15. As a Bluetooth MIDI host it connects to a keyboard and reconnects to it by itself. Speech sent over USB MIDI.
- On an FM-1 that has had M-VAVE's V15 on it, the first SAVE asks "STOCK DATA THERE - SAVE TO REPLACE": press SAVE again within 3 seconds. It replaces the end of the stock sample bank, which the Verbalizer does not use.

## What changed from fm1_open

- `app/verbalizer/`: the Verbalizer engine (portable C, MIT) and its glue to the FM-1. These files are copied from the development repository; change them there, not here.
- `app/screen.c`, `app/project.c`, `app/midi_router.c`, `app/transfer.c`: the Verbalizer's pages and controls, its stored sound, MIDI from every input to the Verbalizer, and the audio counters request. They replace M-VAVE's instrument, projects, router and file transfers.
- `app/board/audio.c`, `app/instrument.h`, `web/engine/`: small changes so the audio interrupt renders the Verbalizer, and the browser simulator runs it.
- Removed: M-VAVE's instrument sources (`fm_factory`, `fm_library`, `presets`, `samples`). The binary SDK is unchanged and still linked, as the SDK requires, but its FM engine is never called.

M-VAVE's original README for fm1_open is kept as [README.fm1_open.md](README.fm1_open.md) ([简体中文](README.fm1_open.zh-CN.md)).

## Building

Windows only, as for fm1_open. Firmware builds need **JieLi Windows toolchain 2.5.3** (PI32v2 clang 4.0.1): [download the 2.5.3 installer from JieLi](https://jl-update.oss-cn-shenzhen.aliyuncs.com/2.5.3.exe) and follow the [installation guide](https://doc.zh-jieli.com/Tools/zh-cn/dev_tools/dev_env/jl_toolchain.html). The build checks all 22 toolchain files against `sdk/manifest.json`; the expected SHA-256 of `pi32/bin/clang.exe` is `d4bc97cf421c1ccc373dd8924ce88720ff7457b3f1478d15df4aeda6ae923bce`. The browser simulator's first build downloads WASI SDK 27; set `FM1_WASI_SDK` to reuse an installation.

~~~powershell
# firmware only
powershell -ExecutionPolicy Bypass -File sdk\Build.ps1 -FirmwareOnly -Toolchain C:\JL\pi32
# browser simulator: build/preview/index.html
powershell -ExecutionPolicy Bypass -File tools\Build-Web.ps1 -LocalPreview
# install page with the firmware inside, pointing at this source
powershell -ExecutionPolicy Bypass -File sdk\Build.ps1 -Package -Toolchain C:\JL\pi32 -SourceUrl <https URL of this tree at the release tag>
# then replace the page's stock sample-bank step with the Verbalizer's quick start
python tools\finish_install_page.py build\official-web\FM1-Official-Open-Source.html
~~~

`tools/finish_install_page.py` (from the development repository's `firmware/`, MIT) changes the built page only: after an update, M-VAVE's page checks the stock sample bank, which the Verbalizer does not have, and then tells the player to write one, which can reach the sector where the Verbalizer keeps its SAVE. `sdk/Update.html.in` itself is checked by hash in `Build.ps1` and stays as M-VAVE wrote it. Release pages from 1.2.0 on are finished this way.

Outputs: `build/dx7/generated/FM1_OFFICIAL_OPEN.fwsc` (the firmware package) and `build/official-web/FM1-Official-Open-Source.html` (a local install page). More detail, including the M-VAVE build options, is in [README.fm1_open.md](README.fm1_open.md#build).

## Licences and credits

- The firmware, like fm1_open, is **GPL-3.0 with the FM1 SDK linking exception**: see [LICENSING.md](LICENSING.md) for the notice and the exception, and [LICENSE](LICENSE) for the GPL. The binary SDK keeps its own terms: see [THIRD_PARTY.md](THIRD_PARTY.md). Both apply to any build you distribute.
- `VocalTract`, `StereoSpatializer` and the singing demos: Chip Gracey, Parallax, MIT. Their notices are kept in the files under `app/verbalizer/`.
- The Verbalizer and its engine port: Dan Ray, MIT where the files say so.
- fm1_open: M-VAVE (珠海笙科智能科技有限公司).
