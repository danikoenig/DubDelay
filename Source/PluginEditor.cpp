#include "PluginEditor.h"

using namespace juce;
using namespace DubColours;

DubEditor::DubEditor (DubProcessor& p) : AudioProcessorEditor (&p), processor (p)
{
    auto& apvts = processor.apvts;
    themeIndex = roundToInt (apvts.getRawParameterValue (ParamID::theme)->load());
    th = &themeFor (themeIndex);
    tint = th->blue;
    lnf.setTheme (th);
    setLookAndFeel (&lnf);

    // Grosse Regler (Macros aus dem Rack)
    setupKnob (timeKnob,     ParamID::divL,     "TIME",        "Delay time. Double-click = default", false);
    setupKnob (feedbackKnob, ParamID::feedback, "FEEDBACK",    "Feedback 0-200 % (above 100 % it builds up)", false);
    setupKnob (driveKnob,    ParamID::drive,    "DRIVE",       "Saturator drive", false);
    setupKnob (filterKnob,   ParamID::filter,   "FILTER",      "Auto filter (band pass) frequency", false);
    setupKnob (lfoAmtKnob,   ParamID::lfoAmt,   "LFO AMOUNT",  "How far the LFO sweeps the filter", false);
    setupKnob (lfoRateKnob,  ParamID::lfoRate,  "LFO FREQ",    "Filter LFO speed", false);
    // Kleine Regler
    setupKnob (modRateKnob,  ParamID::modRate,  "MOD RATE",    "Delay time modulation: speed", true);
    setupKnob (modDepthKnob, ParamID::modDepth, "MOD DEPTH",   "Delay time modulation: depth (flanger / chorus)", true);
    setupKnob (delFreqKnob,  ParamID::delFreq,  "DLY FILTER",  "Filter inside the delay: centre frequency", true);
    setupKnob (delWidthKnob, ParamID::delWidth, "DLY WIDTH",   "Filter inside the delay: width in octaves", true);
    setupKnob (mixKnob,      ParamID::mix,      "MIX",         "Dry / wet", true);
    setupKnob (outKnob,      ParamID::output,   "OUTPUT",      "Output level", true);
    setupKnob (timeRKnob,    ParamID::divR,     "TIME R",      "Right delay time (Dual mode)", true);
    setupKnob (bpmKnob,      ParamID::bpm,      "BPM",         "Manual tempo (BPM sync mode)", true);
    setupKnob (satOutKnob,   ParamID::satOut,   "SAT OUT",     "Saturator output level", true);

    feedbackAtt = std::make_unique<SA> (apvts, ParamID::feedback, feedbackKnob);
    driveAtt    = std::make_unique<SA> (apvts, ParamID::drive, driveKnob);
    filterAtt   = std::make_unique<SA> (apvts, ParamID::filter, filterKnob);
    lfoAmtAtt   = std::make_unique<SA> (apvts, ParamID::lfoAmt, lfoAmtKnob);
    lfoRateAtt  = std::make_unique<SA> (apvts, ParamID::lfoRate, lfoRateKnob);
    modRateAtt  = std::make_unique<SA> (apvts, ParamID::modRate, modRateKnob);
    modDepthAtt = std::make_unique<SA> (apvts, ParamID::modDepth, modDepthKnob);
    delFreqAtt  = std::make_unique<SA> (apvts, ParamID::delFreq, delFreqKnob);
    delWidthAtt = std::make_unique<SA> (apvts, ParamID::delWidth, delWidthKnob);
    mixAtt      = std::make_unique<SA> (apvts, ParamID::mix, mixKnob);
    outAtt      = std::make_unique<SA> (apvts, ParamID::output, outKnob);
    bpmAtt      = std::make_unique<SA> (apvts, ParamID::bpm, bpmKnob);
    satOutAtt   = std::make_unique<SA> (apvts, ParamID::satOut, satOutKnob);
    timeIsMs = apvts.getRawParameterValue (ParamID::timeMode)->load() > 1.5f;
    updateTimeAttachments (timeIsMs);

    syncBtn.getProperties().set ("label", "SYNC");
    ppBtn.getProperties().set ("label", "PING PONG");
    dualBtn.getProperties().set ("label", "DUAL L / R");
    travelBtn.getProperties().set ("label", "TIME CHANGE");
    satBtn.getProperties().set ("label", "SATURATION");
    syncBtn.setTooltip ("Time source: Host tempo, manual BPM or milliseconds");
    ppBtn.setTooltip ("Ping pong: the echoes bounce between left and right");
    dualBtn.setTooltip ("Separate delay times for left and right");
    travelBtn.setTooltip ("What happens when the delay time changes: Repitch (tape-like glide), Fade or Jump");
    satBtn.setTooltip ("Saturation type: Analog Clip, Soft, Tape, Tube, Fold");
    tapBtn.setTooltip ("Tap the tempo: sets the time (ms), the BPM or the nearest note value, depending on SYNC");
    syncBtn.onClick   = [this] { cycleChoice (ParamID::timeMode, 3); };
    ppBtn.onClick     = [this] { toggleBool (ParamID::pingPong); };
    dualBtn.onClick   = [this] { toggleBool (ParamID::dual); };
    travelBtn.onClick = [this] { cycleChoice (ParamID::travel, 3); };
    satBtn.onClick    = [this] { cycleChoice (ParamID::satType, 5); };
    tapBtn.onClick    = [this] { tap(); };
    for (auto* b : { &syncBtn, &ppBtn, &dualBtn, &travelBtn, &satBtn, &tapBtn }) addAndMakeVisible (b);

    setResizable (true, true);
    getConstrainer()->setFixedAspectRatio ((double) designW / (double) designH);
    setResizeLimits (330, (int) (330.0f * designH / designW), 880, (int) (880.0f * designH / designW));
    setSize ((int) designW, (int) designH);

    startTimerHz (30);
}

