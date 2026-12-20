#include "PluginProcessor.h"
#include <cmath>

// ================= LOOK & FEEL =================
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

// ================= EDITOR =================
class HarmonyOfFlowersEditor : public juce::AudioProcessorEditor,
                               private juce::Timer
{
public:
    HarmonyOfFlowersEditor (HarmonyOfFlowersProcessor&);
    ~HarmonyOfFlowersEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override {}

private:
    HarmonyOfFlowersProcessor& proc;

    struct S { juce::Slider slider; juce::Label label; std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> att; };
    struct C { juce::ComboBox combo; juce::Label label; std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> att; };
    struct T { juce::ToggleButton button; std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> att; };
    struct Drop { float x = 0.0f, y = 0.0f, speed = 0.0f, len = 0.0f, size = 0.0f; };

    std::vector<std::unique_ptr<S>> sliders;
    std::vector<std::unique_ptr<C>> combos;
    std::vector<std::unique_ptr<T>> toggles;

    juce::ComboBox presetBox;
    juce::Label titleLabel;
    juce::Label subTitleLabel;

    std::vector<Drop> drops;
    void timerCallback() override;
    void initDrops();
    void drawDrops (juce::Graphics& g, float W, float H);

    void addSlider (const juce::String& name, const juce::String& id, int x, int y, int w, int h);
    void addCombo  (const juce::String& name, const juce::String& id, const juce::StringArray& items, int x, int y, int w, int h);
    void addToggle (const juce::String& name, const juce::String& id, int x, int y, int w, int h);
};

// ================= PROCESSOR =================
HarmonyOfFlowersProcessor::HarmonyOfFlowersProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMS", createLayout())
{
    for (auto& v : voices)
        v.adsr.setParameters({0.01f, 0.3f, 0.7f, 0.5f});
}

HarmonyOfFlowersProcessor::~HarmonyOfFlowersProcessor() {}

juce::AudioProcessorValueTreeState::ParameterLayout
HarmonyOfFlowersProcessor::createLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;
    auto addF = [&](const char* id, const char* name, float min, float max, float def){
        p.push_back (std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{id,1}, name, juce::NormalisableRange<float>(min,max), def));
    };
    auto addB = [&](const char* id, const char* name, bool def){
        p.push_back (std::make_unique<juce::AudioParameterBool>(
            juce::ParameterID{id,1}, name, def));
    };

    addF("osc1wave","Osc1 Wave",0,4,1);
    addF("osc1lvl","Osc1 Level",0,1,0.6f);
    addF("osc2wave","Osc2 Wave",0,4,2);
    addF("osc2lvl","Osc2 Level",0,1,0.4f);
    addF("osc2det","Osc2 Detune",-12,12,0.0f);
    addF("osc3wave","Osc3 Wave",0,4,4);
    addF("osc3lvl","Osc3 Level",0,1,0.3f);
    addF("osc3det","Osc3 Detune",-24,24,7.0f);
    addF("sublvl","Sub Level",0,1,0.5f);
    addF("fmamt","FM Amount",0,1,0.0f);
    addF("ringamt","Ring Mod",0,1,0.0f);
    addF("unison","Unison Voices",1,7,1);
    addF("unisondet","Unison Detune",0,1,0.2f);

    addB("subOn","Sub On",true);
    addB("fmOn","FM On",true);
    addB("ringOn","Ring On",true);
    addB("unisonOn","Unison On",true);
    addB("distOn","Dist On",true);
    addB("bitOn","Bit On",true);
    addB("delayOn","Delay On",true);
    addB("reverbOn","Reverb On",true);

    addF("cutoff","Cutoff",20,18000,1200);
    addF("resonance","Resonance",0,1,0.7f);
    addF("filtertype","Filter Type",0,2,0);

    addF("attack","Attack",0.001f,3.0f,0.01f);
    addF("decay","Decay",0.001f,3.0f,0.3f);
    addF("sustain","Sustain",0,1,0.7f);
    addF("release","Release",0.001f,5.0f,0.5f);

    addF("lforate","LFO Rate",0.01f,20.0f,2.0f);
    addF("lfodepth","LFO Depth",0,1,0.0f);
    addF("lfotarget","LFO Target",0,3,0);
    addF("lfoshape","LFO Shape",0,3,0);

    addF("drive","Distortion",0,1,0.2f);
    addF("driveType","Dist Type",0,2,0);
    addF("bits","Bit Depth",2,16,16);
    addF("downsample","Downsample",1,20,1);
    addF("bitmix","Bitcrush Mix",0,1,0.0f);

    addF("delayTime","Delay Time",0.01f,1.5f,0.35f);
    addF("delayFb","Delay Feedback",0,0.95f,0.4f);
    addF("delayMix","Delay Mix",0,1,0.2f);

    addF("revSize","Reverb Size",0,1,0.8f);
    addF("revDamp","Reverb Damp",0,1,0.4f);
    addF("revMix","Reverb Mix",0,1,0.4f);

    addF("volume","Volume",0,1,0.7f);
    addF("velSens","Vel Sens",0,1,0.8f);
    addF("masterDrive","Master Drive",0,1,0.0f);
    addF("width","Stereo Width",0,2,1.0f);
    addF("octave","Octave Shift",-2,2,0);
    addF("currentPreset","Preset",0,21,0);

    return {p.begin(), p.end()};
}

