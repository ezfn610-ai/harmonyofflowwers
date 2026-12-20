#include "PluginEditor.h"

// ====== СТИЛЬ: ПСИХБОЛЬНИЦА / КЛАДБИЩЕ / ГОТИЧЕСКАЯ АНИМЕ-ТЯНКА ======
struct AsylumLookAndFeel : juce::LookAndFeel_V4
{
    AsylumLookAndFeel()
    {
        setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xff5a2e2a));
        setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour (0xff14110f));
        setColour (juce::Slider::thumbColourId, juce::Colour (0xff8a5a4e));
        setColour (juce::Slider::textBoxTextColourId, juce::Colour (0xffb8a89a));
        setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xff0a0908));
        setColour (juce::Slider::textBoxOutlineColourId, juce::Colour (0xff3a2a24));
        setColour (juce::ComboBox::backgroundColourId, juce::Colour (0xff120e0c));
        setColour (juce::ComboBox::textColourId, juce::Colour (0xffb8a89a));
        setColour (juce::ComboBox::outlineColourId, juce::Colour (0xff4a2e26));
        setColour (juce::ToggleButton::textColourId, juce::Colour (0xffb8a89a));
        setColour (juce::ToggleButton::tickColourId, juce::Colour (0xff8a2a22));
        setColour (juce::ToggleButton::tickDisabledColourId, juce::Colour (0xff3a2a24));
    }

    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPosProportional, float rotaryStartAngle,
                           float rotaryEndAngle, juce::Slider&) override
    {
        auto bounds = juce::Rectangle<int> (x, y, width, height).toFloat().reduced (6.0f);
        auto centre = bounds.getCentre();
        auto radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f;
        auto angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

        g.setColour (juce::Colour (0xbb000000));
        g.fillEllipse (bounds.translated (1, 3).withSizeKeepingCentre (bounds.getWidth()*1.04f, bounds.getHeight()*1.02f));

        juce::Path rim;
        const int segs = 36;
        for (int i = 0; i <= segs; ++i) {
            float a = (float)i / segs * juce::MathConstants<float>::twoPi;
            float jag = 1.0f + 0.05f * std::sin (a * 7.0f) + 0.03f * std::sin (a * 19.0f);
            auto p = centre + juce::Point<float> (std::cos(a), std::sin(a)) * radius * jag;
            if (i==0) rim.startNewSubPath(p); else rim.lineTo(p);
        }
        rim.closeSubPath();
        g.setColour (juce::Colour (0xff0d0b0a));
        g.fillPath (rim);
        g.setColour (juce::Colour (0xff4a2e26));
        g.strokePath (rim, juce::PathStrokeType (1.4f));

        g.setColour (juce::Colour (0xff171210));
        g.fillEllipse (bounds.reduced (radius * 0.16f));
        g.setColour (juce::Colour (0xff2e1e18));
        g.drawEllipse (bounds.reduced (radius * 0.16f), 1.0f);

        for (int i = 0; i < 12; ++i) {
            float t = (float)i / 11.0f;
            float a = rotaryStartAngle + t * (rotaryEndAngle - rotaryStartAngle);
            auto dir = juce::Point<float> (std::cos (a - juce::MathConstants<float>::halfPi),
                                           std::sin (a - juce::MathConstants<float>::halfPi));
            auto p1 = centre + dir * (radius * 0.95f);
            auto p2 = centre + dir * (radius * (i % 3 == 0 ? 1.10f : 1.04f));
            g.setColour (i % 3 == 0 ? juce::Colour (0xff7a2a22) : juce::Colour (0xff3a2a24));
            g.drawLine ({p1, p2}, 1.2f);
        }

        juce::Path arc;
        arc.addCentredArc (centre.x, centre.y, radius * 0.80f, radius * 0.80f,
                           0.0f, rotaryStartAngle, angle, true);
        g.setColour (juce::Colour (0x335a2e2a));
        g.strokePath (arc, juce::PathStrokeType (10.0f));
        g.setColour (juce::Colour (0xff8a2a22));
        g.strokePath (arc, juce::PathStrokeType (3.2f));

        juce::Path star;
        const int pts = 5;
        float rOut = radius * 0.40f;
        for (int i = 0; i < pts; ++i) {
            float a = juce::MathConstants<float>::twoPi * ((i * 2) % pts) / pts - juce::MathConstants<float>::halfPi;
            auto p = centre + juce::Point<float> (std::cos(a), std::sin(a)) * rOut;
            if (i == 0) star.startNewSubPath(p); else star.lineTo(p);
        }
        star.closeSubPath();
        g.setColour (juce::Colour (0x665a2e2a));
        g.strokePath (star, juce::PathStrokeType (1.0f));

        auto dotX = centre.x + std::cos (angle - juce::MathConstants<float>::halfPi) * radius * 0.80f;
        auto dotY = centre.y + std::sin (angle - juce::MathConstants<float>::halfPi) * radius * 0.80f;
        g.setColour (juce::Colour (0x99000000));
        g.fillEllipse (dotX - 6.0f, dotY - 5.0f, 12.0f, 12.0f);
        g.setColour (juce::Colour (0xffd8c8b8));
        g.fillEllipse (dotX - 4.4f, dotY - 4.4f, 8.8f, 8.8f);
        g.setColour (juce::Colour (0xff7a1a14));
        g.fillEllipse (dotX - 2.0f, dotY - 2.0f, 4.0f, 4.0f);
        g.setColour (juce::Colour (0xff120a08));
        g.fillEllipse (dotX - 0.8f, dotY - 0.8f, 1.6f, 1.6f);

        g.setColour (juce::Colour (0xaa7a5a4e));
        g.drawLine (centre.x - 3.0f, centre.y, centre.x + 3.0f, centre.y, 1.2f);
        g.drawLine (centre.x, centre.y - 2.0f, centre.x, centre.y + 4.0f, 1.2f);
    }

    void drawComboBox (juce::Graphics& g, int width, int height, bool,
                       int, int, int, int, juce::ComboBox&) override
    {
        juce::Path box;
        box.startNewSubPath (2, 1);
        box.lineTo (width - 1, 2);
        box.lineTo (width - 3, height - 1);
        box.lineTo (1, height - 2);
        box.closeSubPath();

        g.setColour (juce::Colour (0xff120e0c));
        g.fillPath (box);
        g.setColour (juce::Colour (0xff4a2e26));
        g.strokePath (box, juce::PathStrokeType (1.0f));

        juce::Path arrow;
        auto cx = (float)width - 14.0f, cy = (float)height * 0.5f;
        arrow.startNewSubPath (cx - 4, cy - 3);
        arrow.lineTo (cx + 4, cy - 1);
        arrow.lineTo (cx - 1, cy + 4);
        arrow.closeSubPath();
        g.setColour (juce::Colour (0xff9a6a5e));
        g.fillPath (arrow);
        g.setColour (juce::Colour (0xff5a2e2a));
        g.drawLine (cx - 5, cy - 4, cx + 5, cy + 4, 1.0f);

        g.setColour (juce::Colour (0xff7a2a22));
        g.fillEllipse (6.0f, (float)height * 0.5f - 2.0f, 4.5f, 4.5f);
        g.setColour (juce::Colour (0xffe0d0c0));
        g.fillEllipse (7.3f, (float)height * 0.5f - 0.7f, 1.8f, 1.8f);
    }

    juce::Font getComboBoxFont (juce::ComboBox&) override
    {
        return juce::Font (juce::FontOptions ("Georgia", 12.0f, juce::Font::plain));
    }
    juce::Font getLabelFont (juce::Label&) override
    {
        return juce::Font (juce::FontOptions ("Georgia", 10.0f, juce::Font::italic));
    }
};

