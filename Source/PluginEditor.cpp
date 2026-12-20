#include "PluginEditor.h"

struct DarkLookAndFeel : juce::LookAndFeel_V4
{
    DarkLookAndFeel()
    {
        setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xff6b4a72));
        setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour (0xff1a141e));
        setColour (juce::Slider::thumbColourId, juce::Colour (0xff8a6a92));
        setColour (juce::Slider::textBoxTextColourId, juce::Colour (0xffb9a6c0));
        setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xff0d0b10));
        setColour (juce::Slider::textBoxOutlineColourId, juce::Colour (0xff2a2030));
        setColour (juce::ComboBox::backgroundColourId, juce::Colour (0xff141017));
        setColour (juce::ComboBox::textColourId, juce::Colour (0xffb9a6c0));
        setColour (juce::ComboBox::outlineColourId, juce::Colour (0xff4a3a52));
    }

    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPosProportional, float rotaryStartAngle,
                           float rotaryEndAngle, juce::Slider&) override
    {
        auto bounds = juce::Rectangle<int> (x, y, width, height).toFloat().reduced (5.0f);
        auto centre = bounds.getCentre();
        auto radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f;
        auto angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

        g.setColour (juce::Colour (0x88000000));
        g.fillEllipse (bounds.translated (0, 2));

        g.setColour (juce::Colour (0xff0d0b10));
        g.fillEllipse (bounds);
        g.setColour (juce::Colour (0xff4a3a52));
        g.drawEllipse (bounds, 1.2f);

        g.setColour (juce::Colour (0xff1a141e));
        g.fillEllipse (bounds.reduced (radius * 0.18f));
        g.setColour (juce::Colour (0xff2a2030));
        g.drawEllipse (bounds.reduced (radius * 0.18f), 1.0f);

        for (int i = 0; i < 11; ++i) {
            float t = (float)i / 10.0f;
            float a = rotaryStartAngle + t * (rotaryEndAngle - rotaryStartAngle);
            auto p1 = centre + juce::Point<float> (std::cos (a - juce::MathConstants<float>::halfPi),
                                                   std::sin (a - juce::MathConstants<float>::halfPi)) * (radius * 0.95f);
            auto p2 = centre + juce::Point<float> (std::cos (a - juce::MathConstants<float>::halfPi),
                                                   std::sin (a - juce::MathConstants<float>::halfPi)) * (radius * 1.02f);
            g.setColour (juce::Colour (0xff3a2e42));
            g.drawLine ({p1, p2}, 1.0f);
        }

        juce::Path arc;
        arc.addCentredArc (centre.x, centre.y, radius * 0.82f, radius * 0.82f,
                           0.0f, rotaryStartAngle, angle, true);
        g.setColour (juce::Colour (0x336b4a72));
        g.strokePath (arc, juce::PathStrokeType (8.0f));
        g.setColour (juce::Colour (0xff8a6a92));
        g.strokePath (arc, juce::PathStrokeType (3.2f));

        auto dotX = centre.x + std::cos (angle - juce::MathConstants<float>::halfPi) * radius * 0.82f;
        auto dotY = centre.y + std::sin (angle - juce::MathConstants<float>::halfPi) * radius * 0.82f;
        g.setColour (juce::Colour (0x55000000));
        g.fillEllipse (dotX - 4.0f, dotY - 3.0f, 8.0f, 8.0f);
        g.setColour (juce::Colour (0xffc0a8c8));
        g.fillEllipse (dotX - 2.8f, dotY - 2.8f, 5.6f, 5.6f);

        g.setColour (juce::Colour (0xff16121a));
        g.fillEllipse (centre.x - radius * 0.40f, centre.y - radius * 0.40f, radius * 0.80f, radius * 0.80f);
        g.setColour (juce::Colour (0x448a6a92));
        g.drawEllipse (centre.x - radius * 0.40f, centre.y - radius * 0.40f, radius * 0.80f, radius * 0.80f, 1.0f);

        g.setColour (juce::Colour (0xff8a6a92));
        g.fillEllipse (centre.x - 1.8f, centre.y - 1.8f, 3.6f, 3.6f);
    }

    void drawComboBox (juce::Graphics& g, int width, int height, bool,
                       int, int, int, int, juce::ComboBox&) override
    {
        auto bounds = juce::Rectangle<int> (0, 0, width, height).toFloat();
        juce::ColourGradient grad (juce::Colour (0xff1a141e), 0, 0,
                                   juce::Colour (0xff0d0b10), 0, (float)height, false);
        g.setGradientFill (grad);
        g.fillRoundedRectangle (bounds, 5.0f);
        g.setColour (juce::Colour (0xff4a3a52));
        g.drawRoundedRectangle (bounds.reduced (0.5f), 5.0f, 1.0f);

        juce::Path arrow;
        auto cx = (float)width - 13.0f, cy = (float)height * 0.5f;
        arrow.addTriangle (cx - 4.0f, cy - 2.0f, cx + 4.0f, cy - 2.0f, cx, cy + 3.0f);
        g.setColour (juce::Colour (0xff8a6a92));
        g.fillPath (arrow);

        g.setColour (juce::Colour (0xff6b4a72));
        g.fillEllipse (7.0f, (float)height * 0.5f - 1.5f, 3.0f, 3.0f);
    }

    juce::Font getComboBoxFont (juce::ComboBox&) override
    {
        return juce::Font (juce::FontOptions (12.0f));
    }
    juce::Font getLabelFont (juce::Label&) override
    {
        return juce::Font (juce::FontOptions (11.0f));
    }
};

