# MixForge (Sound Advice)

Personal DJ software for beginners.

MixForge lets someone with no DJ experience import their own music, build playlists and blend songs together with smooth transitions. It is built for casual users, not for professional DJs, so the controls aim to be simple enough to learn in a few minutes.

## Download

**[⬇ Download for Windows](https://github.com/Stolly826/Sound-Advice/releases/latest/download/MixForge-1.0.0-Windows-x64-Setup.exe)** (Windows 10/11, 64-bit)

**[⬇ Download for macOS](https://github.com/Stolly826/Sound-Advice/releases/latest/download/MixForge-1.0.0-macOS-universal.dmg)** (macOS 11+, Apple Silicon or Intel)

- **Windows:** run the installer. If SmartScreen appears, click **More info**, then **Run anyway**.
- **macOS:** open the `.dmg` and drag **MixForge** to **Applications**. The first time, right-click MixForge and choose **Open**, then **Open** again (the app isn't notarized).

Release notes and known limitations are on the [Releases page](https://github.com/Stolly826/Sound-Advice/releases/latest) and in [RELEASE_NOTES.md](RELEASE_NOTES.md).

## Features

- **Music library**: import MP3 and WAV files. Each song can have a title, artist, genre and cover image, and duplicate uploads are caught. Sort the library by title, artist, genre, date added or BPM.
- **Automatic BPM detection**: songs are analyzed for tempo when they are imported.
- **Playlists**: create named playlists with descriptions, drag songs in from the library and reorder them, even while a song is playing.
- **Live mixing**: adjust volume, gain, pitch, speed and EQ while a song plays. You can also scratch, set loop points and skip to the previous or next song. A graph shows the song's volume, BPM and pitch over time.
- **Transitions**: blend one song into the next with five fade curves (Default, Linear, Exponential, Logarithmic and Constant Power). Each song has its own controls during the overlap, and transitions can be saved as presets.
- **Explicit lyric filter**: songs are transcribed on your computer, and any song containing a word from the explicit word list is labeled **EXPLICIT**. You can hide these songs or remove them from a playlist.
- **Mini player**: a player bar stays at the bottom of the window on every page and shows the current song and its progress. It also lets you pause, resume and seek.

## Usage

1. **Add songs.** Open **Songs** and choose **New Song**, or drag an MP3 or WAV file into the window.
2. **Make a playlist.** Open **Playlists**, choose **New Playlist**, give it a name and drag songs in from the library.
3. **Mix.** Play a playlist to open the mixing page, then use the sliders to change the song that is playing now and the song fading in next.
4. **Create a transition.** Open **Transitions** and pick the outgoing and incoming songs. Mark where the fade starts and ends, choose a fade curve, then save it.
5. **Edit markers.** To remove a loop or transition point, right-click it on the song's graph and choose **Remove Point**.

### Transcription

Song transcription runs locally through [whisper.cpp](https://github.com/ggerganov/whisper.cpp), so your audio is never uploaded. The first time you choose **Transcribe audio**, MixForge downloads the multilingual Whisper tiny model (about 75 MiB) from [ggerganov/whisper.cpp](https://huggingface.co/ggerganov/whisper.cpp) and saves it in your application data folder. That first download needs an internet connection, and later transcriptions use the saved model.

Transcripts are checked against the English terms shown by **Explicit word list** on a playlist. Matching songs are labeled **EXPLICIT**, and **Hide explicit** removes them from the playlist and its sidebar.

## Requirements

- **Windows 10 or 11.** MixForge was developed and tested on Windows.
- **Speakers or headphones.**
- **An internet connection** for the first build, which downloads the dependencies, and for the first transcription.

To build from source you also need:

- **CMake 3.22** or newer
- **A C++ compiler**, such as Visual Studio 2022 with the "Desktop development with C++" workload
- **Git**

CMake downloads the libraries automatically: [JUCE](https://github.com/juce-framework/JUCE) 9.0.3, [whisper.cpp](https://github.com/ggerganov/whisper.cpp) 1.7.6 and [TagLib](https://github.com/taglib/taglib) 2.0.2.

## Building

```bash
git clone https://github.com/Stolly826/Sound-Advice.git
cd Sound-Advice
cmake -B build
cmake --build build --config Release
```

If you already have JUCE cloned, you can skip its download:

```bash
cmake -B build -DFETCHCONTENT_SOURCE_DIR_JUCE=C:/path/to/JUCE
```

### Building the installer

After a Release build, package it with CPack:

```bash
cd build
cpack -C Release
```

This writes `MixForge-<version>-Windows-x64-Setup.exe` (Windows, needs [NSIS](https://nsis.sourceforge.io/) installed) or `MixForge-<version>-macOS-universal.dmg` (macOS) into `build/`. Pushing a `v*` tag runs [.github/workflows/release.yml](.github/workflows/release.yml), which builds both installers and publishes them as a GitHub Release.

## Release notes

See [RELEASE_NOTES.md](RELEASE_NOTES.md).

## License

MIT. See [LICENSE](LICENSE).