void HarmonyOfFlowersProcessor::prepareToPlay (double sampleRate, int samples)
{
    currentSampleRate = sampleRate;
    juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32)samples, 2 };
    filter.prepare(spec);
    filter.setType(juce::dsp::StateVariableTPTFilterType::lowpass);
    reverb.setSampleRate(sampleRate);

    int bufSize = (int)(sampleRate * 2.0);
    delayBuffer.setSize(2, bufSize);
    delayBuffer.clear();
    delayWrite = 0;

    for (auto& v : voices)
        v.adsr.setSampleRate(sampleRate);
}

void HarmonyOfFlowersProcessor::releaseResources() {}

bool HarmonyOfFlowersProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

static inline float lfoValue(int shape, double phase, float depth)
{
    float v = 0;
    float p = (float)std::fmod(phase, 1.0);
    switch(shape){
        case 0: v = (float)std::sin(phase * juce::MathConstants<double>::twoPi); break;
        case 1: v = 4.0f * std::abs(p - 0.5f) - 1.0f; break;
        case 2: v = 2.0f * p - 1.0f; break;
        case 3: v = p < 0.5f ? 1.0f : -1.0f; break;
    }
    return v * depth;
}

static inline float makeWave(int type, double ph, float fmamt)
{
    double p = std::fmod(ph, 1.0);
    switch(type){
        case 0: return (float)std::sin(ph * juce::MathConstants<double>::twoPi);
        case 1: return (float)(2.0*p - 1.0);
        case 2: return p < 0.5 ? 1.0f : -1.0f;
        case 3: return juce::Random::getSystemRandom().nextFloat()*2.0f - 1.0f;
        case 4: {
            double mod = std::sin(ph * juce::MathConstants<double>::twoPi * 2.7 + fmamt * 6.2831853);
            return (float)std::sin(ph*juce::MathConstants<double>::twoPi + mod * (fmamt * 3.0));
        }
    }
    return 0.0f;
}

static inline float signf(float x){ return x < 0 ? -1.0f : 1.0f; }

void HarmonyOfFlowersProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    auto get = [&](const char* id)->float{ return apvts.getRawParameterValue(id)->load(); };
    auto getB = [&](const char* id)->bool{ return apvts.getRawParameterValue(id)->load() > 0.5f; };

    const float osc1wave = get("osc1wave"), osc1lvl = get("osc1lvl");
    const float osc2wave = get("osc2wave"), osc2lvl = get("osc2lvl"), osc2det = get("osc2det");
    const float osc3wave = get("osc3wave"), osc3lvl = get("osc3lvl"), osc3det = get("osc3det");
    const float sublvl = get("sublvl"), fmamt = get("fmamt"), ringamt = get("ringamt");
    const float unison = get("unison"), uniDet = get("unisondet");
    const float cutoff = get("cutoff"), resonance = get("resonance"), ftype = get("filtertype");
    const float atk = get("attack"), dec = get("decay"), sus = get("sustain"), rel = get("release");
    const float lfoRate = get("lforate"), lfoDepth = get("lfodepth");
    const float lfoTarget = get("lfotarget"), lfoShape = get("lfoshape");
    const float drive = get("drive"), driveType = get("driveType");
    const float bits = get("bits"), downS = get("downsample"), bitMix = get("bitmix");
    const float dTime = get("delayTime"), dFb = get("delayFb"), dMix = get("delayMix");
    const float revSize = get("revSize"), revDamp = get("revDamp"), revMix = get("revMix");
    const float volume = get("volume");
    const float velSens = get("velSens");
    const float masterDrive = get("masterDrive");
    const float width = get("width");
    const float octave = get("octave");

    const bool subOn = getB("subOn"), fmOn = getB("fmOn"), ringOn = getB("ringOn");
    const bool unisonOn = getB("unisonOn"), distOn = getB("distOn"), bitOn = getB("bitOn");
    const bool delayOn = getB("delayOn"), reverbOn = getB("reverbOn");

    for (const auto meta : midi) {
        auto msg = meta.getMessage();
        if (msg.isNoteOn()) {
            int idx = -1;
            for (int i=0;i<NUM_VOICES;i++) if(!voices[i].active){ idx=i; break; }
            if (idx<0) idx=0;
            auto& v = voices[idx];
            v.active = true;
            v.midiNote = msg.getNoteNumber() + (int)octave * 12;
            v.velocity = 1.0f - velSens + msg.getFloatVelocity() * velSens;
            v.freq = juce::MidiMessage::getMidiNoteInHertz(v.midiNote);
            v.phase1 = v.phase2 = v.phase3 = v.phaseSub = v.phaseFM = v.lfoPhase = 0.0;
            v.adsr.setParameters({ atk, dec, sus, rel });
            v.adsr.noteOn();
        } else if (msg.isNoteOff()) {
            for (auto& v : voices)
                if (v.active && v.midiNote == msg.getNoteNumber() + (int)octave * 12)
                    v.adsr.noteOff();
        }
    }

    filter.setType(ftype < 0.5f ? juce::dsp::StateVariableTPTFilterType::lowpass :
                   ftype < 1.5f ? juce::dsp::StateVariableTPTFilterType::highpass :
                                  juce::dsp::StateVariableTPTFilterType::bandpass);

    const int N = buffer.getNumSamples();
    juce::AudioBuffer<float> mix(2, N);
    mix.clear();

    static double lfoPhaseGlobal = 0.0;
    const double lfoInc = lfoRate / currentSampleRate;

    for (auto& v : voices) {
        if (!v.active) continue;

        for (int s=0; s<N; ++s) {
            if (!v.adsr.isActive()) { v.active = false; break; }
            float env = v.adsr.getNextSample();

            float lfoVal = lfoValue((int)lfoShape, v.lfoPhase, lfoDepth);
            v.lfoPhase += lfoInc;
            if (v.lfoPhase > 1.0) v.lfoPhase -= 1.0;

            double detuneAmt = (lfoTarget < 0.5f) ? lfoVal * 2.0 : 0.0;
            double baseFreq = v.freq * std::pow(2.0, detuneAmt/12.0);

            double f1 = baseFreq;
            double f2 = baseFreq * std::pow(2.0, osc2det/12.0);
            double f3 = baseFreq * std::pow(2.0, osc3det/12.0);
            double fsub = baseFreq * 0.5;

            int uniN = (unisonOn ? juce::jmax(1, (int)unison) : 1);
            float o1=0, o2=0, o3=0;
            for (int u=0; u<uniN; ++u) {
                double det = (uniN==1) ? 0.0 : (u - (uniN-1)*0.5) * uniDet * 0.1;
                double f1u = f1 * std::pow(2.0, det/12.0);
                o1 += makeWave((int)osc1wave, v.phase1, fmamt);
                o2 += makeWave((int)osc2wave, v.phase2, fmamt);
                o3 += makeWave((int)osc3wave, v.phase3, fmamt);
                v.phase1 += f1u / currentSampleRate;
            }
            o1 /= uniN; o2 /= uniN; o3 /= uniN;

            v.phase2 += f2 / currentSampleRate;
            v.phase3 += f3 / currentSampleRate;
            v.phaseSub += fsub / currentSampleRate;
            v.phaseFM += (baseFreq * 2.0) / currentSampleRate;

            if (v.phase1 > 1.0) v.phase1 -= 1.0;
            if (v.phase2 > 1.0) v.phase2 -= 1.0;
            if (v.phase3 > 1.0) v.phase3 -= 1.0;
            if (v.phaseSub > 1.0) v.phaseSub -= 1.0;
            if (v.phaseFM > 1.0) v.phaseFM -= 1.0;

            float sub = subOn ? (float)std::sin(v.phaseSub * juce::MathConstants<double>::twoPi) : 0.0f;
            float sig = o1*osc1lvl + o2*osc2lvl + o3*osc3lvl + sub*sublvl;

            if (ringOn && ringamt > 0.001f) {
                float mod = (float)std::sin(v.phase2 * juce::MathConstants<double>::twoPi * 3.17f);
                sig = sig*(1.0f - ringamt) + sig*mod*ringamt;
            }
            if (fmOn && fmamt > 0.001f) {
                float mod = (float)std::sin(v.phaseFM * juce::MathConstants<double>::twoPi);
                sig += mod * fmamt * 0.5f;
            }

            sig *= env * v.velocity * 0.3f;
            mix.addSample(0, s, sig);
            mix.addSample(1, s, sig);
        }
    }

    for (int s=0; s<N; ++s) {
        float lfoV = lfoValue((int)lfoShape, lfoPhaseGlobal, lfoDepth);
        lfoPhaseGlobal += lfoInc;
        if (lfoPhaseGlobal > 1.0) lfoPhaseGlobal -= 1.0;

        float c = cutoff;
        if (lfoTarget > 0.5f && lfoTarget < 1.5f)
            c *= std::pow(2.0f, lfoV * 4.0f);
        c = juce::jlimit(20.0f, 18000.0f, c);
        filter.setCutoffFrequency(c);
        filter.setResonance(juce::jlimit(0.5f, 20.0f, 1.0f + resonance*15.0f));

        for (int ch=0; ch<2; ++ch) {
            float x = mix.getSample(ch, s);
            float y = filter.processSample(ch, x);
            mix.setSample(ch, s
