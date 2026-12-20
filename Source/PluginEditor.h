#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class HarmonyOfFlowersEditor : public juce::AudioProcessorEditor,
                               private juce::Timer
{
public:
    HarmonyOfFlowersEditor (HarmonyOfFlowersProcessor&);
    ~HarmonyOfFlowersEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    HarmonyOfFlowersProcessor& proc;

    struct S {
        juce::Slider slider;
        juce::Label label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> att;
    };
    struct C {
        juce::ComboBox combo;
        juce::Label label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> att;
    };
    struct T {
        juce::ToggleButton button;
        std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> att;
    };
    struct Drop {
        float x = 0.0f;
        float y = 0.0f;
        float speed = 0.0f;
        float len = 0.0f;
        float size = 0.0f;
    };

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

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HarmonyOfFlowersEditor)
};
