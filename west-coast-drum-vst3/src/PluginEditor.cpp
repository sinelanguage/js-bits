#include "PluginEditor.h"

#include <cmath>

ArturiaInspiredLookAndFeel::ArturiaInspiredLookAndFeel()
{
    setColour (juce::Label::textColourId, juce::Colour::fromRGB (232, 235, 239));
    setColour (juce::Slider::textBoxTextColourId, juce::Colour::fromRGB (232, 235, 239));
    setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour::fromRGB (25, 28, 33));
    setColour (juce::Slider::textBoxOutlineColourId, juce::Colour::fromRGB (64, 71, 82));
}

void ArturiaInspiredLookAndFeel::drawRotarySlider (juce::Graphics& g,
                                                    int x,
                                                    int y,
                                                    int width,
                                                    int height,
                                                    float sliderPosProportional,
                                                    float rotaryStartAngle,
                                                    float rotaryEndAngle,
                                                    juce::Slider&)
{
    const auto bounds = juce::Rectangle<float> (static_cast<float> (x),
                                                static_cast<float> (y),
                                                static_cast<float> (width),
                                                static_cast<float> (height))
                            .reduced (8.0f);

    const auto diameter = juce::jmin (bounds.getWidth(), bounds.getHeight());
    const auto radius = diameter * 0.5f;
    const auto centre = bounds.getCentre();
    const auto knobBounds = juce::Rectangle<float> (diameter, diameter).withCentre (centre);

    g.setColour (juce::Colours::black.withAlpha (0.45f));
    g.fillEllipse (knobBounds.translated (0.0f, 2.8f).expanded (1.5f, 1.5f));

    juce::ColourGradient bodyGradient (juce::Colour::fromRGB (95, 102, 110),
                                       centre.x,
                                       knobBounds.getY(),
                                       juce::Colour::fromRGB (38, 43, 50),
                                       centre.x,
                                       knobBounds.getBottom(),
                                       false);
    bodyGradient.addColour (0.35, juce::Colour::fromRGB (70, 76, 84));
    g.setGradientFill (bodyGradient);
    g.fillEllipse (knobBounds);

    g.setColour (juce::Colour::fromRGB (150, 158, 168).withAlpha (0.45f));
    g.drawEllipse (knobBounds.reduced (0.8f), 1.1f);

    const auto innerBounds = knobBounds.reduced (radius * 0.18f);
    juce::ColourGradient innerGradient (juce::Colour::fromRGB (28, 33, 38),
                                        centre.x,
                                        innerBounds.getY(),
                                        juce::Colour::fromRGB (18, 21, 25),
                                        centre.x,
                                        innerBounds.getBottom(),
                                        false);
    g.setGradientFill (innerGradient);
    g.fillEllipse (innerBounds);

    const auto angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);
    juce::Path marker;
    marker.addRoundedRectangle (-1.75f, -radius * 0.78f, 3.5f, radius * 0.42f, 1.4f);

    g.setColour (juce::Colour::fromRGB (255, 192, 101));
    g.fillPath (marker, juce::AffineTransform::rotation (angle).translated (centre.x, centre.y));

    juce::Path arc;
    arc.addCentredArc (centre.x,
                       centre.y,
                       radius * 0.95f,
                       radius * 0.95f,
                       0.0f,
                       rotaryStartAngle + 0.03f,
                       angle,
                       true);

    g.setColour (juce::Colour::fromRGB (255, 192, 101).withAlpha (0.55f));
    g.strokePath (arc, juce::PathStrokeType (2.1f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
}

void ArturiaInspiredLookAndFeel::drawLabel (juce::Graphics& g, juce::Label& label)
{
    auto area = label.getLocalBounds().toFloat();

    juce::ColourGradient labelGradient (juce::Colour::fromRGB (34, 38, 44),
                                        area.getCentreX(),
                                        area.getY(),
                                        juce::Colour::fromRGB (20, 23, 27),
                                        area.getCentreX(),
                                        area.getBottom(),
                                        false);
    g.setGradientFill (labelGradient);
    g.fillRoundedRectangle (area.reduced (1.0f, 0.5f), 4.0f);

    g.setColour (juce::Colour::fromRGB (73, 80, 90));
    g.drawRoundedRectangle (area.reduced (1.0f, 0.5f), 4.0f, 1.0f);

    g.setColour (juce::Colour::fromRGB (228, 231, 236));
    g.setFont (juce::Font (12.0f, juce::Font::bold));
    g.drawFittedText (label.getText(), label.getLocalBounds(), juce::Justification::centred, 1);
}

WestCoastDrumMachineAudioProcessorEditor::WestCoastDrumMachineAudioProcessorEditor (WestCoastDrumMachineAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setSize (980, 560);
    setOpaque (true);

    const std::array<juce::String, 11> parameterIds {
        "decay", "punch", "click", "noise", "fold", "timbre", "lpgTone", "body", "drive", "stereo", "tune"
    };

    const std::array<juce::String, 11> titles {
        "DECAY", "PUNCH", "CLICK", "NOISE", "FOLD", "TIMBRE", "LPG TONE", "BODY MIX", "DRIVE", "STEREO", "TUNE"
    };

    for (std::size_t i = 0; i < knobs.size(); ++i)
        configureKnob (knobs[i], titles[i], parameterIds[i]);

    noiseOverlay = createNoiseOverlay (getWidth(), getHeight());
}

WestCoastDrumMachineAudioProcessorEditor::~WestCoastDrumMachineAudioProcessorEditor()
{
    for (auto& knob : knobs)
        knob.slider.setLookAndFeel (nullptr);
}

void WestCoastDrumMachineAudioProcessorEditor::paint (juce::Graphics& g)
{
    juce::ColourGradient backgroundGradient (juce::Colour::fromRGB (15, 17, 21),
                                             0.0f,
                                             0.0f,
                                             juce::Colour::fromRGB (25, 28, 33),
                                             0.0f,
                                             static_cast<float> (getHeight()),
                                             false);
    backgroundGradient.addColour (0.35, juce::Colour::fromRGB (31, 35, 42));
    g.setGradientFill (backgroundGradient);
    g.fillAll();

    if (noiseOverlay.isValid())
        g.drawImageAt (noiseOverlay, 0, 0);

    const auto panelBounds = getLocalBounds().reduced (16).toFloat();
    juce::DropShadow (juce::Colours::black.withAlpha (0.65f), 24, { 0, 9 }).drawForRoundedRectangle (g, panelBounds, 22.0f);

    juce::ColourGradient panelGradient (juce::Colour::fromRGB (42, 47, 54),
                                        panelBounds.getX(),
                                        panelBounds.getY(),
                                        juce::Colour::fromRGB (24, 27, 32),
                                        panelBounds.getX(),
                                        panelBounds.getBottom(),
                                        false);
    panelGradient.addColour (0.52, juce::Colour::fromRGB (30, 34, 39));
    g.setGradientFill (panelGradient);
    g.fillRoundedRectangle (panelBounds, 22.0f);

    g.setColour (juce::Colour::fromRGB (82, 90, 101).withAlpha (0.65f));
    g.drawRoundedRectangle (panelBounds.reduced (1.0f), 22.0f, 1.4f);

    for (int x = 0; x < getWidth(); x += 5)
    {
        const auto alpha = (x % 10 == 0) ? 0.06f : 0.03f;
        g.setColour (juce::Colours::white.withAlpha (alpha));
        g.drawVerticalLine (x, 16.0f, static_cast<float> (getHeight() - 16));
    }

    auto titleArea = getLocalBounds().reduced (36, 24).removeFromTop (56);
    g.setColour (juce::Colour::fromRGB (255, 194, 110));
    g.setFont (juce::Font (28.0f, juce::Font::bold));
    g.drawText ("WEST COAST DRUM MACHINE", titleArea, juce::Justification::centredLeft, true);

    g.setColour (juce::Colour::fromRGB (206, 212, 220).withAlpha (0.82f));
    g.setFont (juce::Font (13.0f, juce::Font::plain));
    g.drawText ("Percussive VST3 synth with wavefolding + low-pass gate", titleArea.removeFromBottom (20), juce::Justification::centredLeft, true);

    auto sectionArea = getLocalBounds().reduced (42, 92);
    auto topSection = sectionArea.removeFromTop (sectionArea.getHeight() / 2).removeFromTop (24);
    sectionArea.removeFromTop (14);
    auto bottomSection = sectionArea.removeFromTop (24);

    g.setColour (juce::Colour::fromRGB (255, 194, 110).withAlpha (0.9f));
    g.setFont (juce::Font (14.0f, juce::Font::bold));
    g.drawText ("EXCITER / TIMBRE", topSection.removeFromLeft (topSection.getWidth() * 3 / 5), juce::Justification::centredLeft, true);
    g.drawText ("MIX / OUTPUT", bottomSection.removeFromLeft (bottomSection.getWidth() / 2), juce::Justification::centredLeft, true);
}

void WestCoastDrumMachineAudioProcessorEditor::resized()
{
    if (noiseOverlay.getWidth() != getWidth() || noiseOverlay.getHeight() != getHeight())
        noiseOverlay = createNoiseOverlay (getWidth(), getHeight());

    auto content = getLocalBounds().reduced (34, 96);
    auto topRow = content.removeFromTop ((content.getHeight() - 16) / 2);
    content.removeFromTop (16);
    auto bottomRow = content;

    layoutKnobRow (topRow, 0, 6);
    layoutKnobRow (bottomRow, 6, 5);
}

void WestCoastDrumMachineAudioProcessorEditor::configureKnob (Knob& knob,
                                                              const juce::String& title,
                                                              const juce::String& parameterId)
{
    knob.slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    knob.slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 72, 20);
    knob.slider.setTextValueSuffix (parameterId == "tune" ? " st" : "");
    knob.slider.setLookAndFeel (&lookAndFeel);
    knob.slider.setWantsKeyboardFocus (false);
    knob.slider.setMouseDragSensitivity (220);
    addAndMakeVisible (knob.slider);

    knob.label.setText (title, juce::dontSendNotification);
    knob.label.setJustificationType (juce::Justification::centred);
    knob.label.setInterceptsMouseClicks (false, false);
    addAndMakeVisible (knob.label);

    knob.attachment = std::make_unique<SliderAttachment> (audioProcessor.apvts, parameterId, knob.slider);
}

