# Dub Delay

Reggae-Dub-Delay als Plugin (macOS Apple Silicon, VST3, Audio Unit, CLAP). Von Dani Koenig.

Die Standardwerte (Init) sind die Kette aus dem Ableton-Rack «DKO Dub Delay II»:
Delay (3/16, Ping Pong, Repitch, Feedback 80 %) > Saturator (Analog Clip, Drive 15 dB) > Auto Filter (Bandpass 863 Hz, LFO 0.06 Hz) > Low Cut 100 Hz (48 dB/Okt) > Limiter.

- Macros als grosse Regler: Time, Feedback, Drive, Filter, LFO Amount, LFO Freq
- Sync: Host, BPM (manuell) oder ms, dazu Tap und Dual (links / rechts getrennt)
- Time Change: Repitch (Bandecho-Gleiten), Fade oder Jump
- Saturation: Analog Clip, Soft, Tape, Tube, Fold
- Feedback bis 200 %, Modulation der Delay-Zeit, Filter im Delay, Mix, Output
- Dani-Koenig-Design mit vier Themes (Klick auf die Kopfzeile)

**Manual (PDF):** [English](https://github.com/danikoenig/DubDelay/releases/latest/download/DubDelay-Manual-EN.pdf) | [Deutsch](https://github.com/danikoenig/DubDelay/releases/latest/download/DubDelay-Manual-DE.pdf)

Installation: siehe INSTALL.txt. Build: GitHub Actions (siehe .github/workflows/build.yml).

Test des DSP-Kerns: `g++ -std=c++17 -O2 -o enginetest tests/EngineTest.cpp Source/Engine.cpp && ./enginetest`
