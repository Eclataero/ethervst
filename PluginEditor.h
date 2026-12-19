#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
class ETHEREditor:public juce::AudioProcessorEditor
{
public:
 explicit ETHEREditor(ETHERAudioProcessor&);
 void paint(juce::Graphics&)override;void resized()override;
private:
 ETHERAudioProcessor& proc;
 using SA=juce::AudioProcessorValueTreeState::SliderAttachment;
 using CA=juce::AudioProcessorValueTreeState::ComboBoxAttachment;
 std::vector<std::unique_ptr<SA>> sliders;
 std::vector<std::unique_ptr<CA>> combos;
 juce::Slider level,cutoff,res,attack,decay,sustain,release,soul,detune,mix,sub,chorus,delay,arpGate;
 juce::ComboBox wave,arpRate,arpMode,key,scale,preset;
 juce::ToggleButton arp;
 juce::Label title,subTitle;
 void addSlider(juce::Slider&,const juce::String&,const juce::String&);
 void addCombo(juce::ComboBox&,const juce::String&,const juce::StringArray&,const juce::String&);
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ETHEREditor)
};
