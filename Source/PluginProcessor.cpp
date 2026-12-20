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
            mix.setSample(ch, s, y);
        }
    }

    if (distOn) {
        for (int s=0; s<N; ++s) {
            for (int ch=0; ch<2; ++ch) {
                float x = mix.getSample(ch, s);
                float d = 1.0f + drive * 10.0f;
                if (driveType < 0.5f) x = juce::jlimit(-1.0f, 1.0f, x * d);
                else if (driveType < 1.5f) {
                    float t = x * d; int iter = 0;
                    while (std::abs(t) > 1.0f && iter++ < 8) t = 2.0f * signf(t) - t;
                    x = t;
                } else x = std::tanh(x * d);
                mix.setSample(ch, s, x);
            }
        }
    }

    if (bitOn && bitMix > 0.001f) {
        float q = std::pow(2.0f, bits) - 1.0f;
        int ds = juce::jmax(1, (int)downS);
        for (int s=0; s<N; ++s) {
            if (dsCount % ds == 0) {
                holdL = std::round(mix.getSample(0, s) * q) / q;
                holdR = std::round(mix.getSample(1, s) * q) / q;
            }
            dsCount++;
            mix.setSample(0, s, mix.getSample(0, s)*(1.0f - bitMix) + holdL*bitMix);
            mix.setSample(1, s, mix.getSample(1, s)*(1.0f - bitMix) + holdR*bitMix);
        }
    }

    if (delayOn) {
        int dBufSize = delayBuffer.getNumSamples();
        int dSamples = juce::jlimit(1, dBufSize - 1, (int)(dTime * currentSampleRate));
        for (int s=0; s<N; ++s) {
            for (int ch=0; ch<2; ++ch) {
                int read = (delayWrite - dSamples + dBufSize) % dBufSize;
                float delayed = delayBuffer.getSample(ch, read);
                float dry = mix.getSample(ch, s);
                delayBuffer.setSample(ch, delayWrite, dry + delayed * dFb);
                mix.setSample(ch, s, dry*(1.0f - dMix) + delayed*dMix);
            }
            delayWrite = (delayWrite + 1) % dBufSize;
        }
    }

    if (reverbOn) {
        juce::Reverb::Parameters rp;
        rp.roomSize = revSize; rp.damping = revDamp;
        rp.wetLevel = revMix; rp.dryLevel = 1.0f - revMix * 0.5f;
        rp.width = 1.0f;
        reverb.setParameters(rp);
        reverb.processStereo(mix.getWritePointer(0), mix.getWritePointer(1), N);
    }

    for (int s=0; s<N; ++s) {
        float l = mix.getSample(0, s), r = mix.getSample(1, s);
        float mid = (l + r) * 0.5f, side = (l - r) * 0.5f * width;
        l = mid + side; r = mid - side;
        if (masterDrive > 0.001f) {
            float md = 1.0f + masterDrive * 5.0f;
            l = std::tanh(l * md); r = std::tanh(r * md);
        }
        mix.setSample(0, s, l); mix.setSample(1, s, r);
    }

    for (int ch=0; ch<2; ++ch)
        buffer.addFrom(ch, 0, mix, ch, 0, N, volume);
}

juce::AudioProcessorEditor* HarmonyOfFlowersProcessor::createEditor()
{
    return new HarmonyOfFlowersEditor (*this);
}

void HarmonyOfFlowersProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    apvts.state.setProperty ("currentPresetIndex", currentPreset, nullptr);
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void HarmonyOfFlowersProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName (apvts.state.getType()))
    {
        auto tree = juce::ValueTree::fromXml (*xmlState);
        apvts.replaceState (tree);
        currentPreset = (int) tree.getProperty ("currentPresetIndex", 0);
    }
}

