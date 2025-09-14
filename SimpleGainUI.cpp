#include "DistrhoUI.hpp"

START_NAMESPACE_DISTRHO

// -----------------------------------------------------------------------

class GainUI : public UI
{
public:
    GainUI()
        : UI(400, 300),
          fGainKnob(this, Image()),
          fGainValue(0.0f)
    {
        // Set initial size
        setGeometryConstraints(400, 300, true);
        
        // Initialize knob position and range
        fGainKnob.setAbsolutePos(150, 100);
        fGainKnob.setSize(100, 100);
        fGainKnob.setRange(-60.0f, 20.0f);
        fGainKnob.setValue(0.0f);
        fGainKnob.setDefault(0.0f);
        fGainKnob.setRotationAngle(270);
        fGainKnob.setCallback(this);
    }

protected:
    // -------------------------------------------------------------------
    // DSP Callbacks

    void parameterChanged(uint32_t index, float value) override
    {
        switch (index)
        {
        case 0: // kParameterGain
            fGainValue = value;
            fGainKnob.setValue(value);
            repaint();
            break;
        }
    }

    // -------------------------------------------------------------------
    // Widget Callbacks

    void imageKnobDragStarted(ImageKnob* knob) override
    {
        if (knob == &fGainKnob)
            editParameter(0, true);
    }

    void imageKnobDragFinished(ImageKnob* knob) override
    {
        if (knob == &fGainKnob)
            editParameter(0, false);
    }

    void imageKnobValueChanged(ImageKnob* knob, float value) override
    {
        if (knob == &fGainKnob)
        {
            fGainValue = value;
            setParameterValue(0, value);
        }
    }

    // -------------------------------------------------------------------
    // Drawing

    void onDisplay() override
    {
        const GraphicsContext& context(getGraphicsContext());
        
        // Clear background
        context.fillRect(Rectangle<uint>(0, 0, getWidth(), getHeight()));
        
        // Set font and color for text
        context.setColor(Color(1.0f, 1.0f, 1.0f, 1.0f)); // White text
        
        // Draw title
        context.drawText("Simple Gain", Rectangle<uint>(0, 30, getWidth(), 30), 
                        kTextAlignCenter, 24);
        
        // Draw parameter value
        char valueStr[32];
        std::snprintf(valueStr, sizeof(valueStr), "%.1f dB", fGainValue);
        context.drawText(valueStr, Rectangle<uint>(0, 220, getWidth(), 30), 
                        kTextAlignCenter, 16);
        
        // Draw parameter label
        context.drawText("Gain", Rectangle<uint>(0, 250, getWidth(), 20), 
                        kTextAlignCenter, 14);
    }

    // -------------------------------------------------------------------

private:
    ImageKnob fGainKnob;
    float     fGainValue;

    DISTRHO_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(GainUI)
};

// -----------------------------------------------------------------------

UI* createUI()
{
    return new GainUI();
}

// -----------------------------------------------------------------------

END_NAMESPACE_DISTRHO