void WestCoastDrumMachineAudioProcessorEditor::layoutKnobRow (juce::Rectangle<int> rowBounds, int startIndex, int count)
{
    const auto itemWidth = rowBounds.getWidth() / count;

    for (int i = 0; i < count; ++i)
    {
        const auto index = startIndex + i;
        auto slot = juce::Rectangle<int> (rowBounds.getX() + i * itemWidth,
                                          rowBounds.getY(),
                                          i == count - 1 ? rowBounds.getRight() - (rowBounds.getX() + i * itemWidth) : itemWidth,
                                          rowBounds.getHeight())
                        .reduced (6, 2);

        auto labelArea = slot.removeFromTop (24);
        knobs[static_cast<std::size_t> (index)].label.setBounds (labelArea.reduced (2, 0));
        knobs[static_cast<std::size_t> (index)].slider.setBounds (slot.reduced (0, 2));
    }
}

juce::Image WestCoastDrumMachineAudioProcessorEditor::createNoiseOverlay (int width, int height) const
{
    juce::Image noiseImage (juce::Image::ARGB, width, height, true);
    juce::Random random (0x50484F54);

    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            const auto grain = static_cast<float> (random.nextInt (100)) / 100.0f;
            const auto alpha = grain > 0.86f ? 0.055f : (grain < 0.14f ? 0.04f : 0.0f);
            if (alpha <= 0.0f)
                continue;

            const auto colour = grain > 0.5f ? juce::Colours::white : juce::Colours::black;
            noiseImage.setPixelAt (x, y, colour.withAlpha (alpha));
        }
    }

    juce::Graphics g (noiseImage);
    for (int y = 18; y < height; y += 18)
    {
        g.setColour (juce::Colours::black.withAlpha (0.06f));
        g.drawHorizontalLine (y, 0.0f, static_cast<float> (width));
    }

    return noiseImage;
}