// ====== ПРОЦЕДУРНАЯ КРИПОВАЯ АНИМЕ-ТЯНКА-ГОТКА ======
static void drawCreepyGothAnimeGirl (juce::Graphics& g, float W, float H)
{
    const float alpha = 0.22f;
    const float cx = W * 0.80f;       // справа, чтобы не мешать ручкам
    const float top = H * 0.06f;

    auto colMain = juce::Colour (0xff2a1418);
    auto colHair = juce::Colour (0xff140a0c);
    auto colSkin = juce::Colour (0xffc8b8b0);
    auto colDress = juce::Colour (0xff161016);
    auto colBlood = juce::Colour (0xff8a1a14);
    auto colEye = juce::Colour (0xffd8c8a8);

    // Длинные волосы (задний слой)
    juce::Path hairBack;
    hairBack.startNewSubPath (cx - 150, top + 120);
    hairBack.cubicTo (cx - 190, top + 420, cx - 170, H * 0.9f, cx - 130, H);
    hairBack.lineTo (cx + 130, H);
    hairBack.cubicTo (cx + 170, H * 0.9f, cx + 190, top + 420, cx + 150, top + 120);
    hairBack.closeSubPath();
    g.setColour (colHair.withAlpha (alpha));
    g.fillPath (hairBack);

    // Платье/тело (силуэт)
    juce::Path dress;
    dress.startNewSubPath (cx - 90, top + 260);
    dress.cubicTo (cx - 160, top + 380, cx - 220, H * 0.85f, cx - 260, H);
    dress.lineTo (cx + 260, H);
    dress.cubicTo (cx + 220, H * 0.85f, cx + 160, top + 380, cx + 90, top + 260);
    dress.closeSubPath();
    g.setColour (colDress.withAlpha (alpha));
    g.fillPath (dress);

    // Воротник-кружево
    juce::Path collar;
    collar.startNewSubPath (cx - 70, top + 250);
    collar.cubicTo (cx - 30, top + 310, cx + 30, top + 310, cx + 70, top + 250);
    collar.lineTo (cx + 40, top + 320);
    collar.lineTo (cx - 40, top + 320);
    collar.closeSubPath();
    g.setColour (colMain.withAlpha (alpha * 1.1f));
    g.fillPath (collar);

    // Шея
    g.setColour (colSkin.withAlpha (alpha * 1.2f));
    g.fillRect (cx - 22, top + 200, 44, 70);

    // Лицо (овал)
    juce::Path face;
    face.addEllipse (cx - 85, top + 70, 170, 190);
    g.setColour (colSkin.withAlpha (alpha * 1.35f));
    g.fillPath (face);

    // Чёлка/волосы спереди
    juce::Path fringe;
    fringe.startNewSubPath (cx - 100, top + 90);
    fringe.cubicTo (cx - 80, top + 10, cx + 80, top + 10, cx + 100, top + 90);
    fringe.cubicTo (cx + 60, top + 150, cx + 30, top + 110, cx, top + 170);
    fringe.cubicTo (cx - 30, top + 110, cx - 60, top + 150, cx - 100, top + 90);
    fringe.closeSubPath();
    g.setColour (colHair.withAlpha (alpha * 1.2f));
    g.fillPath (fringe);

    // Глаза (светящиеся, узкие, жуткие)
    auto drawEye = [&](float ex, float ey, bool flip)
    {
        juce::Path eye;
        eye.startNewSubPath (ex - 26, ey);
        eye.quadraticTo (ex, ey - (flip ? 16 : 14), ex + 26, ey + (flip ? 2 : -2));
        eye.quadraticTo (ex, ey + 12, ex - 26, ey);
        eye.closeSubPath();
        g.setColour (juce::Colour (0xff1a0606).withAlpha (alpha * 1.6f));
        g.fillPath (eye);
        g.setColour (colEye.withAlpha (alpha * 2.0f));
        g.fillEllipse (ex - 6, ey - 5, 12, 12);
        g.setColour (colBlood.withAlpha (alpha * 2.4f));
        g.fillEllipse (ex - 2, ey - 2, 4, 4);
        // кровавые подтёки под глазами
        g.setColour (colBlood.withAlpha (alpha * 1.3f));
        g.drawLine (ex, ey + 8, ex - 2, ey + 34, 1.8f);
        g.drawLine (ex + 6, ey + 6, ex + 8, ey + 26, 1.2f);
    };
    drawEye (cx - 40, top + 160, false);
    drawEye (cx + 40, top + 160, true);

    // Рот (жуткая ухмылка)
    juce::Path mouth;
    mouth.startNewSubPath (cx - 26, top + 215);
    mouth.quadraticTo (cx, top + 235, cx + 26, top + 215);
    g.setColour (juce::Colour (0xff2a0606).withAlpha (alpha * 1.8f));
    g.strokePath (mouth, juce::PathStrokeType (2.5f));

    // Кровавые слёзы/потёки по лицу
    g.setColour (colBlood.withAlpha (alpha * 1.4f));
    g.drawLine (cx - 60, top + 195, cx - 66, top + 280, 2.0f);
    g.drawLine (cx + 62, top + 200, cx + 70, top + 300, 1.6f);

    // Готический крест на груди
    g.setColour (colMain.withAlpha (alpha * 1.6f));
    g.drawLine (cx, top + 330, cx, top + 400, 3.0f);
    g.drawLine (cx - 18, top + 355, cx + 18, top + 355, 3.0f);

    // Паутина в углу
    g.setColour (juce::Colour (0xff6a5a4e).withAlpha (alpha * 0.9f));
    for (int i = 1; i <= 5; ++i) {
        float r = i * 26.0f;
        g.drawEllipse (W - 160, 70, r * 2, r * 2, 0.8f);
    }
    for (int i = 0; i < 6; ++i) {
        float a = i * juce::MathConstants<float>::pi / 5.0f;
        g.drawLine (W - 160, 70,
                    W - 160 + std::cos(a) * 140, 70 + std::sin(a) * 140, 0.8f);
    }
}

