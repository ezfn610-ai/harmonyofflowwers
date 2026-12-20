#include "PluginEditor.h"

HarmonyOfFlowersEditor::HarmonyOfFlowersEditor (HarmonyOfFlowersProcessor& p)
    : AudioProcessorEditor (&p), proc (p)
{
    setSize (960, 660);
    setResizable (true, true);

    titleLabel.setText ("HARMONY OF FLOWERS", juce::dontSendNotification);
    titleLabel.setFont (juce::Font (juce::FontOptions (22.0f, juce::Font::bold)));
    titleLabel.setColour (juce::Label::textColourId, juce::Colour (0xff8f00ff));
    titleLabel.setJustificationType (juce::Justification::centredLeft);
    titleLabel.setBounds (20, 20, 400, 30);
    addAndMakeVisible (titleLabel);

    presetBox.addItemList({"Whispers","Scream","Abyss","Ritual",
                           "Demon Choir","Static Fear","Pulse",
                           "Metal Screech","Heartbeat","Ghost",
                           "Bells of Death","Init"}, 1);
    presetBox.setSelectedId (1);
    presetBox.setColour (juce::ComboBox::backgroundColourId, juce::Colour (0xff1a001a));
    presetBox.setColour (juce::ComboBox::textColourId, juce::Colour (0xffe0b0ff));
    presetBox.setColour (juce::ComboBox::outlineColourId, juce::Colour (0xff6a00aa));
    presetBox.setBounds (440, 20, 200, 28);
    presetBox.onChange = [this]{
        proc.setCurrentProgram (presetBox.getSelectedItemIndex());
    };
    addAndMakeVisible (presetBox);

    // OSC 1
    addCombo  ("Osc1",     "osc1wave", {"Sine","Saw","Square","Noise","DarkFM"}, 20, 90, 140, 26);
    addSlider ("Osc1 Lvl", "osc1lvl",  20, 122, 140, 62);

    // OSC 2
    addCombo  ("Osc2",     "osc2wave", {"Sine","Saw","Square","Noise","DarkFM"}, 175, 90, 140, 26);
    addSlider ("Osc2 Lvl", "osc2lvl",  175, 122, 68, 62);
    addSlider ("Detune",   "osc2det",  247, 122, 68, 62);

    // OSC 3
    addCombo  ("Osc3",     "osc3wave", {"Sine","Saw","Square","Noise","DarkFM"}, 330, 90, 140, 26);
    addSlider ("Osc3 Lvl", "osc3lvl",  330, 122, 68, 62);
    addSlider ("Detune",   "osc3det",  402, 122, 68, 62);

    // SUB / FM / RING / UNISON
    addSlider ("Sub",     "sublvl",    485, 122, 68, 62);
    addSlider ("FM",      "fmamt",     20, 200, 90, 62);
    addSlider ("Ring",    "ringamt",   115, 200, 90, 62);
    addSlider ("Unison",  "unison",    210, 200, 90, 62);
    addSlider ("Uni Det", "unisondet", 305, 200, 90, 62);

    // FILTER
    addSlider ("Cutoff",  "cutoff",    20, 290, 120, 62);
    addSlider ("Reso",    "resonance", 150, 290, 100, 62);
    addCombo  ("FiltType","filtertype", {"LP","HP","BP"}, 260, 318, 100, 26);

    // ADSR
    addSlider ("A", "attack",  20, 380, 70, 62);
    addSlider ("D", "decay",   100, 380, 70, 62);
    addSlider ("S", "sustain", 180, 380, 70, 62);
    addSlider ("R", "release", 260, 380, 70, 62);

    // LFO
    addSlider ("LFO Rate",  "lforate",  350, 380, 80, 62);
    addSlider ("LFO Depth", "lfodepth", 440, 380, 80, 62);
    addCombo  ("LFO Tgt",   "lfotarget", {"Pitch","Filter","Amp","FM"}, 530, 408, 100, 26);
    addCombo  ("LFO Shp",   "lfoshape",  {"Sin","Tri","Saw","Sqr"}, 640, 408, 100, 26);

    // FX
    addSlider ("Drive",    "drive",     20, 480, 90, 62);
    addCombo  ("DistType", "driveType", {"Hard","Fold","Tanh"}, 115, 508, 90, 26);
    addSlider ("Bits",     "bits",      210, 480, 80, 62);
    addSlider ("DownS",    "downsample",300, 480, 80, 62);
    addSlider ("BitMix",   "bitmix",    390, 480, 80, 62);

    // DELAY
    addSlider ("D.Time", "delayTime", 20, 570, 90, 62);
    addSlider ("D.Fb",   "delayFb",   115, 570, 90, 62);
    addSlider ("D.Mix",  "delayMix",  210, 570, 90, 62);

    // REVERB
    addSlider ("R.Size", "revSize", 320, 570, 90, 62);
    addSlider ("R.Damp", "revDamp", 415, 570, 90, 62);
    addSlider ("R.Mix",  "revMix",  510, 570, 90, 62);

    // VOLUME
    addSlider ("Vol", "volume", 620, 570, 90, 62);
}

HarmonyOfFlowersEditor::~HarmonyOfFlowersEditor() {}

void HarmonyOfFlowersEditor::paint (juce::Graphics& g)
{
    juce::ColourGradient grad (juce::Colour (0xff0a0010), 0, 0,
                               juce::Colour (0xff1a0025), 0, (float)getHeight(), false);
    g.setGradientFill (grad);
    g.fillAll();

    g.setColour (juce::Colour (0xff3a0055));
    g.drawRect (getLocalBounds(), 2);

    g.setColour (juce::Colour (0xff5a0088));
    g.drawLine (20, 78, (float)getWidth() - 20, 78, 1.0f);
}

void HarmonyOfFlowersEditor::resized() {}

void HarmonyOfFlowersEditor::addSlider (const juce::String& name, const juce::String& id,
                                        int x, int y, int w, int h)
{
    auto s = std::make_unique<S>();
    s->slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    s->slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, w, 16);
    s->slider.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xffaa00ff));
    s->slider.setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour (0xff2a0033));
    s->slider.setColour (juce::Slider::thumbColourId, juce::Colour (0xffcc44ff));
    s->slider.setColour (juce::Slider::textBoxTextColourId, juce::Colour (0xffe0b0ff));
    s->slider.setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xff0a0010));
    s->slider.setColour (juce::Slider::textBoxOutlineColourId, juce::Colour (0xff3a0055));
    s->slider.setBounds (x, y, w, h);
    addAndMakeVisible (s->slider);

    s->label.setText (name, juce::dontSendNotification);
    s->label.setFont (juce::Font (juce::FontOptions (11.0f)));
    s->label.setColour (juce::Label::textColourId, juce::Colour (0xffb080d0));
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
    c->combo.setColour (juce::ComboBox::backgroundColourId, juce::Colour (0xff1a001a));
    c->combo.setColour (juce::ComboBox::textColourId, juce::Colour (0xffe0b0ff));
    c->combo.setColour (juce::ComboBox::outlineColourId, juce::Colour (0xff6a00aa));
    c->combo.setBounds (x, y, w, h);
    addAndMakeVisible (c->combo);

    c->label.setText (name, juce::dontSendNotification);
    c->label.setFont (juce::Font (juce::FontOptions (11.0f)));
    c->label.setColour (juce::Label::textColourId, juce::Colour (0xffb080d0));
    c->label.setJustificationType (juce::Justification::centred);
    c->label.setBounds (x, y - 14, w, 14);
    addAndMakeVisible (c->label);

    c->att = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (
        proc.apvts, id, c->combo);
    combos.push_back (std::move (c));
}
