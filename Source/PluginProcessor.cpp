#pragma once
#include <JuceHeader.h>

class DarkKnob : public juce::Slider
{
public:
    DarkKnob()
    {
        setSliderStyle(RotaryHorizontalVerticalDrag);
        setTextBoxStyle(NoTextBox, false, 0, 0);
    }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        auto radius = juce::jmin(bounds.getWidth(), bounds.getHeight()) / 2.0f;

        // фон крутилки
        g.setColour(juce::Colour::fromRGB(20, 20, 22));
        g.fillEllipse(bounds);

        // красная индикация
        float angle = juce::jmap<float>(getValue(), getRange().getStart(), getRange().getEnd(),
                                        -juce::MathConstants<float>::pi * 0.75f,
                                         juce::MathConstants<float>::pi * 0.75f);

        juce::Point<float> center(bounds.getCentreX(), bounds.getCentreY());
        juce::Point<float> indicator(center.x + radius * 0.7f * std::cos(angle),
                                     center.y + radius * 0.7f * std::sin(angle));

        g.setColour(juce::Colour::fromRGB(140, 30, 30)); // тусклый красный
        g.drawLine(center.x, center.y, indicator.x, indicator.y, 3.0f);
    }
};

class MurkCoreAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    MurkCoreAudioProcessorEditor (juce::AudioProcessor& p)
        : AudioProcessorEditor (&p)
    {
        addAndMakeVisible(knob1);
        addAndMakeVisible(knob2);
        addAndMakeVisible(knob3);

        setSize (500, 300);
    }

    void paint (juce::Graphics& g) override
    {
        // фон
        g.fillAll(juce::Colour::fromRGB(10, 10, 12));

        // текстура "пепла"
        g.setColour(juce::Colour::fromRGB(18, 18, 22));
        for (int i = 0; i < getWidth(); i += 4)
            g.drawVerticalLine(i, 0.0f, (float)getHeight());

        // тусклые красные индикаторы
        g.setColour(juce::Colour::fromRGB(120, 20, 20));
        g.fillEllipse(20, 20, 8, 8);
        g.fillEllipse(getWidth() - 30, 20, 8, 8);

        // заголовок
        g.setColour(juce::Colours::lightgrey);
        g.setFont(28.0f);
        g.drawText("MURKCORE SYNTH", 0, 10, getWidth(), 40, juce::Justification::centred);
    }

    void resized() override
    {
        knob1.setBounds(50, 120, 100, 100);
        knob2.setBounds(200, 120, 100, 100);
        knob3.setBounds(350, 120, 100, 100);
    }

private:
    DarkKnob knob1, knob2, knob3;
};
