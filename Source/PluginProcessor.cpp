#include "PluginProcessor.h"
#include "PluginEditor.h"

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
        p.push_back(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{id,1}, name, juce::NormalisableRange<float>(min,max), def));
    };
    auto addB = [&](const char* id, const char* name, bool def){
        p.push_back(std::make_unique<juce::AudioParameterBool>(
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
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void HarmonyOfFlowersProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    if (xmlState && xmlState->hasTagName(apvts.state.getType()))
        apvts.replaceState(juce::ValueTree::fromXml(*xmlState));
}

void HarmonyOfFlowersProcessor::setCurrentProgram(int index)
{
    currentPreset = index;
    auto setP = [&](const char* id, float v){
        if (auto* p = apvts.getParameter(id)) p->setValueNotifyingHost(p->convertTo0to1(v));
    };
    auto setB = [&](const char* id, bool v){
        if (auto* p = apvts.getParameter(id)) p->setValueNotifyingHost(v ? 1.0f : 0.0f);
    };

    // Сброс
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
        case 0: // Whispers
            setP("osc1wave",0); setP("osc1lvl",0.5f);
            setP("osc2wave",3); setP("osc2lvl",0.6f);
            setP("osc3wave",4); setP("osc3lvl",0.3f);
            setP("cutoff",1800); setP("revMix",0.6f);
            setP("attack",0.5f); setP("release",1.5f);
            break;
        case 1: // Scream
            setP("osc1wave",1); setP("osc1lvl",0.8f);
            setP("osc2wave",2); setP("osc2lvl",0.5f); setP("osc2det",7);
            setP("osc3wave",4); setP("osc3lvl",0.6f);
            setP("cutoff",4500); setP("resonance",0.9f);
            setP("drive",0.8f); setP("revMix",0.3f);
            setP("attack",0.01f); setP("release",0.6f);
            break;
        case 2: // Abyss
            setP("osc1wave",0); setP("osc1lvl",0.4f);
            setP("osc2wave",4); setP("osc2lvl",0.5f);
            setP("sublvl",0.9f);
            setP("cutoff",400); setP("resonance",0.8f);
            setP("revSize",0.95f); setP("revMix",0.7f);
            setP("attack",1.5f); setP("release",3.0f);
            break;
        case 3: // Ritual
            setP("osc1wave",2); setP("osc1lvl",0.6f);
            setP("osc2wave",4); setP("osc2lvl",0.5f); setP("osc2det",-7);
            setP("osc3wave",0); setP("osc3lvl",0.4f);
            setP("cutoff",900); setP("resonance",0.85f);
            setP("lforate",0.3f); setP("lfodepth",0.6f); setP("lfotarget",0);
            setP("revMix",0.6f);
            break;
        case 4: // Demon Choir
            setP("osc1wave",1); setP("osc1lvl",0.4f);
            setP("osc2wave",1); setP("osc2lvl",0.4f);
            setP("osc3wave",1); setP("osc3lvl",0.4f);
            setP("unison",7); setP("unisondet",0.5f);
            setP("cutoff",2000); setP("revMix",0.7f);
            setP("attack",0.8f); setP("release",2.0f);
            break;
        case 5: // Static Fear
            setP("osc1wave",3); setP("osc1lvl",0.7f);
            setP("osc2wave",3); setP("osc2lvl",0.5f);
            setP("bitmix",0.8f); setP("bits",4); setP("downsample",8);
            setP("cutoff",1500); setP("drive",0.6f);
            break;
        case 6: // Pulse
            setP("osc1wave",2); setP("osc1lvl",0.7f);
            setP("cutoff",800); setP("resonance",0.9f);
            setP("lforate",6.0f); setP("lfodepth",0.5f); setP("lfotarget",1);
            setP("drive",0.5f);
            break;
        case 7: // Metal Screech
            setP("osc1wave",4); setP("osc1lvl",0.7f);
            setP("osc2wave",4); setP("osc2lvl",0.4f); setP("osc2det",13);
            setP("fmamt",0.6f); setP("ringamt",0.4f);
            setP("cutoff",3500); setP("resonance",0.95f);
            setP("drive",0.7f); setP("driveType",1);
            break;
        case 8: // Heartbeat
            setP("osc1wave",0); setP("osc1lvl",0.5f);
            setP("sublvl",1.0f);
            setP("cutoff",200); setP("resonance",0.6f);
            setP("lforate",1.2f); setP("lfodepth",0.8f); setP("lfotarget",2);
            setP("attack",0.05f); setP("release",0.3f);
            break;
        case 9: // Ghost
            setP("osc1wave",0); setP("osc1lvl",0.4f);
            setP("osc2wave",4); setP("osc2lvl",0.3f);
            setP("unison",5); setP("unisondet",0.8f);
            setP("cutoff",1600); setP("resonance",0.5f);
            setP("revSize",0.98f); setP("revMix",0.85f);
            setP("attack",1.0f); setP("release",3.5f);
            break;
        case 10: // Bells of Death
            setP("osc1wave",4); setP("osc1lvl",0.6f);
            setP("osc2wave",0); setP("osc2lvl",0.3f); setP("osc2det",7);
            setP("fmamt",0.35f);
            setP("cutoff",2500); setP("resonance",0.7f);
            setP("attack",0.001f); setP("decay",1.5f); setP("sustain",0.1f); setP("release",2.5f);
            setP("revSize",0.9f); setP("revMix",0.7f);
            break;

        // ---- НОВЫЕ ПРЕСЕТЫ ----

        case 11: // Dark Bells 1
            setP("osc1wave",4); setP("osc1lvl",0.5f);
            setP("osc2wave",0); setP("osc2lvl",0.3f); setP("osc2det",12);
            setP("osc3wave",4); setP("osc3lvl",0.3f); setP("osc3det",19);
            setP("fmamt",0.25f); setP("ringamt",0.3f);
            setP("cutoff",1800); setP("resonance",0.6f);
            setP("attack",0.001f); setP("decay",2.0f); setP("sustain",0.15f); setP("release",3.0f);
            setP("revSize",0.95f); setP("revMix",0.8f);
            break;

        case 12: // Dark Bells 2 (низкий колокол)
            setP("osc1wave",4); setP("osc1lvl",0.45f);
            setP("osc2wave",0); setP("osc2lvl",0.35f); setP("osc2det",-12);
            setP("sublvl",0.6f);
            setP("fmamt",0.4f);
            setP("cutoff",900); setP("resonance",0.75f);
            setP("attack",0.002f); setP("decay",2.5f); setP("sustain",0.2f); setP("release",3.5f);
            setP("revSize",0.95f); setP("revMix",0.85f);
            break;

        case 13: // Gothic Lead
            setP("osc1wave",1); setP("osc1lvl",0.55f);
            setP("osc2wave",2); setP("osc2lvl",0.4f); setP("osc2det",12);
            setP("osc3wave",1); setP("osc3lvl",0.25f); setP("osc3det",-5);
            setP("unison",3); setP("unisondet",0.4f);
            setP("cutoff",2200); setP("resonance",0.7f);
            setP("drive",0.3f);
            setP("attack",0.005f); setP("release",0.4f);
            setP("revMix",0.35f);
            break;

        case 14: // Doom Lead
            setP("osc1wave",1); setP("osc1lvl",0.6f);
            setP("osc2wave",4); setP("osc2lvl",0.4f); setP("osc2det",-7);
            setP("fmamt",0.35f); setP("ringamt",0.25f);
            setP("cutoff",700); setP("resonance",0.85f);
            setP("drive",0.6f);
            setP("attack",0.01f); setP("release",0.8f);
            setP("delayMix",0.35f); setP("delayFb",0.5f);
            break;

        case 15: // Requiem Lead
            setP("osc1wave",0); setP("osc1lvl",0.5f);
            setP("osc2wave",1); setP("osc2lvl",0.3f); setP("osc2det",7);
            setP("unison",5); setP("unisondet",0.5f);
            setP("cutoff",1500); setP("resonance",0.6f);
            setP("lforate",5.0f); setP("lfodepth",0.25f); setP("lfotarget",0);
            setP("attack",0.02f); setP("release",0.6f);
            setP("revMix",0.6f);
            break;

        case 16: // Cathedral Organ
            setP("osc1wave",2); setP("osc1lvl",0.4f);
            setP("osc2wave",1); setP("osc2lvl",0.35f); setP("osc2det",12);
            setP("osc3wave",2); setP("osc3lvl",0.35f); setP("osc3det",19);
            setP("sublvl",0.7f);
            setP("cutoff",1600); setP("resonance",0.5f);
            setP("attack",0.05f); setP("release",1.2f);
            setP("revSize",0.9f); setP("revMix",0.6f);
            break;

        case 17: // Choir of Bones
            setP("osc1wave",1); setP("osc1lvl",0.3f);
            setP("osc2wave",3); setP("osc2lvl",0.25f);
            setP("osc3wave",4); setP("osc3lvl",0.25f);
            setP("unison",7); setP("unisondet",0.9f);
            setP("cutoff",1100); setP("resonance",0.75f);
            setP("attack",0.3f); setP("release",2.5f);
            setP("revSize",0.95f); setP("revMix",0.8f);
            break;

        case 18: // Nightmare Pad
            setP("osc1wave",4); setP("osc1lvl",0.35f);
            setP("osc2wave",0); setP("osc2lvl",0.3f); setP("osc2det",-12);
            setP("sublvl",0.6f); setP("fmamt",0.3f);
            setP("cutoff",600); setP("resonance",0.7f);
            setP("attack",1.2f); setP("release",3.0f);
            setP("revSize",0.98f); setP("revMix",0.85f);
            setP("lforate",0.2f); setP("lfodepth",0.4f); setP("lfotarget",1);
            break;

        case 19: // Funeral Bell
            setP("osc1wave",4); setP("osc1lvl",0.5f);
            setP("osc2wave",4); setP("osc2lvl",0.3f); setP("osc2det",-12);
            setP("sublvl",0.8f); setP("fmamt",0.5f);
            setP("cutoff",500); setP("resonance",0.8f);
            setP("attack",0.001f); setP("decay",3.0f); setP("sustain",0.05f); setP("release",4.0f);
            setP("revSize",0.98f); setP("revMix",0.9f);
            break;

        case 20: // Ritual Drum
            setP("osc1wave",0); setP("osc1lvl",0.6f);
            setP("osc2wave",3); setP("osc2lvl",0.3f);
            setP("sublvl",1.0f);
            setP("cutoff",300); setP("resonance",0.9f);
            setP("attack",0.001f); setP("decay",0.15f); setP("sustain",0.0f); setP("release",0.2f);
            setP("drive",0.7f);
            break;

        case 21: // Init
        default: break;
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

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new HarmonyOfFlowersProcessor();
}
