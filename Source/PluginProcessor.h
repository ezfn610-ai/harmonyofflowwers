#pragma once
#include <JuceHeader.h>

class HarmonyOfFlowersProcessor : public juce::AudioProcessor
{
public:
    HarmonyOfFlowersProcessor();
    ~HarmonyOfFlowersProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "HarmonyOfFlowers"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 4.0; }
    int getNumPrograms() override { return 22; }
    int getCurrentProgram() override { return currentPreset; }
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();

private:
    struct Voice {
        bool active = false;
        int midiNote = 60;
        float velocity = 1.0f;
        double phase1 = 0.0, phase2 = 0.0, phase3 = 0.0, phaseSub = 0.0, phaseFM = 0.0;
        double freq = 440.0;
        double lfoPhase = 0.0;
        juce::ADSR adsr;
    };

    static constexpr int NUM_VOICES = 8;
    Voice voices[NUM_VOICES];

    juce::dsp::StateVariableTPTFilter<float> filter;
    juce::Reverb reverb;
    juce::AudioBuffer<float> delayBuffer;
    int delayWrite = 0;

    double currentSampleRate = 44100.0;
    int currentPreset = 0;
    int dsCount = 0;
    float holdL = 0.0f, holdR = 0.0f;
};
