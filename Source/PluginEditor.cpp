#include "PluginEditor.h"

// =================== LOOK AND FEEL ===================
struct NeonLookAndFeel : juce::LookAndFeel_V4
{
    NeonLookAndFeel()
    {
        setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xffaa00ff));
        setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour (0xff2a0033));
        setColour (juce::Slider::thumbColourId, juce::Colour (0xffcc44ff));
        setColour (juce::Slider::textBoxTextColourId, juce::Colour (0xffe0b0ff));
        setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xff0a0010));
        setColour (juce::Slider::textBoxOutlineColourId, juce::Colour (0xff3a0055));
        setColour (juce::ComboBox::backgroundColourId, juce::Colour (0xff1a001a));
        setColour (juce::ComboBox::textColourId, juce::Colour (0xffe0b0ff));
        setColour (juce::ComboBox::outlineColourId, juce::Colour (0xff6a00aa));
    }

    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPosProportional, float rotaryStartAngle,
                           float rotaryEndAngle, juce::Slider&) override
    {
        auto bounds = juce::Rectangle<int> (x, y, width, height).toFloat().reduced (5.0f);
        auto centre = bounds.getCentre();
        auto radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f;
        auto angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

        // Тень
        g.setColour (juce::Colour (0x88000000));
        g.fillEllipse (bounds.translated (0, 2));

        // Внешний корпус
        g.setColour (juce::Colour (0xff0d0014));
        g.fillEllipse (bounds);
        g.setColour (juce::Colour (0xff5a0088));
        g.drawEllipse (bounds, 1.2f);

        // Внутреннее кольцо
        g.setColour (juce::Colour (0xff22002e));
        g.fillEllipse (bounds.reduced (radius * 0.18f));
        g.setColour (juce::Colour (0xff3a0055));
        g.drawEllipse (bounds.reduced (radius * 0.18f), 1.0f);

        // Тики (риски) вокруг ручки
        for (int i = 0; i < 11; ++i)
        {
            float t = (float)i / 10.0f;
            float a = rotaryStartAngle + t * (rotaryEndAngle - rotaryStartAngle);
            auto p1 = centre + juce::Point<float> (std::cos (a - juce::MathConstants<float>::halfPi),
                                                   std::sin (a - juce::MathConstants<float>::halfPi)) * (radius * 0.95f);
            auto p2 = centre + juce::Point<float> (std::cos (a - juce::MathConstants<float>::halfPi),
                                                   std::sin (a - juce::MathConstants<float>::halfPi)) * (radius * 1.02f);
            g.setColour (juce::Colour (0xff4a0066));
            g.drawLine ({p1, p2}, 1.0f);
        }

        // Дуга значения
        juce::Path arc;
        arc.addCentredArc (centre.x, centre.y, radius * 0.82f, radius * 0.82f,
                           0.0f, rotaryStartAngle, angle, true);

        // Свечение
        g.setColour (juce::Colour (0x22cc44ff));
        g.strokePath (arc, juce::PathStrokeType (8.0f));

        // Основная дуга
        g.setColour (juce::Colour (0xffbb22ff));
        g.strokePath (arc, juce::PathStrokeType (3.2f));

        // Точка-индикатор
        auto dotX = centre.x + std::cos (angle - juce::MathConstants<float>::halfPi) * radius * 0.82f;
        auto dotY = centre.y + std::sin (angle - juce::MathConstants<float>::halfPi) * radius * 0.82f;
        g.setColour (juce::Colour (0x55000000));
        g.fillEllipse (dotX - 4.0f, dotY - 3.0f, 8.0f, 8.0f);
        g.setColour (juce::Colour (0xffe8c8ff));
        g.fillEllipse (dotX - 2.8f, dotY - 2.8f, 5.6f, 5.6f);

        // Блик в центре
        g.setColour (juce::Colour (0xff1c0028));
        g.fillEllipse (centre.x - radius * 0.40f, centre.y - radius * 0.40f,
                       radius * 0.80f, radius * 0.80f);
        g.setColour (juce::Colour (0x44cc88ff));
        g.drawEllipse (centre.x - radius * 0.40f, centre.y - radius * 0.40f,
                       radius * 0.80f, radius * 0.80f, 1.0f);

        // Маленькая LED-точка в центре
        g.setColour (juce::Colour (0xffcc44ff));
        g.fillEllipse (centre.x - 1.8f, centre.y - 1.8f, 3.6f, 3.6f);
    }

    void drawComboBox (juce::Graphics& g, int width, int height, bool,
                       int, int, int, int, juce::ComboBox& box) override
    {
        auto bounds = juce::Rectangle<int> (0, 0, width, height).toFloat();
        juce::ColourGradient grad (juce::Colour (0xff220030), 0, 0,
                                   juce::Colour (0xff0d0014), 0, (float)height, false);
        g.setGradientFill (grad);
        g.fillRoundedRectangle (bounds, 5.0f);

        g.setColour (juce::Colour (0xff7a00bb));
        g.drawRoundedRectangle (bounds.reduced (0.5f), 5.0f, 1.0f);

        // Стрелка
        juce::Path arrow;
        auto cx = (float)width - 13.0f;
        auto cy = (float)height * 0.5f;
        arrow.addTriangle (cx - 4.0f, cy - 2.0f, cx + 4.0f, cy - 2.0f, cx, cy + 3.0f);
        g.setColour (juce::Colour (0xffcc44ff));
        g.fillPath (arrow);

        // Мини-точка слева
        g.setColour (juce::Colour (0xffaa00ff));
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

// =================== BACKGROUND IMAGE ===================
static juce::Image loadBgImage()
{
    const char* data = BinaryData::bg_png;
    if (data == nullptr) return juce::Image();
    juce::MemoryInputStream stream (data, BinaryData::bg_pngSize, false);
    return juce::ImageFileFormat::loadFrom (stream);
}

// =================== EDITOR ===================
HarmonyOfFlowersEditor::HarmonyOfFlowersEditor (HarmonyOfFlowersProcessor& p)
    : AudioProcessorEditor (&p), proc (p)
{
    setSize (980, 720);
    setResizable (true, true);

    setLookAndFeel (new NeonLookAndFeel());

    titleLabel.setText ("HARMONY OF FLOWERS", juce::dontSendNotification);
    titleLabel.setFont (juce::Font (juce::FontOptions (24.0f, juce::Font::bold)));
    titleLabel.setColour (juce::Label::textColourId, juce::Colour (0xffdd88ff));
    titleLabel.setJustificationType (juce::Justification::centredLeft);
    titleLabel.setBounds (30, 14, 420, 34);
    addAndMakeVisible (titleLabel);

    subTitleLabel.setText ("// DARK SYNTH  v1.0.7", juce::dontSendNotification);
    subTitleLabel.setFont (juce::Font (juce::FontOptions (11.0f)));
    subTitleLabel.setColour (juce::Label::textColourId, juce::Colour (0xff8f55b5));
    subTitleLabel.setJustificationType (juce::Justification::centredLeft);
    subTitleLabel.setBounds (32, 46, 300, 16);
    addAndMakeVisible (subTitleLabel);

    presetBox.addItemList({"Whispers","Scream","Abyss","Ritual",
                           "Demon Choir","Static Fear","Pulse",
                           "Metal Screech","Heartbeat","Ghost",
                           "Bells of Death","Init"}, 1);
    presetBox.setSelectedId (1);
    presetBox.setBounds (470, 22, 230, 30);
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

    // FILTER
    addSlider ("Cutoff",  "cutoff",    30, 342, 140, 68);
    addSlider ("Reso",    "resonance", 175, 342, 120, 68);
    addCombo  ("FiltType","filtertype", {"LP","HP","BP"}, 305, 370, 100, 26);

    // ADSR
    addSlider ("A", "attack",  30, 452, 80, 68);
    addSlider ("D", "decay",   116, 452, 80, 68);
    addSlider ("S", "sustain", 202, 452, 80, 68);
    addSlider ("R", "release", 288, 452, 80, 68);

    // LFO
    addSlider ("LFO Rate",  "lforate",  400, 452, 90, 68);
    addSlider ("LFO Depth", "lfodepth", 496, 452, 90, 68);
    addCombo  ("LFO Tgt",   "lfotarget", {"Pitch","Filter","Amp","FM"}, 596, 480, 100, 26);
    addCombo  ("LFO Shp",   "lfoshape",  {"Sin","Tri","Saw","Sqr"}, 702, 480, 100, 26);

    // FX
    addSlider ("Drive",    "drive",     30, 580, 96, 68);
    addCombo  ("DistType", "driveType", {"Hard","Fold","Tanh"}, 132, 608, 96, 26);
    addSlider ("Bits",     "bits",      238, 580, 90, 68);
    addSlider ("DownS",    "downsample",332, 580, 90, 68);
    addSlider ("BitMix",   "bitmix",    426, 580, 90, 68);

    // DELAY
    addSlider ("D.Time", "delayTime", 30, 670, 96, 68);
    addSlider ("D.Fb",   "delayFb",   132, 670, 96, 68);
    addSlider ("D.Mix",  "delayMix",  234, 670, 96, 68);

    // REVERB
    addSlider ("R.Size", "revSize", 336, 670, 96, 68);
    addSlider ("R.Damp", "revDamp", 438, 670, 96, 68);
    addSlider ("R.Mix",  "revMix",  540, 670, 96, 68);

    // VOLUME
    addSlider ("Vol", "volume", 660, 670, 96, 68);
}

HarmonyOfFlowersEditor::~HarmonyOfFlowersEditor()
{
    setLookAndFeel (nullptr);
}

void HarmonyOfFlowersEditor::paint (juce::Graphics& g)
{
    // Базовый фон
    g.fillAll (juce::Colour (0xff050008));

    // Фоновая картинка
    static juce::Image bg = loadBgImage();
    if (bg.isValid())
    {
        g.setOpacity (0.50f);
        g.drawImage (bg, getLocalBounds().toFloat(),
                     juce::RectanglePlacement::fillDestination);
        g.setOpacity (1.0f);
    }

    // Виньетка (тёмный градиент по краям)
    juce::ColourGradient vig (juce::Colour (0x00000000), (float)getWidth() * 0.5f, (float)getHeight() * 0.45f,
                              juce::Colour (0xdd000000), (float)getWidth() * 0.5f, (float)getHeight(), true);
    g.setGradientFill (vig);
    g.fillRect (getLocalBounds());

    // Тонкая сетка (горизонтальные линии)
    g.setColour (juce::Colour (0x14cc88ff));
    for (int y = 0; y < getHeight(); y += 4)
        g.drawHorizontalLine (y, 0.0f, (float)getWidth());

    // Внешняя рамка
    g.setColour (juce::Colour (0xff3a0055));
    g.drawRect (getLocalBounds(), 2);

    // Верхняя панель
    juce::ColourGradient headerGrad (juce::Colour (0xcc12001c), 0, 0,
                                     juce::Colour (0x00000000), 0, 70, false);
    g.setGradientFill (headerGrad);
    g.fillRect (0, 0, getWidth(), 70);

    // Линия под заголовком
    g.setColour (juce::Colour (0xff6a00aa));
    g.drawLine (20, 68, (float)getWidth() - 20, 68, 1.0f);
    g.setColour (juce::Colour (0x44cc44ff));
    g.drawLine (20, 69, (float)getWidth() - 20, 69, 1.0f);

    // Декоративные ромбы по углам заголовка
    auto drawDiamond = [&](float cx, float cy, float r)
    {
        juce::Path p;
        p.startNewSubPath (cx, cy - r);
        p.lineTo (cx + r, cy);
        p.lineTo (cx, cy + r);
        p.lineTo (cx - r, cy);
        p.closeSubPath();
        g.setColour (juce::Colour (0xffcc44ff));
        g.strokePath (p, juce::PathStrokeType (1.0f));
    };
    drawDiamond (18.0f, 35.0f, 5.0f);
    drawDiamond ((float)getWidth() - 18.0f, 35.0f, 5.0f);

    // Рамки секций
    auto drawSection = [&](int x, int y, int w, int h, const juce::String& name)
    {
        // Фон секции
        g.setColour (juce::Colour (0xaa12001a));
        g.fillRoundedRectangle ((float)x, (float)y, (float)w, (float)h, 8.0f);

        // Рамка
        g.setColour (juce::Colour (0xff5a0088));
        g.drawRoundedRectangle ((float)x, (float)y, (float)w, (float)h, 8.0f, 1.2f);

        // Внутренняя тонкая рамка
        g.setColour (juce::Colour (0x33cc44ff));
        g.drawRoundedRectangle ((float)x + 3, (float)y + 3, (float)w - 6, (float)h - 6, 6.0f, 0.8f);

        // Заголовок секции (капсула)
        auto labelW = juce::jmax (90, (int)name.length() * 8 + 26);
        auto labelRect = juce::Rectangle<float> ((float)x + 10, (float)y - 9, (float)labelW, 18.0f);
        g.setColour (juce::Colour (0xff20002e));
        g.fillRoundedRectangle (labelRect, 9.0f);
        g.setColour (juce::Colour (0xff7a00bb));
        g.drawRoundedRectangle (labelRect, 9.0f, 1.0f);

        g.setColour (juce::Colour (0xffdd88ff));
        g.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
        g.drawText (name, labelRect.toNearestInt(), juce::Justification::centred, false);

        // Маленькая LED-точка слева от названия
        g.setColour (juce::Colour (0xffcc44ff));
        g.fillEllipse (labelRect.getX() + 6.0f, labelRect.getCentreY() - 1.5f, 3.0f, 3.0f);
    };

    drawSection (18, 88, 944, 138, "OSCILLATORS");
    drawSection (18, 238, 944, 84,  "MODULATION");
    drawSection (18, 334, 944, 84,  "FILTER");
    drawSection (18, 430, 944, 90,  "ENVELOPE & LFO");
    drawSection (18, 532, 944, 176, "FX CHAIN / OUTPUT");

    // Мини-подписи на нижней панели
    g.setColour (juce::Colour (0xff8f55b5));
    g.setFont (juce::Font (juce::FontOptions (9.0f)));
    g.drawText ("DELAY", 30, 650, 100, 12, juce::Justification::centredLeft, false);
    g.drawText ("REVERB", 340, 650, 100, 12, juce::Justification::centredLeft, false);
    g.drawText ("OUT", 665, 650, 100, 12, juce::Justification::centredLeft, false);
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
    c->combo.setBounds (x, y, w, h);
    addAndMakeVisible (c->combo);

    c->label.setText (name, juce::dontSendNotification);
    c->label.setColour (juce::Label::textColourId, juce::Colour (0xffb080d0));
    c->label.setJustificationType (juce::Justification::centred);
    c->label.setBounds (x, y - 14, w, 14);
    addAndMakeVisible (c->label);

    c->att = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (
        proc.apvts, id, c->combo);
    combos.push_back (std::move (c));
}