HarmonyOfFlowersEditor::HarmonyOfFlowersEditor (HarmonyOfFlowersProcessor& p)
    : AudioProcessorEditor (&p), proc (p)
{
    setSize (1000, 820);
    setResizable (true, true);
    setLookAndFeel (new AsylumLookAndFeel());

    titleLabel.setText ("H A R M O N Y   O F   F L O W E R S", juce::dontSendNotification);
    titleLabel.setFont (juce::Font (juce::FontOptions ("Times New Roman", 26.0f, juce::Font::bold)));
    titleLabel.setColour (juce::Label::textColourId, juce::Colour (0xffc8b8a8));
    titleLabel.setJustificationType (juce::Justification::centredLeft);
    titleLabel.setBounds (30, 14, 520, 34);
    addAndMakeVisible (titleLabel);

    subTitleLabel.setText ("// PSYCH WARD  //  DO NOT TRUST THE FLOWERS", juce::dontSendNotification);
    subTitleLabel.setFont (juce::Font (juce::FontOptions ("Georgia", 11.0f, juce::Font::italic)));
    subTitleLabel.setColour (juce::Label::textColourId, juce::Colour (0xff8a2a22));
    subTitleLabel.setJustificationType (juce::Justification::centredLeft);
    subTitleLabel.setBounds (32, 46, 460, 16);
    addAndMakeVisible (subTitleLabel);

    presetBox.addItemList({"Whispers","Scream","Abyss","Ritual",
                           "Demon Choir","Static Fear","Pulse",
                           "Metal Screech","Heartbeat","Ghost",
                           "Bells of Death","Dark Bells 1","Dark Bells 2",
                           "Gothic Lead","Doom Lead","Requiem Lead",
                           "Cathedral Organ","Choir of Bones","Nightmare Pad",
                           "Funeral Bell","Ritual Drum","Init"}, 1);
    presetBox.setSelectedId (proc.getCurrentProgram() + 1, juce::dontSendNotification);
    presetBox.setBounds (540, 22, 260, 30);
    presetBox.onChange = [this]{ proc.setCurrentProgram (presetBox.getSelectedItemIndex()); };
    addAndMakeVisible (presetBox);

    addCombo  ("OSC 1", "osc1wave", {"Sine","Saw","Square","Noise","DarkFM"}, 30, 112, 140, 26);
    addSlider ("Lvl",   "osc1lvl",  30, 146, 140, 68);

    addCombo  ("OSC 2", "osc2wave", {"Sine","Saw","Square","Noise","DarkFM"}, 190, 112, 140, 26);
    addSlider ("Lvl",   "osc2lvl",  190, 146, 68, 68);
    addSlider ("Det",   "osc2det",  258, 146, 68, 68);

    addCombo  ("OSC 3", "osc3wave", {"Sine","Saw","Square","Noise","DarkFM"}, 350, 112, 140, 26);
    addSlider ("Lvl",   "osc3lvl",  350, 146, 68, 68);
    addSlider ("Det",   "osc3det",  418, 146, 68, 68);

    addSlider ("Sub",   "sublvl",   506, 146, 68, 68);

    addSlider ("FM",      "fmamt",     30, 264, 100, 68);
    addSlider ("Ring",    "ringamt",   140, 264, 100, 68);
    addSlider ("Unison",  "unison",    250, 264, 100, 68);
    addSlider ("Uni Det", "unisondet", 360, 264, 100, 68);

    addToggle ("Sub",   "subOn",    30, 360, 76, 22);
    addToggle ("FM",    "fmOn",     112, 360, 76, 22);
    addToggle ("Ring",  "ringOn",   194, 360, 76, 22);
    addToggle ("Uni",   "unisonOn", 276, 360, 76, 22);
    addToggle ("Dist",  "distOn",   358, 360, 76, 22);
    addToggle ("Bit",   "bitOn",    440, 360, 76, 22);
    addToggle ("Delay", "delayOn",  522, 360, 76, 22);
    addToggle ("Rev",   "reverbOn", 604, 360, 76, 22);

    addSlider ("Cutoff",  "cutoff",    30, 444, 140, 68);
    addSlider ("Reso",    "resonance", 190, 444, 120, 68);
    addCombo  ("FiltType","filtertype", {"LP","HP","BP"}, 330, 474, 110, 26);

    addSlider ("A", "attack",  30, 562, 80, 68);
    addSlider ("D", "decay",   116, 562, 80, 68);
    addSlider ("S", "sustain", 202, 562, 80, 68);
    addSlider ("R", "release", 288, 562, 80, 68);

    addSlider ("LFO Rate",  "lforate",  400, 562, 90, 68);
    addSlider ("LFO Depth", "lfodepth", 500, 562, 90, 68);
    addCombo  ("LFO Tgt",   "lfotarget", {"Pitch","Filter","Amp","FM"}, 610, 592, 110, 26);
    addCombo  ("LFO Shp",   "lfoshape",  {"Sin","Tri","Saw","Sqr"}, 730, 592, 110, 26);

    addSlider ("Drive",    "drive",     30, 694, 96, 68);
    addCombo  ("DistType", "driveType", {"Hard","Fold","Tanh"}, 136, 724, 96, 26);
    addSlider ("Bits",     "bits",      246, 694, 90, 68);
    addSlider ("DownS",    "downsample",342, 694, 90, 68);
    addSlider ("BitMix",   "bitmix",    438, 694, 90, 68);

    addSlider ("D.Time", "delayTime",   30, 780, 90, 58);
    addSlider ("D.Fb",   "delayFb",     128, 780, 90, 58);
    addSlider ("D.Mix",  "delayMix",    226, 780, 90, 58);

    addSlider ("R.Size", "revSize",     340, 780, 90, 58);
    addSlider ("R.Damp", "revDamp",     438, 780, 90, 58);
    addSlider ("R.Mix",  "revMix",      536, 780, 90, 58);

    addSlider ("Vol",    "volume",      660, 780, 84, 58);
    addSlider ("Vel",    "velSens",     746, 780, 70, 58);
    addSlider ("MDrv",   "masterDrive", 818, 780, 70, 58);
    addSlider ("Width",  "width",       890, 780, 70, 58);
    addSlider ("Oct",    "octave",      30, 780, 70, 58);
}

