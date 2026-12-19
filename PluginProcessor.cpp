#include "PluginProcessor.h"
#include "PluginEditor.h"

ETHERAudioProcessor::ETHERAudioProcessor()
: AudioProcessor(BusesProperties().withOutput("Output",juce::AudioChannelSet::stereo(),true)),
  parameters(*this,nullptr,"PARAMETERS",createParameterLayout()) {}

juce::AudioProcessorValueTreeState::ParameterLayout ETHERAudioProcessor::createParameterLayout()
{
    using namespace juce;
    std::vector<std::unique_ptr<RangedAudioParameter>> p;
    auto f=[&](String id,String n,NormalisableRange<float> r,float d){p.push_back(std::make_unique<AudioParameterFloat>(id,n,r,d));};
    f("LEVEL","Level",{0,1},0.72f); f("CUTOFF","Cutoff",{40,18000,0,0.35f},12000);
    f("RES","Resonance",{0.1f,1.2f},0.25f); f("ATTACK","Attack",{0.001f,4,0,0.35f},0.015f);
    f("DECAY","Decay",{0.01f,4,0,0.35f},0.25f); f("SUSTAIN","Sustain",{0,1},0.72f);
    f("RELEASE","Release",{0.01f,8,0,0.35f},0.45f); f("SOUL","Soul",{0,1},0.35f);
    f("DETUNE","Detune",{0,35},8); f("OSC_MIX","Osc Mix",{0,1},0.45f);
    f("SUB","Sub",{0,1},0.15f); f("CHORUS","Chorus",{0,1},0.2f); f("DELAY","Delay",{0,1},0.18f);
    f("ARP_GATE","Arp Gate",{0.1f,1.0f},0.78f);
    p.push_back(std::make_unique<AudioParameterBool>("ARP","Arpeggiator",false));
    p.push_back(std::make_unique<AudioParameterChoice>("WAVE","Wave",StringArray{"Sine","Saw","Square","Triangle"},1));
    p.push_back(std::make_unique<AudioParameterChoice>("ARP_RATE","Arp Rate",StringArray{"1/4","1/8","1/8T","1/16","1/16T","1/32"},3));
    p.push_back(std::make_unique<AudioParameterChoice>("ARP_MODE","Arp Mode",StringArray{"Up","Down","Up/Down","Random"},0));
    p.push_back(std::make_unique<AudioParameterChoice>("KEY","Key",StringArray{"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"},0));
    p.push_back(std::make_unique<AudioParameterChoice>("SCALE","Scale",StringArray{"Minor","Major","Dorian","Phrygian","Harmonic Minor","Minor Pentatonic"},0));
    p.push_back(std::make_unique<AudioParameterChoice>("PRESET","Preset",StringArray{"INIT","BLUE HOUR","EMPTY CLUB","GLASS HEART","AFTERIMAGE","TROP D'ESCAPE","MINERAL WATER","NIGHT DRIVE","SOFT RAVE","GHOST SIGNAL","WET CHROME","LAST SUMMER","NO SIGNAL"},0));
    return {p.begin(),p.end()};
}
void ETHERAudioProcessor::prepareToPlay(double rate,int block)
{
    sr=rate; juce::dsp::ProcessSpec spec{rate,(juce::uint32)block,2};
    chorus.prepare(spec); chorus.setRate(0.16f); chorus.setDepth(0.25f); chorus.setCentreDelay(9); chorus.setFeedback(0.1f);
    delay.prepare(spec); delay.setMaximumDelayInSamples((int)rate*2);
    for(auto& v:voices){v.amp.setSampleRate(rate);v.filter.prepare(spec);v.filter.setType(juce::dsp::StateVariableTPTFilterType::lowpass);}
}
float ETHERAudioProcessor::osc(double phase,int wave)
{
    float x=(float)std::fmod(phase,1.0);
    switch(wave){case 0:return std::sin(juce::MathConstants<float>::twoPi*x);
    case 1:return 2*x-1;case 2:return x<0.5f?1.0f:-1.0f;default:return 1.0f-4.0f*std::abs(x-0.5f);}
}
void ETHERAudioProcessor::noteOn(int note,float vel)
{
    auto* v=&voices[0]; for(auto& c:voices) if(!c.active){v=&c;break;}
    v->active=true;v->note=note;v->velocity=vel;v->phase1=v->phase2=v->phase3=0;
    v->amp.setParameters(v->env);v->amp.noteOn();
}
void ETHERAudioProcessor::noteOff(int note){for(auto& v:voices)if(v.active&&v.note==note)v.amp.noteOff();}
void ETHERAudioProcessor::allNotesOff(){for(auto& v:voices){v.amp.reset();v.active=false;}}
int ETHERAudioProcessor::scaleNote(int degree,int root,int scale) const
{
    static const int scales[6][7]={{0,2,3,5,7,8,10},{0,2,4,5,7,9,11},{0,2,3,5,7,9,10},
    {0,1,3,5,7,8,10},{0,2,3,5,7,8,11},{0,3,5,7,10,12,15}};
    int octave=(int)std::floor(degree/7.0); int index=degree-octave*7;
    return root+scales[juce::jlimit(0,5,scale)][index]+octave*12;
}
float ETHERAudioProcessor::renderVoice(Voice& v,float freq,float soul,float cutoff,float resonance,float mix,float detune,float sub,int wave)
{
    float ratio=std::pow(2.0f,detune/1200.0f);
    float a=osc(v.phase1,wave),b=osc(v.phase2,(wave+1)%4),c=std::sin(juce::MathConstants<float>::twoPi*(float)v.phase3);
    v.phase1=std::fmod(v.phase1+freq/sr,1.0);v.phase2=std::fmod(v.phase2+freq*ratio/sr,1.0);v.phase3=std::fmod(v.phase3+freq*0.5/sr,1.0);
    float slowDrift=std::sin((float)v.phase2*6.28318f*0.13f)*soul*0.0035f;
    float sample=(a*(1-mix)+b*mix)*0.62f+c*sub*0.35f;
    v.filter.setCutoffFrequency(juce::jlimit(40.0f,18000.0f,cutoff*(1.0f+slowDrift)));
    v.filter.setResonance(juce::jlimit(0.1f,1.2f,resonance+soul*0.12f));
    return v.filter.processSample(0,sample)*v.amp.getNextSample()*v.velocity;
}
void ETHERAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer,juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals; buffer.clear();
    auto val=[this](const char* id){return parameters.getRawParameterValue(id)->load();};
    const bool arp=val("ARP")>0.5f; const int rate=(int)val("ARP_RATE"),mode=(int)val("ARP_MODE");
    const int key=(int)val("KEY"),scale=(int)val("SCALE");
    double hostBpm = 120.0;
    if (auto* playHead = getPlayHead())
        if (auto position = playHead->getPosition())
            if (auto reportedBpm = position->getBpm()) hostBpm = *reportedBpm;
    const float bpm = juce::jlimit(40.0f, 240.0f, (float)hostBpm);
    const float divisions[6]={1.0f,0.5f,1.0f/3.0f,0.25f,1.0f/6.0f,0.125f};
    const int stepSamples=juce::jmax(1,(int)(sr*60.0/bpm*4.0*divisions[rate]));
    for(const auto meta:midi)
    {
        auto m=meta.getMessage();
        if(m.isNoteOn())
        {
            lastRoot=m.getNoteNumber();
            if(arp){bool exists=false;for(int i=0;i<arpHeldCount;++i)if(arpHeld[i]==lastRoot)exists=true;
                if(!exists&&arpHeldCount<16)arpHeld[arpHeldCount++]=lastRoot;}
            else noteOn(lastRoot,m.getFloatVelocity());
        }
        else if(m.isNoteOff())
        {
            if(arp){for(int i=0;i<arpHeldCount;++i)if(arpHeld[i]==m.getNoteNumber()){for(int j=i;j<arpHeldCount-1;++j)arpHeld[j]=arpHeld[j+1];--arpHeldCount;break;}
                if(arpHeldCount==0){noteOff(arpCurrentNote);arpGateOn=false;}}
            else noteOff(m.getNoteNumber());
        }
        else if(m.isAllNotesOff()||m.isAllSoundOff()){arpHeldCount=0;allNotesOff();}
    }
    const float level=val("LEVEL"),cutoff=val("CUTOFF"),res=val("RES"),soul=val("SOUL"),detune=val("DETUNE"),mix=val("OSC_MIX"),sub=val("SUB");
    const float chorusAmt=val("CHORUS"),delayAmt=val("DELAY"),gate=val("ARP_GATE");
    const float attack=val("ATTACK"),decay=val("DECAY"),sustain=val("SUSTAIN"),release=val("RELEASE");
    int wave=(int)val("WAVE");
    for(auto& v:voices){v.env={attack,decay,sustain,release};v.amp.setParameters(v.env);}
    for(int i=0;i<buffer.getNumSamples();++i)
    {
        if(arp&&arpHeldCount>0)
        {
            if(!arpGateOn||arpSamplesUntilStep<=0)
            {
                if(arpGateOn)noteOff(arpCurrentNote);
                int count=arpHeldCount; int pick=0;
                if(mode==0)pick=arpStep%count;
                else if(mode==1)pick=count-1-(arpStep%count);
                else if(mode==2){int cycle=juce::jmax(1,count*2-2);int pos=arpStep%cycle;pick=pos<count?pos:cycle-pos;}
                else pick=juce::Random::getSystemRandom().nextInt(count);
                int degree=pick+(arpStep/count)*7;
                arpCurrentNote=scaleNote(degree,key+12*(lastRoot/12),scale);
                arpCurrentNote=juce::jlimit(0,127,arpCurrentNote);
                noteOn(arpCurrentNote,0.78f);arpGateOn=true;arpGateSamples=(int)(stepSamples*gate);++arpStep;
                arpSamplesUntilStep=stepSamples;
            }
            --arpSamplesUntilStep;
            if(arpGateOn&&arpGateSamples>0)--arpGateSamples;
            if(arpGateOn&&arpGateSamples==0){noteOff(arpCurrentNote);arpGateOn=false;}
        }
        float s=0;
        for(auto& v:voices)if(v.active){float f=(float)juce::MidiMessage::getMidiNoteInHertz(v.note);s+=renderVoice(v,f,soul,cutoff,res,mix,detune,sub,wave);if(!v.amp.isActive())v.active=false;}
        s*=level*0.16f;buffer.setSample(0,i,s);if(buffer.getNumChannels()>1)buffer.setSample(1,i,s);
    }
    juce::dsp::AudioBlock<float> block(buffer);juce::dsp::ProcessContextReplacing<float> ctx(block);
    chorus.setMix(chorusAmt*0.55f);chorus.process(ctx);
    if(delayAmt>0.001f){int d=juce::jmax(1,(int)(sr*0.375));delay.setDelay((float)d);
        for(int i=0;i<buffer.getNumSamples();++i)for(int ch=0;ch<buffer.getNumChannels();++ch){
            float in=buffer.getSample(ch,i),echo=delay.popSample(ch);delay.pushSample(ch,in+echo*0.28f*delayAmt);
            buffer.setSample(ch,i,in+echo*delayAmt*0.35f);}}
}
juce::StringArray ETHERAudioProcessor::getPresetNames() const
{return {"INIT","BLUE HOUR","EMPTY CLUB","GLASS HEART","AFTERIMAGE","TROP D'ESCAPE","MINERAL WATER","NIGHT DRIVE","SOFT RAVE","GHOST SIGNAL","WET CHROME","LAST SUMMER","NO SIGNAL"};}
void ETHERAudioProcessor::loadFactoryPreset(int n)
{
    struct P{float cut,res,a,d,s,r,soul,det,mix,sub,ch,del;int wave;};
    static const P bank[]={
    {12000,.25f,.015f,.25f,.72f,.45f,.35f,8,.45f,.15f,.2f,.18f,1},
    {6200,.22f,.8f,2.4f,.72f,3.8f,.78f,13,.62f,.08f,.48f,.55f,0},
    {2800,.48f,.01f,1.8f,.25f,4.5f,.82f,17,.75f,.05f,.62f,.72f,0},
    {9500,.32f,.004f,.42f,.38f,1.8f,.68f,21,.58f,.02f,.35f,.48f,3},
    {4200,.2f,.12f,2.8f,.66f,5.5f,.9f,11,.7f,.1f,.7f,.65f,0},
    {7800,.18f,1.2f,3.2f,.8f,6.5f,.72f,16,.52f,.03f,.52f,.78f,3},
    {11000,.12f,.35f,1.7f,.58f,3.2f,.55f,5,.25f,.04f,.28f,.42f,0},
    {3600,.55f,.002f,.18f,.18f,.5f,.45f,7,.8f,.45f,.22f,.2f,1},
    {5200,.7f,.001f,.32f,.42f,.8f,.52f,10,.72f,.32f,.38f,.3f,2},
    {8500,.2f,.6f,2.5f,.45f,6.8f,.95f,25,.66f,.02f,.72f,.82f,0},
    {12500,.42f,.003f,.7f,.3f,2.4f,.62f,18,.9f,.12f,.55f,.38f,2},
    {7000,.16f,.45f,2.2f,.76f,4.2f,.86f,9,.4f,.02f,.6f,.68f,3},
    {1800,.8f,.02f,.12f,.1f,1.2f,.98f,29,.85f,.55f,.15f,.7f,1}};
    n=juce::jlimit(0,12,n);const P& x=bank[n];
    auto set=[this](const char* id,float v){
        if (auto* parameter = parameters.getParameter(id))
            parameter->setValueNotifyingHost(parameter->convertTo0to1(v));
    };
    set("CUTOFF",x.cut);set("RES",x.res);set("ATTACK",x.a);set("DECAY",x.d);set("SUSTAIN",x.s);set("RELEASE",x.r);
    set("SOUL",x.soul);set("DETUNE",x.det);set("OSC_MIX",x.mix);set("SUB",x.sub);set("CHORUS",x.ch);set("DELAY",x.del);
    parameters.getParameter("WAVE")->setValueNotifyingHost(parameters.getParameter("WAVE")->convertTo0to1((float)x.wave));
}
void ETHERAudioProcessor::getStateInformation(juce::MemoryBlock& d){auto s=parameters.copyState();std::unique_ptr<juce::XmlElement>x(s.createXml());copyXmlToBinary(*x,d);}
void ETHERAudioProcessor::setStateInformation(const void* d,int size){std::unique_ptr<juce::XmlElement>x(getXmlFromBinary(d,size));if(x&&x->hasTagName(parameters.state.getType()))parameters.replaceState(juce::ValueTree::fromXml(*x));}
juce::AudioProcessorEditor* ETHERAudioProcessor::createEditor(){return new ETHEREditor(*this);}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new ETHERAudioProcessor();}
