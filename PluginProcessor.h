#pragma once
#include <JuceHeader.h>
#include <array>

class ETHERAudioProcessor : public juce::AudioProcessor
{
public:
    ETHERAudioProcessor();
    ~ETHERAudioProcessor() override = default;
    void prepareToPlay(double, int) override;
    void releaseResources() override {}
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "ETHER"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 4.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    juce::AudioProcessorValueTreeState parameters;
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    void loadFactoryPreset(int index);
    juce::StringArray getPresetNames() const;

private:
    struct Voice {
        bool active=false; int note=60; float velocity=0.0f;
        double phase1=0, phase2=0, phase3=0;
        juce::ADSR amp; juce::ADSR::Parameters env {0.015f,0.25f,0.72f,0.45f};
        juce::dsp::StateVariableTPTFilter<float> filter;
    };
    static constexpr int maxVoices=16;
    std::array<Voice,maxVoices> voices;
    double sr=44100.0;
    juce::dsp::Chorus<float> chorus;
    juce::dsp::DelayLine<float,juce::dsp::DelayLineInterpolationTypes::Linear> delay{192000};
    int arpHeld[16]{}; int arpHeldCount=0; int arpStep=0; int arpSamplesUntilStep=0;
    bool arpGateOn=false; int arpGateSamples=0; int arpCurrentNote=60; float arpVelocity=0.8f;
    int lastRoot=60;
    float renderVoice(Voice&,float,float,float,float,float,float,float,int);
    static float osc(double,int);
    void noteOn(int,float); void noteOff(int); void allNotesOff();
    int scaleNote(int degree,int root,int scale) const;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ETHERAudioProcessor)
};