DubEditor::~DubEditor()
{
    setLookAndFeel (nullptr);
}

void DubEditor::setupKnob (Slider& s, const char* paramId, const char* label, const String& tip, bool small)
{
    s.getProperties().set ("label", label);
    s.getProperties().set ("small", small);
    s.setSliderStyle (Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle (Slider::TextBoxBelow, false, 100, 20);
    s.setRotaryParameters (-0.75f * MathConstants<float>::pi, 0.75f * MathConstants<float>::pi, true);
    s.setMouseDragSensitivity (260);
    s.setTooltip (tip);
    if (auto* par = processor.apvts.getParameter (paramId))
        s.setDoubleClickReturnValue (true, (double) par->convertFrom0to1 (par->getDefaultValue()));
    addAndMakeVisible (s);
    knobs.push_back (&s);
}

void DubEditor::updateTimeAttachments (bool ms)
{
    timeIsMs = ms;
    timeAtt.reset();
    timeRAtt.reset();
    timeAtt  = std::make_unique<SA> (processor.apvts, ms ? ParamID::msL : ParamID::divL, timeKnob);
    timeRAtt = std::make_unique<SA> (processor.apvts, ms ? ParamID::msR : ParamID::divR, timeRKnob);
    if (auto* par = processor.apvts.getParameter (ms ? ParamID::msL : ParamID::divL))
        timeKnob.setDoubleClickReturnValue (true, (double) par->convertFrom0to1 (par->getDefaultValue()));
    if (auto* par = processor.apvts.getParameter (ms ? ParamID::msR : ParamID::divR))
        timeRKnob.setDoubleClickReturnValue (true, (double) par->convertFrom0to1 (par->getDefaultValue()));
}

void DubEditor::setParam (const char* id, float plainValue)
{
    if (auto* par = processor.apvts.getParameter (id))
    {
        par->beginChangeGesture();
        par->setValueNotifyingHost (par->convertTo0to1 (plainValue));
        par->endChangeGesture();
    }
}

void DubEditor::cycleChoice (const char* id, int count)
{
    if (auto* par = processor.apvts.getParameter (id))
        setParam (id, (float) ((roundToInt (par->convertFrom0to1 (par->getValue())) + 1) % count));
}

void DubEditor::toggleBool (const char* id)
{
    if (auto* par = processor.apvts.getParameter (id))
        setParam (id, par->getValue() > 0.5f ? 0.0f : 1.0f);
}

void DubEditor::tap()
{
    const auto now = Time::currentTimeMillis();
    if (! taps.isEmpty() && now - taps.getLast() > 3000) taps.clear();
    taps.add (now);
    if (taps.size() < 2) return;
    while (taps.size() > 4) taps.remove (0);
    double sum = 0.0;
    for (int i = 1; i < taps.size(); ++i) sum += (double) (taps[i] - taps[i - 1]);
    const double ms = sum / (double) (taps.size() - 1);

    const int mode = roundToInt (processor.apvts.getRawParameterValue (ParamID::timeMode)->load());
    if (mode == 2)
    {
        setParam (ParamID::msL, (float) jlimit (1.0, 3500.0, ms));
        setParam (ParamID::msR, (float) jlimit (1.0, 3500.0, ms));
    }
    else if (mode == 1)
    {
        setParam (ParamID::bpm, (float) jlimit (40.0, 240.0, 60000.0 / ms));   // der Tap ist ein Viertel
    }
    else
    {
        const double bpm = jmax (20.0, (double) processor.getHostBpm());
        int best = 0; double bd = 1.0e9;
        for (int i = 0; i < DubDSP::numDivisions; ++i)
        {
            const double t = DubDSP::sixteenths[i] * 60000.0 / bpm / 4.0;
            if (std::abs (t - ms) < bd) { bd = std::abs (t - ms); best = i; }
        }
        setParam (ParamID::divL, (float) best);
        setParam (ParamID::divR, (float) best);
    }
}

void DubEditor::applyTheme (int index)
{
    themeIndex = index;
    th = &themeFor (index);
    lnf.setTheme (th);
    tint = th->blue;
    slowDb = -200.0f;
    sendLookAndFeelChange();   // Textfelder der Regler neu aufbauen
    resized();
    repaint();
}

void DubEditor::showThemeMenu()
{
    PopupMenu m;
    m.addSectionHeader ("Theme");
    const auto names = themeNames();
    for (int i = 0; i < names.size(); ++i)
        m.addItem (i + 1, names[i], true, i == themeIndex);

    m.showMenuAsync (PopupMenu::Options().withTargetScreenArea (localAreaToGlobal (R (150, 10, 140, 48))).withMinimumWidth (180),
                     [safe = Component::SafePointer<DubEditor> (this)] (int result)
    {
        if (safe == nullptr || result <= 0) return;
        safe->setParam (ParamID::theme, (float) (result - 1));
    });
}

void DubEditor::mouseDown (const MouseEvent& e)
{
    // Klick auf die Kopfzeile: Theme waehlen
    if (e.position.y < 76.0f * scale) showThemeMenu();
}

Rectangle<int> DubEditor::R (float x, float y, float w, float h) const
{
    return { roundToInt (x * scale), roundToInt (y * scale), roundToInt (w * scale), roundToInt (h * scale) };
}

void DubEditor::resized()
{
    scale = (float) getWidth() / designW;

    // Tasten
    syncBtn.setBounds   (R (16, 84, 96, 44));
    ppBtn.setBounds     (R (120, 84, 96, 44));
    dualBtn.setBounds   (R (224, 84, 96, 44));
    travelBtn.setBounds (R (328, 84, 96, 44));

    // Grosse Regler: 3 Spalten x 2 Reihen
    Slider* big[6] = { &timeKnob, &feedbackKnob, &driveKnob, &filterKnob, &lfoAmtKnob, &lfoRateKnob };
    for (int i = 0; i < 6; ++i)
    {
        const float x = 16.0f + (float) (i % 3) * 136.0f, y = 138.0f + (float) (i / 3) * 134.0f;
        big[i]->setBounds (R (x, y, 136, 134));
        big[i]->setTextBoxStyle (Slider::TextBoxBelow, false, roundToInt (96 * scale), roundToInt (22 * scale));
    }

    // Kleine Regler: 6 Spalten
    Slider* sm[6] = { &modRateKnob, &modDepthKnob, &delFreqKnob, &delWidthKnob, &mixKnob, &outKnob };
    for (int i = 0; i < 6; ++i)
    {
        sm[i]->setBounds (R (16.0f + (float) i * 68.0f, 416, 68, 80));
        sm[i]->setTextBoxStyle (Slider::TextBoxBelow, false, roundToInt (64 * scale), roundToInt (16 * scale));
    }

    // Unterste Reihe
    satBtn.setBounds (R (16, 518, 132, 44));
    tapBtn.setBounds (R (156, 518, 64, 44));
    Slider* low[3] = { &timeRKnob, &bpmKnob, &satOutKnob };
    for (int i = 0; i < 3; ++i)
    {
        low[i]->setBounds (R (228.0f + (float) i * 68.0f, 502, 68, 80));
        low[i]->setTextBoxStyle (Slider::TextBoxBelow, false, roundToInt (64 * scale), roundToInt (16 * scale));
    }
}

void DubEditor::timerCallback()
{
    auto& apvts = processor.apvts;
    const int wantTheme = roundToInt (apvts.getRawParameterValue (ParamID::theme)->load());
    if (wantTheme != themeIndex) applyTheme (wantTheme);

    const int mode = roundToInt (apvts.getRawParameterValue (ParamID::timeMode)->load());
    if ((mode == 2) != timeIsMs) updateTimeAttachments (mode == 2);
    const bool dual = apvts.getRawParameterValue (ParamID::dual)->load() > 0.5f;
    const bool pp = apvts.getRawParameterValue (ParamID::pingPong)->load() > 0.5f;
    const int travel = roundToInt (apvts.getRawParameterValue (ParamID::travel)->load());
    const int sat = roundToInt (apvts.getRawParameterValue (ParamID::satType)->load());

    // Farbe und Leuchten folgen dem Ausgangspegel (langsam gemittelt), wie bei den anderen Plugins
    const float peak = processor.getEngine().outPeak.load();
    const float db = peak < 1.0e-4f ? -100.0f : 20.0f * std::log10 (peak);
    const float rmsIn = db < -70.0f ? -38.0f : db;   // Stille = blau
    if (slowDb < -150.0f) slowDb = rmsIn;
    slowDb += (rmsIn - slowDb) * 0.05f;
    const Colour wanted = levelColour (*th, db > -1.0f ? jmax (slowDb, -2.0f) : slowDb, -18.0f);
    tint = tint.interpolatedWith (wanted, 0.2f);
    const float wantGlow = slowDb > -4.0f ? 0.95f : slowDb > -16.0f ? 0.5f : slowDb > -28.0f ? 0.35f : 0.2f;
    glow += (wantGlow - glow) * 0.2f;

    for (auto* k : knobs)
    {
        k->getProperties().set ("tint", tint.toString());
        k->getProperties().set ("glow", (double) (glow * th->glowScale));
        k->repaint();
    }
    timeKnob.getProperties().set ("label", dual ? "TIME L" : "TIME");
    timeRKnob.setVisible (dual);
    bpmKnob.setEnabled (mode == 1);

    auto setBtn = [&] (TextButton& b, const String& state, bool active)
    {
        b.getProperties().set ("state", state);
        b.getProperties().set ("active", active);
        b.getProperties().set ("tint", tint.toString());
        b.repaint();
    };
    setBtn (syncBtn, StringArray { "HOST", "BPM", "MS" }[jlimit (0, 2, mode)], true);
    setBtn (ppBtn, pp ? "ON" : "OFF", pp);
    setBtn (dualBtn, dual ? "ON" : "OFF", dual);
    setBtn (travelBtn, StringArray { "REPITCH", "FADE", "JUMP" }[jlimit (0, 2, travel)], true);
    setBtn (satBtn, StringArray { "ANALOG CLIP", "SOFT", "TAPE", "TUBE", "FOLD" }[jlimit (0, 4, sat)], true);
    tapBtn.getProperties().set ("tint", tint.toString());

    repaint();
}

void DubEditor::paint (Graphics& g)
{
    DUB_LOCALS (*th);
    const float gs = th->glowScale;
    const auto bounds = getLocalBounds().toFloat();
    g.setGradientFill (ColourGradient (bgTop, 0.0f, 0.0f, bgBottom, 0.0f, bounds.getBottom(), false));
    g.fillAll();

    // Schein hinter den Reglern in der Pegelfarbe
    const auto c = Point<float> (designW * 0.5f * scale, 270.0f * scale);
    const float rad = (170.0f + 260.0f * glow) * scale;
    g.setGradientFill (ColourGradient (tint.withAlpha ((0.03f + 0.30f * glow) * gs), c.x, c.y,
                                       tint.withAlpha (0.0f), c.x + rad, c.y, true));
    g.fillAll();

    // Kopfzeile wie bei den anderen Plugins: Titel gross, klein daneben "by Dani Koenig . Version"
    // (bei diesem breiten Titel steht der kleine Text auf der Grundlinie rechts davon)
    const String byText = String::fromUTF8 ("by Dani Koenig  \xc2\xb7  v") + JucePlugin_VersionString;
    {
        const String title = "DUB DELAY";
        const float titleSize = 46.0f * scale, spacing = th->titleSpacing * 0.55f * scale, smallSize = 11.0f * scale, gapW = 12.0f * scale;
        Font big (dubFont (*th, titleSize, true)), small (dubFont (*th, smallSize));
        float titleW = 0.0f;
        for (int i = 0; i < title.length(); ++i)
            titleW += big.getStringWidthFloat (String::charToString (title[i])) + spacing;
        titleW -= spacing;
        const float smallW = small.getStringWidthFloat (byText);
        float x = ((float) getWidth() - (titleW + gapW + smallW)) * 0.5f;

        g.setColour (text);
        g.setFont (big);
        for (int i = 0; i < title.length(); ++i)
        {
            const auto ch = String::charToString (title[i]);
            const float gw = big.getStringWidthFloat (ch);
            g.drawText (ch, Rectangle<float> (x, 10.0f * scale, gw + 4.0f, 56.0f * scale), Justification::centredLeft);
            x += gw + spacing;
        }
        x = x - spacing + gapW;
        g.setColour (textDim);
        g.setFont (small);
        g.drawText (byText, Rectangle<float> (x, 44.0f * scale, smallW + 6.0f, 16.0f * scale), Justification::centredLeft);
    }

    // Fester Rahmen wie bei den anderen Plugins. Oben eckig (Titelleiste des Hosts), unten gerundet
    if (th->frame.getAlpha() > 0)
    {
        const float fw = frameWidth(), cr = 10.0f * scale;
        const auto full = getLocalBounds().toFloat();
        Path ring;
        ring.addRoundedRectangle (full.getX(), full.getY(), full.getWidth(), full.getHeight(), cr, cr, false, false, true, true);
        ring.addRoundedRectangle (full.getX() + fw, full.getY() + fw, full.getWidth() - 2 * fw, full.getHeight() - 2 * fw,
                                  jmax (2.0f, cr - fw), jmax (2.0f, cr - fw), false, false, true, true);
        ring.setUsingNonZeroWinding (false);
        g.setColour (th->frame);
        g.fillPath (ring);
    }

    // Trennlinien: unter den Tasten ist keine, zwischen grossen und kleinen Reglern, vor der letzten Reihe
    g.setColour (cardBorder);
    g.drawHorizontalLine (roundToInt (408.0f * scale), 16.0f * scale, (designW - 16.0f) * scale);
    g.drawHorizontalLine (roundToInt (500.0f * scale), 16.0f * scale, (designW - 16.0f) * scale);
}

void DubEditor::paintOverChildren (Graphics& g)
{
    // feiner Rand in der Pegelfarbe, leuchtet mit
    auto r = getLocalBounds().toFloat();
    if (th->frame.getAlpha() > 0)
        r = r.reduced (frameWidth() + 2.0f * scale);
    else
        r = r.reduced (1.0f);
    g.setColour (tint.withAlpha ((0.08f + 0.6f * glow * glow) * jmax (th->glowScale, 0.5f)));
    g.drawRoundedRectangle (r, th->radius * scale, 1.5f);
}
