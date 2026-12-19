#include "PluginEditor.h"
static juce::Colour C(juce::uint32 c){return juce::Colour(c);}
ETHEREditor::ETHEREditor(ETHERAudioProcessor& p):AudioProcessorEditor(&p),proc(p)
{
 setSize(1040,700);
 title.setText("ÉTHER",juce::dontSendNotification);title.setFont(juce::Font(juce::FontOptions(42,juce::Font::bold)));title.setColour(juce::Label::textColourId,C(0xfffaffff));addAndMakeVisible(title);
 subTitle.setText("ECLAT AERO  /  HYBRID SOUND ENVIRONMENT",juce::dontSendNotification);subTitle.setColour(juce::Label::textColourId,C(0xffeaffff));addAndMakeVisible(subTitle);
 auto setup=[this](juce::Slider& s,const juce::String& n,const juce::String& id){addSlider(s,n,id);};
 setup(level,"LEVEL","LEVEL");setup(cutoff,"FILTER","CUTOFF");setup(res,"RES","RES");setup(attack,"ATTACK","ATTACK");
 setup(decay,"DECAY","DECAY");setup(sustain,"SUSTAIN","SUSTAIN");setup(release,"RELEASE","RELEASE");setup(soul,"SOUL ENGINE","SOUL");
 setup(detune,"DETUNE","DETUNE");setup(mix,"OSC MIX","OSC_MIX");setup(sub,"SUB","SUB");setup(chorus,"CHORUS","CHORUS");
 setup(delay,"DELAY","DELAY");setup(arpGate,"GATE","ARP_GATE");
 addCombo(wave,"WAVE",{"Sine","Saw","Square","Triangle"},"WAVE");
 addCombo(arpRate,"RATE",{"1/4","1/8","1/8T","1/16","1/16T","1/32"},"ARP_RATE");
 addCombo(arpMode,"PATTERN",{"Up","Down","Up/Down","Random"},"ARP_MODE");
 addCombo(key,"KEY",{"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"},"KEY");
 addCombo(scale,"SCALE",{"Minor","Major","Dorian","Phrygian","Harmonic Minor","Minor Pentatonic"},"SCALE");
 addCombo(preset,"FACTORY SOUNDS",proc.getPresetNames(),"PRESET");
 preset.onChange=[this]{proc.loadFactoryPreset(preset.getSelectedItemIndex());};
 arp.setButtonText("ARP ON");arp.setColour(juce::ToggleButton::textColourId,C(0xff15516a));addAndMakeVisible(arp);
 arp.setClickingTogglesState(true);arp.setToggleState(false,juce::dontSendNotification);
 auto* ap=proc.parameters.getParameter("ARP");
 arp.onClick=[ap,this]{ap->setValueNotifyingHost(arp.getToggleState()?1.0f:0.0f);};
}
void ETHEREditor::addSlider(juce::Slider& s,const juce::String& n,const juce::String& id)
{
 s.setName(n);s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);s.setTextBoxStyle(juce::Slider::TextBoxBelow,false,66,17);
 s.setColour(juce::Slider::rotarySliderFillColourId,C(0xff20c8d8));s.setColour(juce::Slider::rotarySliderOutlineColourId,C(0x667fffff));
 s.setColour(juce::Slider::thumbColourId,C(0xffffffff));s.setColour(juce::Slider::textBoxTextColourId,C(0xff16485e));addAndMakeVisible(s);
 sliders.push_back(std::make_unique<SA>(proc.parameters,id,s));
}
void ETHEREditor::addCombo(juce::ComboBox& c,const juce::String& n,const juce::StringArray& items,const juce::String& id)
{
 c.setName(n);for(int i=0;i<items.size();++i)c.addItem(items[i],i+1);
 c.setColour(juce::ComboBox::backgroundColourId,C(0xbbf4ffff));c.setColour(juce::ComboBox::textColourId,C(0xff16485e));addAndMakeVisible(c);
 combos.push_back(std::make_unique<CA>(proc.parameters,id,c));
}
void ETHEREditor::paint(juce::Graphics& g)
{
 auto r=getLocalBounds().toFloat();juce::ColourGradient bg(C(0xffa5f4f4),0,0,C(0xff267fbd),getWidth(),getHeight(),false);g.setGradientFill(bg);g.fillAll();
 auto glass=[&](juce::Rectangle<float> b){g.setColour(C(0xaaffffff));g.fillRoundedRectangle(b,24);g.setColour(C(0xddffffff));g.drawRoundedRectangle(b,24,1.5f);g.setColour(C(0x2271d8e8));g.fillEllipse(b.getRight()-150,b.getY()-30,190,100);};
 glass({20,105,1000,570});g.setColour(C(0x33ffffff));g.fillEllipse(810,5,150,150);g.fillEllipse(850,35,65,65);
 g.setColour(C(0xffeaffff));g.setFont(juce::Font(juce::FontOptions(11,juce::Font::bold)));
 g.drawText("OSCILLATORS",42,118,180,18,juce::Justification::left);g.drawText("SOUL ENGINE",390,118,180,18,juce::Justification::centred);
 g.drawText("FILTER & ENVELOPE",690,118,250,18,juce::Justification::left);g.drawText("KEY-AWARE ARPEGGIATOR",42,430,300,18,juce::Justification::left);
}
void ETHEREditor::resized()
{
 title.setBounds(30,8,300,52);subTitle.setBounds(35,60,420,24);
 preset.setBounds(700,52,300,30);wave.setBounds(48,150,150,28);
 detune.setBounds(45,205,100,105);mix.setBounds(150,205,100,105);sub.setBounds(255,205,100,105);
 soul.setBounds(390,150,145,145);cutoff.setBounds(545,150,110,110);res.setBounds(545,260,110,100);
 level.setBounds(890,145,110,110);attack.setBounds(680,155,90,90);decay.setBounds(770,155,90,90);sustain.setBounds(680,255,90,90);release.setBounds(770,255,90,90);
 arp.setBounds(48,455,120,30);key.setBounds(180,455,90,28);scale.setBounds(280,455,165,28);arpRate.setBounds(455,455,100,28);arpMode.setBounds(565,455,130,28);arpGate.setBounds(710,435,100,100);
 chorus.setBounds(45,555,100,95);delay.setBounds(155,555,100,95);
}