void HarmonyOfFlowersProcessor::setCurrentProgram(int index)
{
    currentPreset = index;
    if (auto* p = apvts.getParameter("currentPreset"))
        p->setValueNotifyingHost(p->convertTo0to1((float)index));

    auto setP = [&](const char* id, float v){
        if (auto* p = apvts.getParameter(id)) p->setValueNotifyingHost(p->convertTo0to1(v));
    };
    auto setB = [&](const char* id, bool v){
        if (auto* p = apvts.getParameter(id)) p->setValueNotifyingHost(v ? 1.0f : 0.0f);
    };

    setP("osc1wave",1); setP("osc1lvl",0.6f);
    setP("osc2wave",2); setP("osc2lvl",0.4f); setP("osc2det",0);
    setP("osc3wave",4); setP("osc3lvl",0.3f); setP("osc3det",7);
    setP("sublvl",0.5f); setP("fmamt",0); setP("ringamt",0);
    setP("unison",1); setP("unisondet",0.2f);
    setP("cutoff",1200); setP("resonance",0.7f); setP("filtertype",0);
    setP("attack",0.01f); setP("decay",0.3f); setP("sustain",0.7f); setP("release",0.5f);
    setP("lforate",2); setP("lfodepth",0); setP("lfotarget",0); setP("lfoshape",0);
    setP("drive",0.2f); setP("driveType",0);
    setP("bits",16); setP("downsample",1); setP("bitmix",0);
    setP("delayTime",0.35f); setP("delayFb",0.4f); setP("delayMix",0.2f);
    setP("revSize",0.8f); setP("revDamp",0.4f); setP("revMix",0.4f);
    setP("velSens",0.8f); setP("masterDrive",0.0f);
    setP("width",1.0f); setP("octave",0);
    setB("subOn",true); setB("fmOn",true); setB("ringOn",true);
    setB("unisonOn",true); setB("distOn",true); setB("bitOn",true);
    setB("delayOn",true); setB("reverbOn",true);

    switch(index) {
        case 0: setP("osc1wave",0); setP("osc1lvl",0.5f); setP("osc2wave",3); setP("osc2lvl",0.6f); setP("osc3wave",4); setP("osc3lvl",0.3f); setP("cutoff",1800); setP("revMix",0.6f); setP("attack",0.5f); setP("release",1.5f); break;
        case 1: setP("osc1wave",1); setP("osc1lvl",0.8f); setP("osc2wave",2); setP("osc2lvl",0.5f); setP("osc2det",7); setP("osc3wave",4); setP("osc3lvl",0.6f); setP("cutoff",4500); setP("resonance",0.9f); setP("drive",0.8f); setP("revMix",0.3f); setP("attack",0.01f); setP("release",0.6f); break;
        case 2: setP("osc1wave",0); setP("osc1lvl",0.4f); setP("osc2wave",4); setP("osc2lvl",0.5f); setP("sublvl",0.9f); setP("cutoff",400); setP("resonance",0.8f); setP("revSize",0.95f); setP("revMix",0.7f); setP("attack",1.5f); setP("release",3.0f); break;
        case 3: setP("osc1wave",2); setP("osc1lvl",0.6f); setP("osc2wave",4); setP("osc2lvl",0.5f); setP("osc2det",-7); setP("osc3wave",0); setP("osc3lvl",0.4f); setP("cutoff",900); setP("resonance",0.85f); setP("lforate",0.3f); setP("lfodepth",0.6f); setP("lfotarget",0); setP("revMix",0.6f); break;
        case 4: setP("osc1wave",1); setP("osc1lvl",0.4f); setP("osc2wave",1); setP("osc2lvl",0.4f); setP("osc3wave",1); setP("osc3lvl",0.4f); setP("unison",7); setP("unisondet",0.5f); setP("cutoff",2000); setP("revMix",0.7f); setP("attack",0.8f); setP("release",2.0f); break;
        case 5: setP("osc1wave",3); setP("osc1lvl",0.7f); setP("osc2wave",3); setP("osc2lvl",0.5f); setP("bitmix",0.8f); setP("bits",4); setP("downsample",8); setP("cutoff",1500); setP("drive",0.6f); break;
        case 6: setP("osc1wave",2); setP("osc1lvl",0.7f); setP("cutoff",800); setP("resonance",0.9f); setP("lforate",6.0f); setP("lfodepth",0.5f); setP("lfotarget",1); setP("drive",0.5f); break;
        case 7: setP("osc1wave",4); setP("osc1lvl",0.7f); setP("osc2wave",4); setP("osc2lvl",0.4f); setP("osc2det",13); setP("fmamt",0.6f); setP("ringamt",0.4f); setP("cutoff",3500); setP("resonance",0.95f); setP("drive",0.7f); setP("driveType",1); break;
        case 8: setP("osc1wave",0); setP("osc1lvl",0.5f); setP("sublvl",1.0f); setP("cutoff",200); setP("resonance",0.6f); setP("lforate",1.2f); setP("lfodepth",0.8f); setP("lfotarget",2); setP("attack",0.05f); setP("release",0.3f); break;
        case 9: setP("osc1wave",0); setP("osc1lvl",0.4f); setP("osc2wave",4); setP("osc2lvl",0.3f); setP("unison",5); setP("unisondet",0.8f); setP("cutoff",1600); setP("resonance",0.5f); setP("revSize",0.98f); setP("revMix",0.85f); setP("attack",1.0f); setP("release",3.5f); break;
        case 10: setP("osc1wave",4); setP("osc1lvl",0.6f); setP("osc2wave",0); setP("osc2lvl",0.3f); setP("osc2det",7); setP("fmamt",0.35f); setP("cutoff",2500); setP("resonance",0.7f); setP("attack",0.001f); setP("decay",1.5f); setP("sustain",0.1f); setP("release",2.5f); setP("revSize",0.9f); setP("revMix",0.7f); break;
        case 11: setP("osc1wave",4); setP("osc1lvl",0.5f); setP("osc2wave",0); setP("osc2lvl",0.3f); setP("osc2det",12); setP("osc3wave",4); setP("osc3lvl",0.3f); setP("osc3det",19); setP("fmamt",0.25f); setP("ringamt",0.3f); setP("cutoff",1800); setP("resonance",0.6f); setP("attack",0.001f); setP("decay",2.0f); setP("sustain",0.15f); setP("release",3.0f); setP("revSize",0.95f); setP("revMix",0.8f); break;
        case 12: setP("osc1wave",4); setP("osc1lvl",0.45f); setP("osc2wave",0); setP("osc2lvl",0.35f); setP("osc2det",-12); setP("sublvl",0.6f); setP("fmamt",0.4f); setP("cutoff",900); setP("resonance",0.75f); setP("attack",0.002f); setP("decay",2.5f); setP("sustain",0.2f); setP("release",3.5f); setP("revSize",0.95f); setP("revMix",0.85f); break;
        case 13: setP("osc1wave",1); setP("osc1lvl",0.55f); setP("osc2wave",2); setP("osc2lvl",0.4f); setP("osc2det",12); setP("osc3wave",1); setP("osc3lvl",0.25f); setP("osc3det",-5); setP("unison",3); setP("unisondet",0.4f); setP("cutoff",2200); setP("resonance",0.7f); setP("drive",0.3f); setP("attack",0.005f); setP("release",0.4f); setP("revMix",0.35f); break;
        case 14: setP("osc1wave",1); setP("osc1lvl",0.6f); setP("osc2wave",4); setP("osc2lvl",0.4f); setP("osc2det",-7); setP("fmamt",0.35f); setP("ringamt",0.25f); setP("cutoff",700); setP("resonance",0.85f); setP("drive",0.6f); setP("attack",0.01f); setP("release",0.8f); setP("delayMix",0.35f); setP("delayFb",0.5f); break;
        case 15: setP("osc1wave",0); setP("osc1lvl",0.5f); setP("osc2wave",1); setP("osc2lvl",0.3f); setP("osc2det",7); setP("unison",5); setP("unisondet",0.5f); setP("cutoff",1500); setP("resonance",0.6f); setP("lforate",5.0f); setP("lfodepth",0.25f); setP("lfotarget",0); setP("attack",0.02f); setP("release",0.6f); setP("revMix",0.6f); break;
        case 16: setP("osc1wave",2); setP("osc1lvl",0.4f); setP("osc2wave",1); setP("osc2lvl",0.35f); setP("osc2det",12); setP("osc3wave",2); setP("osc3lvl",0.35f); setP("osc3det",19); setP("sublvl",0.7f); setP("cutoff",1600); setP("resonance",0.5f); setP("attack",0.05f); setP("release",1.2f); setP("revSize",0.9f); setP("revMix",0.6f); break;
        case 17: setP("osc1wave",1); setP("osc1lvl",0.3f); setP("osc2wave",3); setP("osc2lvl",0.25f); setP("osc3wave",4); setP("osc3lvl",0.25f); setP("unison",7); setP("unisondet",0.9f); setP("cutoff",1100); setP("resonance",0.75f); setP("attack",0.3f); setP("release",2.5f); setP("revSize",0.95f); setP("revMix",0.8f); break;
        case 18: setP("osc1wave",4); setP("osc1lvl",0.35f); setP("osc2wave",0); setP("osc2lvl",0.3f); setP("osc2det",-12); setP("sublvl",0.6f); setP("fmamt",0.3f); setP("cutoff",600); setP("resonance",0.7f); setP("attack",1.2f); setP("release",3.0f); setP("revSize",0.98f); setP("revMix",0.85f); setP("lforate",0.2f); setP("lfodepth",0.4f); setP("lfotarget",1); break;
        case 19: setP("osc1wave",4); setP("osc1lvl",0.5f); setP("osc2wave",4); setP("osc2lvl",0.3f); setP("osc2det",-12); setP("sublvl",0.8f); setP("fmamt",0.5f); setP("cutoff",500); setP("resonance",0.8f); setP("attack",0.001f); setP("decay",3.0f); setP("sustain",0.05f); setP("release",4.0f); setP("revSize",0.98f); setP("revMix",0.9f); break;
        case 20: setP("osc1wave",0); setP("osc1lvl",0.6f); setP("osc2wave",3); setP("osc2lvl",0.3f); setP("sublvl",1.0f); setP("cutoff",300); setP("resonance",0.9f); setP("attack",0.001f); setP("decay",0.15f); setP("sustain",0.0f); setP("release",0.2f); setP("drive",0.7f); break;
        case 21: default: break;
    }
}

const juce::String HarmonyOfFlowersProcessor::getProgramName(int index)
{
    static const char* names[] = {
        "Whispers","Scream","Abyss","Ritual","Demon Choir","Static Fear",
        "Pulse","Metal Screech","Heartbeat","Ghost","Bells of Death",
        "Dark Bells 1","Dark Bells 2","Gothic Lead","Doom Lead","Requiem Lead",
        "Cathedral Organ","Choir of Bones","Nightmare Pad","Funeral Bell",
        "Ritual Drum","Init"
    };
    return names[juce::jlimit(0,21,index)];
}

// ================= EDITOR METHODS =================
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

// ================= ENTRY POINT (в том же файле — линкер точно найдёт) =================
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new HarmonyOfFlowersProcessor();
}
