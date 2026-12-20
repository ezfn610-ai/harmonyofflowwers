#include "PluginEditor.h"
#include <cmath>

struct FlextrikLookAndFeel : juce::LookAndFeel_V4
{
    FlextrikLookAndFeel()
    {
        setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xff8a2a22));
        setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour (0xff0d0d0d));
        setColour (juce::Slider::thumbColourId, juce::Colour (0xffc8c8c8));
        setColour (juce::Slider::textBoxTextColourId, juce::Colour (0xffd8d8d8));
        setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xff050505));
        setColour (juce::Slider::textBoxOutlineColourId, juce::Colour (0xff3a3a3a));
        setColour (juce::ComboBox::backgroundColourId, juce::Colour (0xff080808));
        setColour (juce::ComboBox::textColourId, juce::Colour (0xffd0d0d0));
        setColour (juce::ComboBox::outlineColourId, juce::Colour (0xff6a6a6a));
        setColour (juce::ToggleButton::textColourId, juce::Colour (0xffd0d0d0));
        setColour (juce::ToggleButton::tickColourId, juce::Colour (0xffa01e18));
        setColour (juce::ToggleButton::tickDisabledColourId, juce::Colour (0xff333333));
    }

    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPosProportional, float rotaryStartAngle,
                           float rotaryEndAngle, juce::Slider&) override
    {
        auto bounds = juce::Rectangle<int> (x, y, width, height).toFloat().reduced (6.0f);
        auto centre = bounds.getCentre();
        auto radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f;
        auto angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

        g.setColour (juce::Colour (0xcc000000));
        g.fillEllipse (bounds.translated (1.5f, 3.0f).withSizeKeepingCentre (bounds.getWidth() * 1.05f, bounds.getHeight() * 1.03f));

        juce::Path rim;
        const int segs = 40;
        for (int i = 0; i <= segs; ++i) {
            float a = (float)i / (float)segs * juce::MathConstants<float>::twoPi;
            float jag = 1.0f + 0.07f * std::sin (a * 9.0f) + 0.04f * std::sin (a * 23.0f);
            auto p = centre + juce::Point<float> (std::cos(a), std::sin(a)) * (radius * jag);
            if (i == 0) rim.startNewSubPath(p); else rim.lineTo(p);
        }
        rim.closeSubPath();
        g.setColour (juce::Colour (0xff0a0a0a));
        g.fillPath (rim);
        g.setColour (juce::Colour (0xff7a7a7a));
        g.strokePath (rim, juce::PathStrokeType (1.6f));

        g.setColour (juce::Colour (0xff141414));
        g.fillEllipse (bounds.reduced (radius * 0.16f));
        g.setColour (juce::Colour (0xff3a3a3a));
        g.drawEllipse (bounds.reduced (radius * 0.16f), 1.0f);

        for (int i = 0; i < 16; ++i) {
            float t = (float)i / 15.0f;
            float a = rotaryStartAngle + t * (rotaryEndAngle - rotaryStartAngle);
            auto dir = juce::Point<float> (std::cos (a - juce::MathConstants<float>::halfPi),
                                           std::sin (a - juce::MathConstants<float>::halfPi));
            auto p1 = centre + dir * (radius * 0.94f);
            auto p2 = centre + dir * (radius * (i % 4 == 0 ? 1.12f : 1.05f));
            g.setColour (i % 4 == 0 ? juce::Colour (0xffa01e18) : juce::Colour (0xff4a4a4a));
            g.drawLine ({p1, p2}, 1.3f);
        }

        juce::Path arc;
        arc.addCentredArc (centre.x, centre.y, radius * 0.80f, radius * 0.80f,
                           0.0f, rotaryStartAngle, angle, true);
        g.setColour (juce::Colour (0x44a01e18));
        g.strokePath (arc, juce::PathStrokeType (10.0f));
        g.setColour (juce::Colour (0xffb02018));
        g.strokePath (arc, juce::PathStrokeType (3.2f));

        g.setColour (juce::Colour (0x88a0a0a0));
        g.drawLine (centre.x - radius * 0.35f, centre.y, centre.x + radius * 0.35f, centre.y, 1.4f);
        g.drawLine (centre.x, centre.y - radius * 0.25f, centre.x, centre.y + radius * 0.45f, 1.4f);

        auto dotX = centre.x + std::cos (angle - juce::MathConstants<float>::halfPi) * radius * 0.80f;
        auto dotY = centre.y + std::sin (angle - juce::MathConstants<float>::halfPi) * radius * 0.80f;
        g.setColour (juce::Colour (0xcc000000));
        g.fillEllipse (dotX - 6.5f, dotY - 5.5f, 13.0f, 13.0f);
        g.setColour (juce::Colour (0xffe0e0e0));
        g.fillEllipse (dotX - 4.6f, dotY - 4.6f, 9.2f, 9.2f);
        g.setColour (juce::Colour (0xffb02018));
        g.fillEllipse (dotX - 2.2f, dotY - 2.2f, 4.4f, 4.4f);
        g.setColour (juce::Colour (0xff0a0a0a));
        g.fillEllipse (dotX - 0.9f, dotY - 0.9f, 1.8f, 1.8f);
    }

    void drawComboBox (juce::Graphics& g, int width, int height, bool,
                       int, int, int, int, juce::ComboBox&) override
    {
        juce::Path box;
        box.startNewSubPath (2.0f, 1.5f);
        box.lineTo ((float)width - 2.0f, 0.5f);
        box.lineTo ((float)width - 1.0f, (float)height - 1.5f);
        box.lineTo (1.0f, (float)height - 0.5f);
        box.closeSubPath();

        g.setColour (juce::Colour (0xff080808));
        g.fillPath (box);
        g.setColour (juce::Colour (0xff6a6a6a));
        g.strokePath (box, juce::PathStrokeType (1.2f));

        juce::Path arrow;
        auto cx = (float)width - 14.0f, cy = (float)height * 0.5f;
        arrow.addTriangle (cx - 4.5f, cy - 3.0f, cx + 4.5f, cy - 3.0f, cx, cy + 4.0f);
        g.setColour (juce::Colour (0xffd0d0d0));
        g.fillPath (arrow);
        g.setColour (juce::Colour (0xffa01e18));
        g.drawLine (cx, cy - 5.0f, cx, cy + 4.0f, 1.0f);

        g.setColour (juce::Colour (0xff5a5a5a));
        g.drawLine (5.0f, (float)height * 0.5f - 2.0f, 9.0f, (float)height * 0.5f + 2.0f, 1.0f);
    }

    juce::Font getComboBoxFont (juce::ComboBox&) override
    {
        return juce::Font (juce::FontOptions ("Georgia", 12.0f, juce::Font::bold));
    }
    juce::Font getLabelFont (juce::Label&) override
    {
        return juce::Font (juce::FontOptions ("Georgia", 10.0f, juce::Font::italic));
    }
};

