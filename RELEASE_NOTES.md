# MixForge 1.0.0

## What's new

These are the changes made since the beta release.

- **Remove Point:** right-click a loop point, start point or fade marker on a song's graph and choose Remove Point to delete it. If two markers overlap, the one closest to your click is removed. Removing either end of a fade clears the whole fade.
- **New dark theme:** the whole app has a new dark look with cyan and purple highlights. Buttons, rows, dialogs and sliders all share one rounded style and turn cyan when you hover over them.
- **Color-coded songs:** song 1 is shown in cyan and song 2 in purple on the mixing and transition graphs, so you can tell at a glance which song you are adjusting.
- **Updated main menu:** Playlists, Songs and Transitions now have larger buttons with icons, and a waveform graphic sits behind the MixForge title.
- **Improved player bar:** the bar at the bottom has a round play/pause button. It dims while nothing is playing and brightens once a song starts.
- **Automatic transcription setup:** the first time you transcribe a song, the app downloads the Whisper model (about 75 MB) and checks it, so you no longer have to find a model file. If a download is incomplete or corrupted, it is deleted and you get a clear error message. Transcription still runs on your computer, and your audio is never uploaded.
- **Documentation:** added a coding standards document and expanded the README with the app's purpose, features, usage steps, requirements and build instructions.

## Installing

On **Windows 10 or 11 (64-bit)**, download the `Setup.exe` and run it. The installer isn't code-signed, so Windows may show a "Windows protected your PC" warning. Click **More info**, then **Run anyway**.

On **macOS 11 or later**, open the `.dmg` and drag MixForge into Applications. The app isn't notarized by Apple, so the first time you open it, right-click MixForge, choose **Open**, then confirm with **Open**. If macOS says the app is damaged, run this command in Terminal and try again:

```
xattr -dr com.apple.quarantine /Applications/MixForge.app
```
