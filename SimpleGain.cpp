#include "DistrhoPlugin.hpp"

START_NAMESPACE_DISTRHO

// -----------------------------------------------------------------------

class GainPlugin : public Plugin
{
public:
    GainPlugin()
        : Plugin(kParameterCount, 0, 0), // parameters, programs, states
          fGain(1.0f)
    {
    }

protected:
    // -------------------------------------------------------------------
    // Information

    const char* getLabel() const override
    {
        return "SimpleGain";
    }

    const char* getDescription() const override
    {
        return "A simple audio gain plugin";
    }

    const char* getMaker() const override
    {
        return "Your Name";
    }

    const char* getHomePage() const override
    {
        return "https://github.com/yourusername/simplegain";
    }

    const char* getLicense() const override
    {
        return "ISC";
    }

    uint32_t getVersion() const override
    {
        return d_version(1, 0, 0);
    }

    int64_t getUniqueId() const override
    {
        return d_cconst('S', 'G', 'n', '1');
    }

    // -------------------------------------------------------------------
    // Init

    void initParameter(uint32_t index, Parameter& parameter) override
    {
        switch (index)
        {
        case kParameterGain:
            parameter.hints      = kParameterIsAutomatable | kParameterIsLogarithmic;
            parameter.name       = "Gain";
            parameter.symbol     = "gain";
            parameter.unit       = "dB";
            parameter.ranges.def = 0.0f;
            parameter.ranges.min = -60.0f;
            parameter.ranges.max = 20.0f;
            break;
        }
    }

    // -------------------------------------------------------------------
    // Internal data

    float getParameterValue(uint32_t index) const override
    {
        switch (index)
        {
        case kParameterGain:
            return gainToDb(fGain);
        default:
            return 0.0f;
        }
    }

    void setParameterValue(uint32_t index, float value) override
    {
        switch (index)
        {
        case kParameterGain:
            fGain = dbToGain(value);
            break;
        }
    }

    // -------------------------------------------------------------------
    // Audio processing

    void run(const float** inputs, float** outputs, uint32_t frames) override
    {
        const float* const inL  = inputs[0];
        const float* const inR  = inputs[1];
        float* const       outL = outputs[0];
        float* const       outR = outputs[1];

        for (uint32_t i = 0; i < frames; ++i)
        {
            outL[i] = inL[i] * fGain;
            outR[i] = inR[i] * fGain;
        }
    }

    // -------------------------------------------------------------------

private:
    enum Parameters
    {
        kParameterGain = 0,
        kParameterCount
    };

    float fGain;

    // Helper functions for dB conversion
    float dbToGain(float db) const
    {
        return std::pow(10.0f, db / 20.0f);
    }

    float gainToDb(float gain) const
    {
        return 20.0f * std::log10(gain);
    }

    DISTRHO_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(GainPlugin)
};

// -----------------------------------------------------------------------

Plugin* createPlugin()
{
    return new GainPlugin();
}

// -----------------------------------------------------------------------

END_NAMESPACE_DISTRHO