static void drawStencilSkull (juce::Graphics& g, float cx, float cy, float s)
{
    g.setColour (juce::Colour (0xffd0d0d0));
    g.fillEllipse (cx - s, cy - s * 1.1f, s * 2.0f, s * 1.9f);
    g.setColour (juce::Colour (0xff0a0a0a));
    g.fillEllipse (cx - s * 0.65f, cy - s * 0.45f, s * 0.55f, s * 0.55f);
    g.fillEllipse (cx + s * 0.10f, cy - s * 0.45f, s * 0.55f, s * 0.55f);
    g.fillRect (cx - s * 0.22f, cy + s * 0.35f, s * 0.44f, s * 0.65f);
}

HarmonyOfFlowersEditor::HarmonyOfFlowersEditor (HarmonyOfFlowersProcessor& p)
    : AudioProcessorEditor (&p), proc (p)
{
    setSize (1020, 860);
    setResizable (true, true);
    setLookAndFeel (new FlextrikLookAndFeel());

    titleLabel.setText ("H A R M O N Y   O F   F L O W E R S", juce::dontSendNotification);
    titleLabel.setFont (juce::Font (juce::FontOptions ("Times New Roman", 26.0f, juce::Font::bold)));
    titleLabel.setColour (juce::Label::textColourId, juce::Colour (0xffe0e0e0));
    titleLabel.setJustificationType (juce::Justification::centredLeft);
    titleLabel.setBounds (30, 14, 540, 34);
    addAndMakeVisible (titleLabel);

    subTitleLabel.setText ("// THREE TOWER / ASYLUM RACK  //", juce::dontSendNotification);
    subTitleLabel.setFont (juce::Font (juce::FontOptions ("Georgia", 11.0f, juce::Font::italic)));
    subTitleLabel.setColour (juce::Label::textColourId, juce::Colour (0xffa01e18));
    subTitleLabel.setJustificationType (juce::Justification::centredLeft);
    subTitleLabel.setBounds (32, 46, 480, 16);
    addAndMakeVisible (subTitleLabel);

    presetBox.addItemList({"Whispers","Scream","Abyss","Ritual",
                           "Demon Choir","Static Fear","Pulse",
                           "Metal Screech","Heartbeat","Ghost",
                           "Bells of Death","Dark Bells 1","Dark Bells 2",
                           "Gothic Lead","Doom Lead","Requiem Lead",
                           "Cathedral Organ","Choir of Bones","Nightmare Pad",
                           "Funeral Bell","Ritual Drum","Init"}, 1);
    presetBox.setSelectedId (proc.getCurrentProgram() + 1, juce::dontSendNotification);
    presetBox.setBounds (640, 16, 300, 28);
    presetBox.onChange = [this]{ proc.setCurrentProgram (presetBox.getSelectedItemIndex()); };
    addAndMakeVisible (presetBox);

    addToggle ("Sub",   "subOn",    30,  76, 74, 20);
    addToggle ("FM",    "fmOn",     110, 76, 74, 20);
    addToggle ("Ring",  "ringOn",   190, 76, 74, 20);
    addToggle ("Uni",   "unisonOn", 270, 76, 74, 20);
    addToggle ("Dist",  "distOn",   350, 76, 74, 20);
    addToggle ("Bit",   "bitOn",    430, 76, 74, 20);
    addToggle ("Delay", "delayOn",  510, 76, 74, 20);
    addToggle ("Rev",   "reverbOn", 590, 76, 74, 20);

    addCombo  ("OSC 1", "osc1wave", {"Sine","Saw","Square","Noise","DarkFM"}, 30, 130, 130, 24);
    addSlider ("Lvl",   "osc1lvl",  30, 162, 130, 64);

    addCombo  ("OSC 2", "osc2wave", {"Sine","Saw","Square","Noise","DarkFM"}, 176, 130, 130, 24);
    addSlider ("Lvl",   "osc2lvl",  176, 162, 62, 64);
    addSlider ("Det",   "osc2det",  240, 162, 62, 64);

    addCombo  ("OSC 3", "osc3wave", {"Sine","Saw","Square","Noise","DarkFM"}, 30, 256, 130, 24);
    addSlider ("Lvl",   "osc3lvl",  30, 288, 62, 64);
    addSlider ("Det",   "osc3det",  96, 288, 62, 64);
    addSlider ("Sub",   "sublvl",   176, 288, 62, 64);

    addSlider ("FM",      "fmamt",     30,  382, 72, 64);
    addSlider ("Ring",    "ringamt",   108, 382, 72, 64);
    addSlider ("Unison",  "unison",    186, 382, 72, 64);
    addSlider ("Uni Det", "unisondet", 264, 382, 72, 64);

    addSlider ("Cutoff",  "cutoff",    366, 130, 120, 64);
    addSlider ("Reso",    "resonance", 494, 130, 110, 64);
    addCombo  ("FiltType","filtertype", {"LP","HP","BP"}, 366, 214, 110, 24);

    addSlider ("A", "attack",  366, 300, 66, 64);
    addSlider ("D", "decay",   438, 300, 66, 64);
    addSlider ("S", "sustain", 510, 300, 66, 64);
    addSlider ("R", "release", 582, 300, 66, 64);

    addSlider ("LFO Rate",  "lforate",  366, 422, 100, 64);
    addSlider ("LFO Depth", "lfodepth", 478, 422, 100, 64);
    addCombo  ("LFO Tgt",   "lfotarget", {"Pitch","Filter","Amp","FM"}, 366, 514, 110, 24);
    addCombo  ("LFO Shp",   "lfoshape",  {"Sin","Tri","Saw","Sqr"}, 486, 514, 110, 24);

    addSlider ("Drive",    "drive",     702, 130, 90, 64);
    addCombo  ("DistType", "driveType", {"Hard","Fold","Tanh"}, 798, 158, 90, 24);
    addSlider ("Bits",     "bits",      900, 130, 86, 64);
    addSlider ("DownS",    "downsample",702, 236, 86, 64);
    addSlider ("BitMix",   "bitmix",    798, 236, 86, 64);
    addSlider ("Oct",      "octave",    900, 236, 86, 64);

    addSlider ("D.Time", "delayTime", 702, 344, 86, 64);
    addSlider ("D.Fb",   "delayFb",   798, 344, 86, 64);
    addSlider ("D.Mix",  "delayMix",  900, 344, 86, 64);

    addSlider ("R.Size", "revSize", 702, 452, 86, 64);
    addSlider ("R.Damp", "revDamp", 798, 452, 86, 64);
    addSlider ("R.Mix",  "revMix",  900, 452, 86, 64);

    addSlider ("Vol",   "volume",      702, 580, 86, 64);
    addSlider ("Vel",   "velSens",     798, 580, 86, 64);
    addSlider ("MDrv",  "masterDrive", 900, 580, 86, 64);
    addSlider ("Width", "width",       798, 680, 86, 64);

    initDrops();
    startTimerHz (30);
}

