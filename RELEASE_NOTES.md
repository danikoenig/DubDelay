Dub delay for macOS (Apple Silicon), VST3, Audio Unit and CLAP. By Dani Koenig.

### v1.1.2
- **Fix:** NaN or Inf at the input no longer poisons the plug-in permanently (it was silent until a restart or Erase). Such samples are now treated as silence

### v1.1.1
- Manuals (EN and DE) show the new 16:9 window

### v1.1.0
- **New 16:9 window**: the controls are spread across the width in one row of six big knobs and one row of small ones, like the other plugins. The window is resizable and keeps its proportions
- TIME R appears in the small row only in Dual mode, the other knobs share the space

### v1.0.1
- **Filter LFO like the rack:** the band pass now sweeps as wide as in the Ableton rack (at the default Amount 16.5 about 280 to 1800 Hz, slowly down and up at 0.06 Hz). The LFO runs freely and is not retriggered by the notes
- **Level:** the saturator output matches the rack (the echoes were about 7.6 dB too quiet). The other saturation types are levelled to the same loudness
- Measured against a bounce of the rack: echo level and filter movement now agree within about 0.5 dB

### v1.0.0
- First version: the Ableton rack «DKO Dub Delay II» as one plugin (Delay, Saturator, Auto Filter, Low Cut, Limiter)
- Sync (Host / BPM / ms), Tap, Dual, Ping Pong, Time Change (Repitch / Fade / Jump)
- Five saturation types, feedback up to 200 %, delay modulation, filter in the delay