HarmonyOfFlowersEditor::~HarmonyOfFlowersEditor()
{
    setLookAndFeel (nullptr);
}

void HarmonyOfFlowersEditor::paint (juce::Graphics& g)
{
    const float W = (float)getWidth(), H = (float)getHeight();

    // Фон
    juce::ColourGradient bg (juce::Colour (0xff060504), 0, 0,
                             juce::Colour (0xff14100e), 0, H, false);
    g.setGradientFill (bg);
    g.fillAll();

    // Криповая аниме-готка на фоне
    drawCreepyGothAnimeGirl (g, W, H);

    // Гнилостное свечение
    juce::ColourGradient glow (juce::Colour (0x225a1e18), W * 0.55f, H * 0.3f,
                               juce::Colour (0x00000000), W * 0.5f, H * 0.95f, true);
    g.setGradientFill (glow);
    g.fillRect (getLocalBounds());

    // Трещины
    g.setColour (juce::Colour (0x0e8a5a4e));
    for (int y = 0; y < getHeight(); y += 33) g.drawHorizontalLine (y, 0.0f, W);
    for (int x = 0; x < getWidth(); x += 47) g.drawVerticalLine (x, 0.0f, H);

    // Случайные царапины
    juce::Random r;
    for (int i = 0; i < 60; ++i) {
        float x1 = r.nextFloat() * W;
        float y1 = r.nextFloat() * H;
        float len = 10 + r.nextFloat() * 40;
        g.setColour (juce::Colour (0x1e8a5a4e));
        g.drawLine (x1, y1, x1 + len * (r.nextFloat()-0.5f), y1 + len * (r.nextFloat()-0.5f), 0.8f);
    }

    // Виньетка
    juce::ColourGradient vig (juce::Colour (0x00000000), W * 0.5f, H * 0.45f,
                              juce::Colour (0xf0000000), W * 0.5f, H, true);
    g.setGradientFill (vig);
    g.fillRect (getLocalBounds());

    // Рваная рамка
    juce::Path frame;
    frame.startNewSubPath (2, 4);
    frame.lineTo (W - 4, 1);
    frame.lineTo (W - 1, H - 3);
    frame.lineTo (3, H - 1);
    frame.closeSubPath();
    g.setColour (juce::Colour (0xff3a2a24));
    g.strokePath (frame, juce::PathStrokeType (2.4f));
    g.setColour (juce::Colour (0xff5a2e2a));
    g.strokePath (frame, juce::PathStrokeType (1.0f));

    // Шапка
    g.setColour (juce::Colour (0xcc0b0908));
    g.fillRect (0, 0, getWidth(), 68);
    g.setColour (juce::Colour (0xff4a2e26));
    g.drawLine (20, 66, W - 20, 67, 1.2f);

    // Кровавые потёки
    for (int i = 0; i < 5; ++i) {
        float cx = 80.0f + i * 190.0f + r.nextFloat()*30.0f;
        float h = 18.0f + r.nextFloat()*35.0f;
        g.setColour (juce::Colour (0xaa5a1410));
        g.drawLine (cx, 66, cx, 66 + h, 2.5f);
        g.setColour (juce::Colour (0xff8a2a22));
        g.fillEllipse (cx - 2.5f, 66 + h, 5.0f, 7.0f);
    }

    // Кресты
    auto drawCross = [&](float cx, float cy, float s)
    {
        g.setColour (juce::Colour (0xff8a5a4e));
        g.drawLine (cx - s, cy, cx + s, cy, 1.2f);
        g.drawLine (cx, cy - s * 1.4f, cx, cy + s * 0.6f, 1.2f);
    };
    drawCross (20.0f, 34.0f, 6.0f);
    drawCross (W - 20.0f, 34.0f, 6.0f);

    // Секции
    auto drawSection = [&](int x, int y, int w, int h, const juce::String& name)
    {
        juce::Path p;
        p.startNewSubPath (x + 2, y + 5);
        p.lineTo (x + w - 6, y + 1);
        p.lineTo (x + w - 1, y + h - 4);
        p.lineTo (x + 4, y + h - 1);
        p.closeSubPath();

        g.setColour (juce::Colour (0xbb120e0c));
        g.fillPath (p);
        g.setColour (juce::Colour (0xff3a2a24));
        g.strokePath (p, juce::PathStrokeType (1.3f));

        auto labelW = juce::jmax (130, (int)name.length() * 9 + 36);
        auto labelRect = juce::Rectangle<float> ((float)x + 16, (float)y - 10, (float)labelW, 19.0f);
        g.setColour (juce::Colour (0xff1c1512));
        g.fillRoundedRectangle (labelRect, 3.0f);
        g.setColour (juce::Colour (0xff6a2e26));
        g.drawRoundedRectangle (labelRect, 3.0f, 1.0f);

        g.setColour (juce::Colour (0xffd8c8b8));
        g.setFont (juce::Font (juce::FontOptions ("Georgia", 11.0f, juce::Font::italic)));
        g.drawText (name, labelRect.toNearestInt(), juce::Justification::centred, false);

        auto cx = labelRect.getX() + 9.0f;
        auto cy = labelRect.getCentreY();
        g.setColour (juce::Colour (0xffc8b8a8));
        g.fillEllipse (cx - 3.5f, cy - 4.0f, 7.0f, 6.5f);
        g.setColour (juce::Colour (0xff120a08));
        g.fillEllipse (cx - 2.2f, cy - 2.0f, 1.6f, 1.6f);
        g.fillEllipse (cx + 0.6f, cy - 2.0f, 1.6f, 1.6f);
        g.fillRect (cx - 0.8f, cy + 1.0f, 1.6f, 2.0f);
    };

    drawSection (18, 88,  964, 138, "OSCILLATORS");
    drawSection (18, 240, 964, 150, "MODULATION & TOGGLES");
    drawSection (18, 404, 964, 108, "FILTER");
    drawSection (18, 524, 964, 116, "ENVELOPE & LFO");
    drawSection (18, 652, 964, 160, "FX CHAIN / MASTER");

    g.setColour (juce::Colour (0xff6a2e26));
    g.setFont (juce::Font (juce::FontOptions ("Georgia", 9.0f, juce::Font::italic)));
    g.drawText ("DELAY",  30,  762, 100, 12, juce::Justification::centredLeft, false);
    g.drawText ("REVERB", 340, 762, 100, 12, juce::Justification::centredLeft, false);
    g.drawText ("MASTER", 660, 762, 100, 12, juce::Justification::centredLeft, false);
    g.drawText ("OCT",    30,  762, 70,  12, juce::Justification::centredLeft, false);
    g.drawText ("SHE SEES YOU...", W - 200, 48, 180, 14, juce::Justification::centredRight, false);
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
    s->label.setColour (juce::Label::textColourId, juce::Colour (0xff8a6a5e));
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
    c->label.setColour (juce::Label::textColourId, juce::Colour (0xff8a6a5e));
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
    t->button.setColour (juce::ToggleButton::textColourId, juce::Colour (0xffb8a89a));
    t->button.setColour (juce::ToggleButton::tickColourId, juce::Colour (0xff8a2a22));
    t->button.setColour (juce::ToggleButton::tickDisabledColourId, juce::Colour (0xff3a2a24));
    t->button.setBounds (x, y, w, h);
    addAndMakeVisible (t->button);

    t->att = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
        proc.apvts, id, t->button);
    toggles.push_back (std::move (t));
}