HarmonyOfFlowersEditor::~HarmonyOfFlowersEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void HarmonyOfFlowersEditor::initDrops()
{
    drops.clear();
    juce::Random r;
    for (int i = 0; i < 18; ++i) {
        Drop d;
        d.x = r.nextFloat();
        d.y = r.nextFloat();
        d.speed = 0.002f + r.nextFloat() * 0.006f;
        d.len = 20.0f + r.nextFloat() * 60.0f;
        d.size = 2.0f + r.nextFloat() * 3.5f;
        drops.push_back (d);
    }
}

void HarmonyOfFlowersEditor::timerCallback()
{
    const float H = (float)getHeight();
    for (auto& d : drops) {
        d.y += d.speed;
        if (d.y * H > H + 80.0f) {
            d.y = -0.08f;
            d.x = juce::Random::getSystemRandom().nextFloat();
        }
    }
    repaint();
}

void HarmonyOfFlowersEditor::drawDrops (juce::Graphics& g, float W, float H)
{
    for (const auto& d : drops) {
        float px = d.x * W;
        float py = d.y * H;

        g.setColour (juce::Colour (0x556a1010));
        g.drawLine (px, py - d.len, px, py, 1.6f);

        g.setColour (juce::Colour (0xff9a1814));
        g.fillEllipse (px - d.size * 0.5f, py - d.size * 0.4f, d.size, d.size * 1.5f);

        g.setColour (juce::Colour (0x66e04030));
        g.fillEllipse (px - d.size * 0.2f, py - d.size * 0.1f, d.size * 0.4f, d.size * 0.6f);
    }
}