HarmonyOfFlowersEditor::HarmonyOfFlowersEditor (HarmonyOfFlowersProcessor& p)
    : AudioProcessorEditor (&p), proc (p)
{
    setSize (1000, 760);
    setResizable (true, true);
    setLookAndFeel (new DarkLookAndFeel());

    titleLabel.setText ("H A R M O N Y   O F   F L O W E R S", juce::dontSendNotification);
    titleLabel.setFont (juce::Font (juce::FontOptions ("Times New Roman", 26.0f, juce::Font::bold)));
    titleLabel.setColour (juce::Label::textColourId, juce::Colour (0xffb9a6c0));
    titleLabel.setJustificationType (juce::Justification::centredLeft);
    titleLabel.setBounds (30, 14, 520, 34);
    addAndMakeVisible (titleLabel);

    subTitleLabel.setText ("// DARK SYNTH  v2.0  //  GOTHIC EDITION", juce::dontSendNotification);
    subTitleLabel.setFont (juce::Font (juce::FontOptions ("Georgia", 11.0f, juce::Font::italic)));
    subTitleLabel.setColour (juce::Label::textColourId, juce::Colour (0xff6b5a72));
    subTitleLabel.setJustificationType (juce::Justification::centredLeft);
    subTitleLabel.setBounds (32, 46, 400, 16);
    addAndMakeVisible (subTitleLabel);

    presetBox.addItemList({"Whispers","Scream","Abyss","Ritual",
                           "Demon Choir","Static Fear","Pulse",
                           "Metal Screech","Heartbeat","Ghost",
                           "Bells of Death","Dark Bells 1","Dark Bells 2",
                           "Gothic Lead","Doom Lead","Requiem Lead",
                           "Cathedral Organ","Choir of Bones","Nightmare Pad",
                           "Funeral Bell","Ritual Drum","Init"}, 1);
    presetBox.setSelectedId (1);
    presetBox.setBounds (540, 22, 260, 30);
    presetBox.onChange = [this]{ proc.setCurrentProgram (presetBox.getSelectedItemIndex()); };
    addAndMakeVisible (presetBox);

    // OSC 1
    addCombo  ("OSC 1",     "osc1wave", {"Sine","Saw","Square","Noise","DarkFM"}, 30, 108, 140, 26);
    addSlider ("Lvl",       "osc1lvl",  30, 142, 140, 68);

    // OSC 2
    addCombo  ("OSC 2",     "osc2wave", {"Sine","Saw","Square","Noise","DarkFM"}, 190, 108, 140, 26);
    addSlider ("Lvl",       "osc2lvl",  190, 142, 68, 68);
    addSlider ("Det",       "osc2det",  258, 142, 68, 68);

    // OSC 3
    addCombo  ("OSC 3",     "osc3wave", {"Sine","Saw","Square","Noise","DarkFM"}, 350, 108, 140, 26);
    addSlider ("Lvl",       "osc3lvl",  350, 142, 68, 68);
    addSlider ("Det",       "osc3det",  418, 142, 68, 68);

    // SUB / FM / RING / UNISON
    addSlider ("Sub",     "sublvl",    506, 142, 68, 68);
    addSlider ("FM",      "fmamt",     30, 236, 96, 68);
    addSlider ("Ring",    "ringamt",   130, 236, 96, 68);
    addSlider ("Unison",  "unison",    230, 236, 96, 68);
    addSlider ("Uni Det", "unisondet", 330, 236, 96, 68);

    // Toggles
    addToggle ("Sub",   "subOn",    30, 316, 70, 22);
    addToggle ("FM",    "fmOn",     106, 316, 70, 22);
    addToggle ("Ring",  "ringOn",   182, 316, 70, 22);
    addToggle ("Uni",   "unisonOn", 258, 316, 70, 22);
    addToggle ("Dist",  "distOn",   334, 316, 70, 22);
    addToggle ("Bit",   "bitOn",    410, 316, 70, 22);
    addToggle ("Delay", "delayOn",  486, 316, 70, 22);
    addToggle ("Rev",   "reverbOn", 562, 316, 70, 22);

    // FILTER
    addSlider ("Cutoff",  "cutoff",    30, 360, 140, 68);
    addSlider ("Reso",    "resonance", 175, 360, 120, 68);
    addCombo  ("FiltType","filtertype", {"LP","HP","BP"}, 305, 388, 100, 26);

    // ADSR
    addSlider ("A", "attack",  30, 470, 80, 68);
    addSlider ("D", "decay",   116, 470, 80, 68);
    addSlider ("S", "sustain", 202, 470, 80, 68);
    addSlider ("R", "release", 288, 470, 80, 68);

    // LFO
    addSlider ("LFO Rate",  "lforate",  400, 470, 90, 68);
    addSlider ("LFO Depth", "lfodepth", 496, 470, 90, 68);
    addCombo  ("LFO Tgt",   "lfotarget", {"Pitch","Filter","Amp","FM"}, 596, 498, 100, 26);
    addCombo  ("LFO Shp",   "lfoshape",  {"Sin","Tri","Saw","Sqr"}, 702, 498, 100, 26);

    // FX
    addSlider ("Drive",    "drive",     30, 590, 96, 68);
    addCombo  ("DistType", "driveType", {"Hard","Fold","Tanh"}, 132, 618, 96, 26);
    addSlider ("Bits",     "bits",      238, 590, 90, 68);
    addSlider ("DownS",    "downsample",332, 590, 90, 68);
    addSlider ("BitMix",   "bitmix",    426, 590, 90, 68);

    // DELAY
    addSlider ("D.Time", "delayTime", 30, 690, 96, 68);
    addSlider ("D.Fb",   "delayFb",   132, 690, 96, 68);
    addSlider ("D.Mix",  "delayMix",  234, 690, 96, 68);

    // REVERB
    addSlider ("R.Size", "revSize", 336, 690, 96, 68);
    addSlider ("R.Damp", "revDamp", 438, 690, 96, 68);
    addSlider ("R.Mix",  "revMix",  540, 690, 96, 68);

    // MASTER
    addSlider ("Vol",   "volume",      660, 690, 90, 68);
    addSlider ("Vel",   "velSens",     750, 690, 70, 68);
    addSlider ("MDrv",  "masterDrive", 824, 690, 70, 68);
    addSlider ("Width", "width",       898, 690, 70, 68);
    addSlider ("Oct",   "octave",      30, 600, 70, 68);
}

