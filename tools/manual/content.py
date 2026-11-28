try:
    from lib import install_text
except ImportError:
    pass

THEME_IMAGES = [("themes/init.jpg", "Init"), ("themes/lightgray.jpg", "Light Gray"),
                ("themes/dark.jpg", "Dark"), ("themes/colorblind.jpg", "Colorblind")]

CONTENT = {
"title": "DUB DELAY", "file": "DubDelay", "repo": "DubDelay",
"accent": "#b8e04a", "accent2": "#4d8dff",
"en": {
 "subtitle": "Reggae-dub delay",
 "kind": "Audio effect for macOS (Apple Silicon)  \xb7  VST3, Audio Unit, CLAP and Standalone",
 "by": "by Dani Koenig",
 "intro": ("Dub Delay is my Ableton rack \xabDKO Dub Delay II\xbb as one plugin, so I do not have to rebuild the chain every time. "
           "The signal runs through a delay with ping pong, a saturator, a slowly moving band pass filter and a low cut, and a limiter at the end keeps it at 0 dBFS. "
           "The Init settings are the settings of the rack: 3/16 ping pong with repitch, feedback 80 %, drive 15 dB, filter 863 Hz with an LFO of 0.06 Hz. "
           "The filter LFO is what gives the echoes their slow breathing: they get louder and quieter and darker and brighter as the filter moves."),
 "note": "Latency: 3 ms (the limiter looks ahead). Stereo in, stereo out. Chain: Delay, Saturator, Band pass filter with LFO, Low Cut, Limiter.",
 "blocks": [],
 "quick_title": "Quick start",
 "quick": [
   ("1. Insert", "Put Dub Delay on a send / return track with MIX at 100 %, or on a channel and set MIX to taste."),
   ("2. Time", "SYNC to HOST, then turn TIME. The default 1/8 D is a dotted eighth (3/16), the classic dub time."),
   ("3. Feedback", "FEEDBACK at about 80 % gives a long tail. Above 100 % the echoes build up."),
   ("4. Character", "DRIVE sets the grit, FILTER the centre of the band pass, LFO AMOUNT and LFO FREQ how much and how fast it moves."),
 ],
 "first": "The LFO runs freely. It is not restarted by the notes, so every note meets the filter in a different place.",
 "sections": [
  ("#4d8dff", "DELAY", [
    ("SYNC", "Where the time comes from: <b>HOST</b> (tempo of your DAW), <b>BPM</b> (your own tempo, set with the BPM knob or TAP) or <b>MS</b> (milliseconds). Click to step through."),
    ("TIME", "The delay time. In HOST and BPM mode a note value: 1/16, 1/8, 1/8 D, 1/4, 5/16, 1/4 D, 1/2, 1/1. In MS mode 1 to 3500 ms. Double-click = default (1/8 D = 3/16)."),
    ("BPM", "Your own tempo, 40 to 240. Only active in BPM mode."),
    ("TAP", "Tap the tempo. In MS mode it sets the time, in BPM mode the tempo, in HOST mode the nearest note value."),
    ("PING PONG", "The echoes bounce between left and right. The input is summed to mono, the first echo comes on the left."),
    ("DUAL L / R", "Separate delay times for left and right (TIME and TIME R). Not used while PING PONG is on, then both sides use TIME."),
    ("TIME CHANGE", "What happens when the time changes: <b>REPITCH</b> (like a tape echo, the pitch glides when you turn TIME or the host tempo changes), <b>FADE</b> (cross-fade, no pitch change) or <b>JUMP</b> (instant, may click)."),
    ("FEEDBACK", "0 to 200 %. Up to 100 % the echoes fade out, above it they build up. The limiter at the end keeps the level at 0 dBFS."),
  ]),
  ("#b8e04a", "SOUND", [
    ("DRIVE", "How hard the saturator is pushed, 0 to 36 dB. Default 15 dB."),
    ("SATURATION", "Type of the saturator: <b>ANALOG CLIP</b> (soft clipping, like the rack), <b>SOFT</b> (smooth tanh), <b>TAPE</b> (rounded highs), <b>TUBE</b> (asymmetric, more even harmonics), <b>FOLD</b> (wave folder, bright and harsh). The types are levelled to a similar loudness. Click to step through."),
    ("SAT OUT", "Level after the saturator, -24 to +6 dB. Default -10 dB."),
    ("FILTER", "Centre frequency of the band pass filter after the saturator, 50 Hz to 12 kHz. Default 863 Hz. The width is fixed (Q 1.58)."),
    ("LFO AMOUNT", "How far the LFO moves the filter, 0 to 100. At the default 16.5 the centre swings from about 280 Hz up to 1800 Hz."),
    ("LFO FREQ", "Speed of the LFO, 0.01 to 10 Hz. Default 0.06 Hz, one round takes about 17 seconds."),
  ]),
  ("#e0a800", "EXTRAS", [
    ("MOD RATE", "Speed of the delay time modulation, 0.1 to 20 Hz."),
    ("MOD DEPTH", "How much the delay time wobbles, 0 to 100 %. At 0 % it is off (default). A little gives chorus and flanger sounds, a lot gives pitch wobble."),
    ("DLY FILTER", "Centre frequency of the filter inside the delay (a high pass and a low pass around this frequency). Default 1.42 kHz. It sits in the feedback loop, so each repeat gets thinner."),
    ("DLY WIDTH", "Width of that filter in octaves, 0.5 to 9. Default 5.65. Narrower makes the repeats duller and thinner."),
    ("MIX", "Dry / wet, 0 to 100 %. Default 100 % (wet only, for send / return use)."),
    ("OUTPUT", "Output level, -18 to +12 dB."),
  ]),
  ("#9a9fa8", "FIXED PARTS (no controls)", [
    ("Low Cut", "100 Hz, 48 dB per octave, after the band pass filter. It keeps the low end of the echoes clean."),
    ("Limiter", "Ceiling 0 dBFS, 3 ms look-ahead, release 300 ms. It catches feedback above 100 % and strong drive."),
  ]),
 ],
 "extras": [
  {"title": "Themes",
   "text": "Click the header (the DUB DELAY title) to choose the look. The choice is saved with the project. The pictures show Init, Light Gray, Dark and Colorblind.",
   "rows": [
     ("Init", "The original look, same as the other plugins, with the orange frame."),
     ("Light Gray", "All greys, display areas darker, buttons lighter."),
     ("Dark", "Black and cold like a pilot's watch: steel frame, dial scale around the knobs."),
     ("Colorblind", "Blue, white, orange and violet instead of red and green."),
   ],
   "images": THEME_IMAGES},
 ],
 "recipes": [
   ("Classic dub echo", "On a return track: SYNC HOST, TIME 1/8 D, PING PONG on, FEEDBACK 80 %, MIX 100 %. Send a snare or a chord stab to it."),
   ("Breathing tail", "Keep the defaults. Raise LFO AMOUNT for more movement, lower LFO FREQ for slower breathing, or put LFO AMOUNT to 0 for a fixed filter."),
   ("Tape echo glide", "TIME CHANGE on REPITCH. Turn TIME while the echoes ring, or automate it. The pitch glides up and down like a tape echo."),
   ("Endless wash", "Raise FEEDBACK above 100 % for a moment and bring it back down. The limiter catches the peak."),
   ("Darker echoes", "Narrow DLY WIDTH or lower DLY FILTER. Each repeat loses more highs and lows."),
 ],
 "tips": [
   "TIME CHANGE also reacts to tempo changes in HOST mode. With REPITCH the pitch moves when the tempo moves. Use FADE if you do not want that.",
   "The plugin keeps ringing after the input stops (the tail is reported as 8 seconds).",
   "All settings can be automated. The theme is saved with the project.",
   "You can resize the window. It keeps its shape. Double-click a knob to get its default value.",
 ],
 "install": install_text("en", "DubDelay", "DubDelay", "Dub Delay"),
},
"de": {
 "subtitle": "Reggae-Dub-Delay",
 "kind": "Audio-Effekt f\xfcr macOS (Apple Silicon)  \xb7  VST3, Audio Unit, CLAP und Standalone",
 "by": "von Dani Koenig",
 "intro": ("Dub Delay ist mein Ableton-Rack \xabDKO Dub Delay II\xbb als ein Plugin, damit ich die Kette nicht jedes Mal neu zusammenbauen muss. "
           "Das Signal l\xe4uft durch ein Delay mit Ping Pong, einen Saturator, einen langsam wandernden Bandpass-Filter und einen Low Cut, und ein Limiter am Ende h\xe4lt alles bei 0 dBFS. "
           "Die Init-Werte sind die Einstellungen des Racks: 3/16 Ping Pong mit Repitch, Feedback 80 %, Drive 15 dB, Filter 863 Hz mit einem LFO von 0,06 Hz. "
           "Der Filter-LFO gibt den Echos das langsame Atmen: Sie werden lauter und leiser, dunkler und heller, w\xe4hrend sich der Filter bewegt."),
 "note": "Latenz: 3 ms (der Limiter schaut voraus). Stereo rein, Stereo raus. Kette: Delay, Saturator, Bandpass-Filter mit LFO, Low Cut, Limiter.",
 "blocks": [],
 "quick_title": "Schnellstart",
 "quick": [
   ("1. Einf\xfcgen", "Dub Delay auf eine Send- / Return-Spur legen mit MIX auf 100 %, oder auf einen Kanal und MIX nach Geschmack."),
   ("2. Zeit", "SYNC auf HOST, dann an TIME drehen. Der Standard 1/8 D ist eine punktierte Achtel (3/16), die klassische Dub-Zeit."),
   ("3. Feedback", "FEEDBACK bei etwa 80 % gibt einen langen Schwanz. \xdcber 100 % bauen sich die Echos auf."),
   ("4. Charakter", "DRIVE stellt die Sch\xe4rfe ein, FILTER die Mitte des Bandpass, LFO AMOUNT und LFO FREQ wie weit und wie schnell er wandert."),
 ],
 "first": "Der LFO l\xe4uft frei. Er wird von den Noten nicht neu gestartet, jede Note trifft den Filter also an einer anderen Stelle.",
 "sections": [
  ("#4d8dff", "DELAY", [
    ("SYNC", "Woher die Zeit kommt: <b>HOST</b> (Tempo deiner DAW), <b>BPM</b> (eigenes Tempo, mit dem BPM-Regler oder TAP) oder <b>MS</b> (Millisekunden). Klick schaltet weiter."),
    ("TIME", "Die Delay-Zeit. Bei HOST und BPM ein Notenwert: 1/16, 1/8, 1/8 D, 1/4, 5/16, 1/4 D, 1/2, 1/1. Bei MS 1 bis 3500 ms. Doppelklick = Standard (1/8 D = 3/16)."),
    ("BPM", "Dein eigenes Tempo, 40 bis 240. Nur im BPM-Modus aktiv."),
    ("TAP", "Tempo tippen. Bei MS setzt es die Zeit, bei BPM das Tempo, bei HOST den n\xe4chsten Notenwert."),
    ("PING PONG", "Die Echos springen zwischen links und rechts. Der Eingang wird zu Mono summiert, das erste Echo kommt links."),
    ("DUAL L / R", "Getrennte Delay-Zeiten f\xfcr links und rechts (TIME und TIME R). Bei eingeschaltetem PING PONG nicht benutzt, dann gilt TIME f\xfcr beide Seiten."),
    ("TIME CHANGE", "Was passiert, wenn sich die Zeit \xe4ndert: <b>REPITCH</b> (wie ein Bandecho, die Tonh\xf6he gleitet, wenn du an TIME drehst oder sich das Host-Tempo \xe4ndert), <b>FADE</b> (\xdcberblendung, keine Tonh\xf6hen\xe4nderung) oder <b>JUMP</b> (sofort, kann knacken)."),
    ("FEEDBACK", "0 bis 200 %. Bis 100 % klingen die Echos aus, dar\xfcber bauen sie sich auf. Der Limiter am Ende h\xe4lt den Pegel bei 0 dBFS."),
  ]),
  ("#b8e04a", "SOUND", [
    ("DRIVE", "Wie hart der Saturator angefahren wird, 0 bis 36 dB. Standard 15 dB."),
    ("SATURATION", "Art des Saturators: <b>ANALOG CLIP</b> (weiches Clipping, wie im Rack), <b>SOFT</b> (weiches tanh), <b>TAPE</b> (abgerundete H\xf6hen), <b>TUBE</b> (asymmetrisch, mehr gerade Obert\xf6ne), <b>FOLD</b> (Wavefolder, hell und rau). Die Arten sind auf eine \xe4hnliche Lautst\xe4rke abgeglichen. Klick schaltet weiter."),
    ("SAT OUT", "Pegel nach dem Saturator, -24 bis +6 dB. Standard -10 dB."),
    ("FILTER", "Mittenfrequenz des Bandpass-Filters nach dem Saturator, 50 Hz bis 12 kHz. Standard 863 Hz. Die Breite ist fest (Q 1,58)."),
    ("LFO AMOUNT", "Wie weit der LFO den Filter bewegt, 0 bis 100. Beim Standard 16,5 schwingt die Mitte von etwa 280 Hz bis 1800 Hz."),
    ("LFO FREQ", "Geschwindigkeit des LFO, 0,01 bis 10 Hz. Standard 0,06 Hz, eine Runde dauert etwa 17 Sekunden."),
  ]),
  ("#e0a800", "EXTRAS", [
    ("MOD RATE", "Geschwindigkeit der Modulation der Delay-Zeit, 0,1 bis 20 Hz."),
    ("MOD DEPTH", "Wie stark die Delay-Zeit wackelt, 0 bis 100 %. Bei 0 % aus (Standard). Wenig gibt Chorus- und Flanger-Kl\xe4nge, viel gibt Tonh\xf6hen-Wackeln."),
    ("DLY FILTER", "Mittenfrequenz des Filters im Delay (ein Hochpass und ein Tiefpass um diese Frequenz). Standard 1,42 kHz. Er sitzt im Feedback, jede Wiederholung wird also d\xfcnner."),
    ("DLY WIDTH", "Breite dieses Filters in Oktaven, 0,5 bis 9. Standard 5,65. Schmaler macht die Wiederholungen dumpfer und d\xfcnner."),
    ("MIX", "Dry / Wet, 0 bis 100 %. Standard 100 % (nur Wet, f\xfcr Send / Return)."),
    ("OUTPUT", "Ausgangspegel, -18 bis +12 dB."),
  ]),
  ("#9a9fa8", "FESTE TEILE (ohne Regler)", [
    ("Low Cut", "100 Hz, 48 dB pro Oktave, nach dem Bandpass-Filter. Er h\xe4lt die Tiefen der Echos sauber."),
    ("Limiter", "Ceiling 0 dBFS, 3 ms Lookahead, Release 300 ms. Er f\xe4ngt Feedback \xfcber 100 % und starken Drive ab."),
  ]),
 ],
 "extras": [
  {"title": "Themes",
   "text": "Klick auf die Kopfzeile (den Titel DUB DELAY), um das Aussehen zu w\xe4hlen. Die Wahl wird mit dem Projekt gespeichert. Die Bilder zeigen Init, Light Gray, Dark und Colorblind.",
   "rows": [
     ("Init", "Das Original, gleich wie bei den anderen Plugins, mit dem orangen Rahmen."),
     ("Light Gray", "Alles in Grau, Anzeigefl\xe4chen dunkler, Buttons heller."),
     ("Dark", "Schwarz und kalt wie eine Fliegeruhr: Stahlrahmen, Skala um die Kn\xf6pfe."),
     ("Colorblind", "Blau, Weiss, Orange und Violett statt Rot und Gr\xfcn."),
   ],
   "images": THEME_IMAGES},
 ],
 "recipes": [
   ("Klassisches Dub-Echo", "Auf einer Return-Spur: SYNC HOST, TIME 1/8 D, PING PONG an, FEEDBACK 80 %, MIX 100 %. Eine Snare oder einen Akkord-Stab hinschicken."),
   ("Atmender Schwanz", "Standardwerte lassen. LFO AMOUNT hoch f\xfcr mehr Bewegung, LFO FREQ runter f\xfcr langsameres Atmen, oder LFO AMOUNT auf 0 f\xfcr einen festen Filter."),
   ("Bandecho-Gleiten", "TIME CHANGE auf REPITCH. An TIME drehen, w\xe4hrend die Echos klingen, oder automatisieren. Die Tonh\xf6he gleitet wie bei einem Bandecho."),
   ("Endloser Wash", "FEEDBACK kurz \xfcber 100 % ziehen und wieder zur\xfcckholen. Der Limiter f\xe4ngt die Spitze ab."),
   ("Dunklere Echos", "DLY WIDTH schmaler oder DLY FILTER tiefer. Jede Wiederholung verliert mehr H\xf6hen und Tiefen."),
 ],
 "tips": [
   "TIME CHANGE reagiert im HOST-Modus auch auf Tempo\xe4nderungen. Mit REPITCH geht die Tonh\xf6he mit dem Tempo mit. Mit FADE passiert das nicht.",
   "Das Plugin klingt nach, wenn der Eingang aufh\xf6rt (der Nachklang ist mit 8 Sekunden gemeldet).",
   "Alle Einstellungen lassen sich automatisieren. Das Theme wird mit dem Projekt gespeichert.",
   "Das Fenster l\xe4sst sich in der Gr\xf6sse \xe4ndern und beh\xe4lt seine Form. Doppelklick auf einen Regler setzt den Standardwert.",
 ],
 "install": install_text("de", "DubDelay", "DubDelay", "Dub Delay"),
},
}