void HarmonyOfFlowersEditor::paint (juce::Graphics& g)
{
    const float W = (float)getWidth(), H = (float)getHeight();

    juce::ColourGradient bg (juce::Colour (0xff000000), 0.0f, 0.0f,
                             juce::Colour (0xff101010), 0.0f, H, false);
    g.setGradientFill (bg);
    g.fillAll();

    // Падающие капли крови
    drawDrops (g, W, H);

    juce::Random r;
    for (int i = 0; i < 2600; ++i) {
        float x = r.nextFloat() * W;
        float y = r.nextFloat() * H;
        float sz = 1.0f + r.nextFloat() * 1.8f;
        g.setColour (juce::Colour (0x22d0d0d0));
        g.fillRect (x, y, sz, sz);
    }

    for (int i = 0; i < 90; ++i) {
        float x1 = r.nextFloat() * W;
        float y1 = r.nextFloat() * H;
        float len = 15.0f + r.nextFloat() * 70.0f;
        g.setColour (juce::Colour (0x1ed0d0d0));
        g.drawLine (x1, y1, x1 + len, y1 + (r.nextFloat() - 0.5f) * 3.0f, 0.8f);
    }

    for (int i = 0; i < 6; ++i) {
        float cx = 90.0f + (float)i * 160.0f + r.nextFloat() * 30.0f;
        float h = 14.0f + r.nextFloat() * 30.0f;
        g.setColour (juce::Colour (0xaaa01e18));
        g.drawLine (cx, 64.0f, cx, 64.0f + h, 2.2f);
        g.setColour (juce::Colour (0xffb02018));
        g.fillEllipse (cx - 2.4f, 64.0f + h, 4.8f, 7.0f);
    }

    juce::ColourGradient vig (juce::Colour (0x00000000), W * 0.5f, H * 0.45f,
                              juce::Colour (0xf0000000), W * 0.5f, H, true);
    g.setGradientFill (vig);
    g.fillRect (getLocalBounds());

    juce::Path frame;
    frame.startNewSubPath (2.0f, 5.0f);
    frame.lineTo (W - 5.0f, 1.0f);
    frame.lineTo (W - 1.0f, H - 4.0f);
    frame.lineTo (4.0f, H - 1.0f);
    frame.closeSubPath();
    g.setColour (juce::Colour (0xff7a7a7a));
    g.strokePath (frame, juce::PathStrokeType (2.4f));
    g.setColour (juce::Colour (0xffa01e18));
    g.strokePath (frame, juce::PathStrokeType (1.0f));

    g.setColour (juce::Colour (0xcc050505));
    g.fillRect (0.0f, 0.0f, W, 64.0f);
    g.setColour (juce::Colour (0xff8a8a8a));
    g.drawLine (20.0f, 62.0f, W - 20.0f, 63.0f, 1.2f);

    auto drawCross = [&](float cx, float cy, float s)
    {
        g.setColour (juce::Colour (0xffc0c0c0));
        g.drawLine (cx - s, cy, cx + s, cy, 1.4f);
        g.drawLine (cx, cy - s * 1.5f, cx, cy + s * 0.7f, 1.4f);
    };
    drawCross (20.0f, 32.0f, 6.0f);
    drawCross (W - 20.0f, 32.0f, 6.0f);

    auto drawColumn = [&](int x, int y, int w, int h, const juce::String& name)
    {
        juce::Path p;
        p.startNewSubPath ((float)x + 3.0f, (float)y + 6.0f);
        p.lineTo ((float)(x + w) - 7.0f, (float)y + 1.0f);
        p.lineTo ((float)(x + w) - 1.0f, (float)(y + h) - 5.0f);
        p.lineTo ((float)x + 5.0f, (float)(y + h) - 1.0f);
        p.closeSubPath();

        g.setColour (juce::Colour (0xcc080808));
        g.fillPath (p);
        g.setColour (juce::Colour (0xff6a6a6a));
        g.strokePath (p, juce::PathStrokeType (1.4f));

        auto labelW = (float)juce::jmax (130, (int)name.length() * 8 + 40);
        auto labelRect = juce::Rectangle<float> ((float)x + 14.0f, (float)y - 11.0f, labelW, 20.0f);
        g.setColour (juce::Colour (0xff0a0a0a));
        g.fillRect (labelRect);
        g.setColour (juce::Colour (0xff8a8a8a));
        g.drawRect (labelRect, 1.2f);

        g.setColour (juce::Colour (0xffe0e0e0));
        g.setFont (juce::Font (juce::FontOptions ("Georgia", 11.0f, juce::Font::bold)));
        g.drawText (name, labelRect.withTrimmedLeft (22.0f).toNearestInt(), juce::Justification::centredLeft, false);

        drawStencilSkull (g, labelRect.getX() + 11.0f, labelRect.getCentreY() - 1.0f, 5.2f);
    };

    drawColumn (18,  100, 312, 730, "TOWER I  //  OSC + MOD");
    drawColumn (356, 100, 312, 730, "TOWER II  //  FILTER + ENV");
    drawColumn (692, 100, 310, 730, "TOWER III  //  FX + MASTER");

    g.setColour (juce::Colour (0xffa01e18));
    g.setFont (juce::Font (juce::FontOptions ("Georgia", 9.0f, juce::Font::bold)));
    g.drawText ("OSC 1",        30,  112, 120, 12, juce::Justification::centredLeft, false);
    g.drawText ("OSC 2",        176, 112, 120, 12, juce::Justification::centredLeft, false);
    g.drawText ("OSC 3",        30,  238, 120, 12, juce::Justification::centredLeft, false);
    g.drawText ("MODULATION",   30,  364, 140, 12, juce::Justification::centredLeft, false);
    g.drawText ("FILTER",       366, 112, 120, 12, juce::Justification::centredLeft, false);
    g.drawText ("ENVELOPE",     366, 282, 120, 12, juce::Justification::centredLeft, false);
    g.drawText ("LFO",          366, 404, 120, 12, juce::Justification::centredLeft, false);
    g.drawText ("DIST / BIT",   702, 112, 120, 12, juce::Justification::centredLeft, false);
    g.drawText ("DELAY",        702, 326, 120, 12, juce::Justification::centredLeft, false);
    g.drawText ("REVERB",       702, 434, 120, 12, juce::Justification::centredLeft, false);
    g.drawText ("MASTER",       702, 562, 120, 12, juce::Justification::centredLeft, false);

    g.drawText ("SHE SEES YOU...", W - 220.0f, 48.0f, 200.0f, 14.0f, juce::Justification::centredRight, false);
}

