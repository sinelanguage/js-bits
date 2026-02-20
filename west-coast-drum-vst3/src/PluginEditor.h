#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include <array>

class ArturiaInspiredLookAndFeel final : public juce::LookAndFeel_V4
{
public:
    ArturiaInspiredLookAndFeel();

    void drawRotarySlider (juce::Graphics& g,
                           int x,
                           int y,
                           int width,
                           int height,
                           float sliderPosProportional,
                           float rotaryStartAngle,
                           float rotaryEndAngle,
                           juce::Slider& slider) override;

    void drawLabel (juce::Graphics& g, juce::Label& label) override;
};

class WestCoastDrumMachineAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit WestCoastDrumMachineAudioProcessorEditor (WestCoastDrumMachineAudioProcessor&);
    ~WestCoastDrumMachineAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;

    struct Knob
    {
        juce::Slider slider;
        juce::Label label;
        std::unique_ptr<SliderAttachment> attachment;
    };

    void configureKnob (Knob& knob, const juce::String& title, const juce::String& parameterId);
    void layoutKnobRow (juce::Rectangle<int> rowBounds, int startIndex, int count);
    juce::Image createNoiseOverlay (int width, int height) const;

    WestCoastDrumMachineAudioProcessor& audioProcessor;
    ArturiaInspiredLookAndFeel lookAndFeel;
    std::array<Knob, 11> knobs;
    juce::Image noiseOverlay;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (WestCoastDrumMachineAudioProcessorEditor)
};
