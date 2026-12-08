# Sound-Advice
Personal DJ software

## Playback and transcription

The compact player stays visible at the bottom of the window while navigating between pages. It shows the current track and playback progress, and lets you pause, resume, or seek.

Song transcription runs locally through whisper.cpp; audio is not uploaded. The first time you choose **Transcribe audio**, Sound Advice automatically downloads the multilingual Whisper tiny model (about 75 MiB) from [ggerganov/whisper.cpp](https://huggingface.co/ggerganov/whisper.cpp) and stores it in the user's application data folder. An internet connection is required for this first download; subsequent transcriptions use the cached model.

Transcripts are scanned for the English terms shown by **Explicit word list** on a playlist. Matching songs are labeled **EXPLICIT**, and **Hide explicit** filters them out of the playlist and its navigation sidebar.