void HarmonyOfFlowersEditor::resized() {}

void HarmonyOfFlowersEditor::addSlider (const juce::String& name, const juce::String& id,
                                        int x, int y, int w, int h)
{
    auto s = std::make_unique<S>();
    s->slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    s->slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, w, 16);
    s->slider.setBounds (x, y, w, h);
    addAndMakeVisible (s->slider);

    s->label.setText (name, juce::dontSendNotification);
    s->label.setColour (juce::Label::textColourId, juce::Colour (0xff9a9a9a));
    s->label.setJustificationType (juce::Justification::centred);
    s->label.setBounds (x, y - 14, w, 14);
    addAndMakeVisible (s->label);

    s->att = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        proc.apvts, id, s->slider);
    sliders.push_back (std::move (s));
}

void HarmonyOfFlowersEditor::addCombo (const juce::String& name, const juce::String& id,
                                       const juce::StringArray& items,
                                       int x, int y, int w, int h)
{
    auto c = std::make_unique<C>();
    c->combo.addItemList (items, 1);
    c->combo.setBounds (x, y, w, h);
    addAndMakeVisible (c->combo);

    c->label.setText (name, juce::dontSendNotification);
    c->label.setColour (juce::Label::textColourId, juce::Colour (0xff9a9a9a));
    c->label.setJustificationType (juce::Justification::centred);
    c->label.setBounds (x, y - 14, w, 14);
    addAndMakeVisible (c->label);

    c->att = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (
        proc.apvts, id, c->combo);
    combos.push_back (std::move (c));
}

void HarmonyOfFlowersEditor::addToggle (const juce::String& name, const juce::String& id,
                                        int x, int y, int w, int h)
{
    auto t = std::make_unique<T>();
    t->button.setButtonText (name);
    t->button.setColour (juce::ToggleButton::textColourId, juce::Colour (0xffd0d0d0));
    t->button.setColour (juce::ToggleButton::tickColourId, juce::Colour (0xffa01e18));
    t->button.setColour (juce::ToggleButton::tickDisabledColourId, juce::Colour (0xff3a3a3a));
    t->button.setBounds (x, y, w, h);
    addAndMakeVisible (t->button);

    t->att = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
        proc.apvts, id, t->button);
    toggles.push_back (std::move (t));
}