HarmonyOfFlowersEditor::~HarmonyOfFlowersEditor()
{
    setLookAndFeel (nullptr);
}

void HarmonyOfFlowersEditor::paint (juce::Graphics& g)
{
    const float W = (float)getWidth(), H = (float)getHeight();

    juce::ColourGradient bg (juce::Colour (0xff050406), 0, 0,
                             juce::Colour (0xff141018), 0, H, false);
    g.setGradientFill (bg);
    g.fillAll();

    juce::ColourGradient glow (juce::Colour (0x225a3a62), W * 0.5f, H * 0.35f,
                               juce::Colour (0x00000000), W * 0.5f, H * 0.9f, true);
    g.setGradientFill (glow);
    g.fillRect (getLocalBounds());

    g.setColour (juce::Colour (0x0c8a6a92));
    for (int y = 0; y < getHeight(); y += 6) g.drawHorizontalLine (y, 0.0f, W);
    for (int x = 0; x < getWidth(); x += 6) g.drawVerticalLine (x, 0.0f, H);

    juce::ColourGradient vig (juce::Colour (0x00000000), W * 0.5f, H * 0.45f,
                              juce::Colour (0xd0000000), W * 0.5f, H, true);
    g.setGradientFill (vig);
    g.fillRect (getLocalBounds());

    g.setColour (juce::Colour (0xff2a2030));
    g.drawRect (getLocalBounds(), 2);

    juce::ColourGradient headerGrad (juce::Colour (0xcc100c14), 0, 0,
                                     juce::Colour (0x00000000), 0, 70, false);
    g.setGradientFill (headerGrad);
    g.fillRect (0, 0, getWidth(), 70);

    g.setColour (juce::Colour (0xff4a3a52));
    g.drawLine (20, 68, W - 20, 68, 1.0f);
    g.setColour (juce::Colour (0x336b4a72));
    g.drawLine (20, 69, W - 20, 69, 1.0f);

    auto drawDiamond = [&](float cx, float cy, float r)
    {
        juce::Path p;
        p.startNewSubPath (cx, cy - r); p.lineTo (cx + r, cy);
        p.lineTo (cx, cy + r); p.lineTo (cx - r, cy); p.closeSubPath();
        g.setColour (juce::Colour (0xff8a6a92));
        g.strokePath (p, juce::PathStrokeType (1.0f));
    };
    drawDiamond (18.0f, 35.0f, 5.0f);
    drawDiamond (W - 18.0f, 35.0f, 5.0f);

    auto drawSection = [&](int x, int y, int w, int h, const juce::String& name)
    {
        g.setColour (juce::Colour (0xaa100c14));
        g.fillRoundedRectangle ((float)x, (float)y, (float)w, (float)h, 8.0f);
        g.setColour (juce::Colour (0xff3a2e42));
        g.drawRoundedRectangle ((float)x, (float)y, (float)w, (float)h, 8.0f, 1.2f);
        g.setColour (juce::Colour (0x228a6a92));
        g.drawRoundedRectangle ((float)x + 3, (float)y + 3, (float)w - 6, (float)h - 6, 6.0f, 0.8f);

        auto labelW = juce::jmax (120, (int)name.length() * 9 + 30);
        auto labelRect = juce::Rectangle<float> ((float)x + 10, (float)y - 9, (float)labelW, 18.0f);
        g.setColour (juce::Colour (0xff1a141e));
        g.fillRoundedRectangle (labelRect, 9.0f);
        g.setColour (juce::Colour (0xff5a4a62));
        g.drawRoundedRectangle (labelRect, 9.0f, 1.0f);

        g.setColour (juce::Colour (0xffb9a6c0));
        g.setFont (juce::Font (juce::FontOptions ("Georgia", 11.0f, juce::Font::italic)));
        g.drawText (name, labelRect.toNearestInt(), juce::Justification::centred, false);

        g.setColour (juce::Colour (0xff8a6a92));
        g.fillEllipse (labelRect.getX() + 6.0f, labelRect.getCentreY() - 1.5f, 3.0f, 3.0f);
    };

    drawSection (18, 88, 964, 138, "OSCILLATORS");
    drawSection (18, 230, 964, 120, "MODULATION & TOGGLES");
    drawSection (18, 356, 964, 84,  "FILTER");
    drawSection (18, 450, 964, 100, "ENVELOPE & LFO");
    drawSection (18, 560, 964, 190, "FX CHAIN / MASTER");

    g.setColour (juce::Colour (0xff6b5a72));
    g.setFont (juce::Font (juce::FontOptions ("Georgia", 9.0f, juce::Font::italic)));
    g.drawText ("DELAY",  30, 670, 100, 12, juce::Justification::centredLeft, false);
    g.drawText ("REVERB", 340, 670, 100, 12, juce::Justification::centredLeft, false);
    g.drawText ("MASTER", 660, 670, 100, 12, juce::Justification::centredLeft, false);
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
    s->label.setColour (juce::Label::textColourId, juce::Colour (0xff8a7a92));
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
    c->label.setColour (juce::Label::textColourId, juce::Colour (0xff8a7a92));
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
    t->button.setColour (juce::ToggleButton::textColourId, juce::Colour (0xffb9a6c0));
    t->button.setColour (juce::ToggleButton::tickColourId, juce::Colour (0xff8a6a92));
    t->button.setColour (juce::ToggleButton::tickDisabledColourId, juce::Colour (0xff3a2e42));
    t->button.setBounds (x, y, w, h);
    addAndMakeVisible (t->button);

    t->att = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
        proc.apvts, id, t->button);
    toggles.push_back (std::move (t));
}
