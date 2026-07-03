/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
New_reverb_springAudioProcessor::New_reverb_springAudioProcessor()

     : AudioProcessor (BusesProperties()
                    
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     
                       ), params(apvts)

{
}

New_reverb_springAudioProcessor::~New_reverb_springAudioProcessor()
{
}

//==============================================================================
const juce::String New_reverb_springAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool New_reverb_springAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool New_reverb_springAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool New_reverb_springAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double New_reverb_springAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int New_reverb_springAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int New_reverb_springAudioProcessor::getCurrentProgram()
{
    return 0;
}

void New_reverb_springAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String New_reverb_springAudioProcessor::getProgramName (int index)
{
    return {};
}

void New_reverb_springAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void New_reverb_springAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    params.prepareToPlay(sampleRate);
    params.reset();


    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = juce::uint32(samplesPerBlock); //bez minusa tsifry
    spec.numChannels = 2;
    delayLine.prepare(spec);
    lowPassFilterSteel.prepare(spec);
    lowPassFilterCopper.prepare(spec);
    lowPassFilterBrass.prepare(spec);
    lowPassFilterTitanium.prepare(spec);
    lowPassFilterStainlessSteel.prepare(spec);
    lowPassFilterBronze.prepare(spec);
    lowPassFilterAluminum.prepare(spec);
    lowPassFilterTungsten.prepare(spec);
    lowPassFilterSilver.prepare(spec);
    lowPassFilterGold.prepare(spec);

    lowPassFilterCustom.prepare(spec);


    higPassFilterSteel.prepare(spec);
    higPassFilterCopper.prepare(spec);
    higPassFilterBrass.prepare(spec);

    /*bandPassFilterSteel.prepare(spec);
    bandPassFilterCopper.prepare(spec);*/
    

    lowPassFilterCustom.coefficients = juce::dsp::IIR::Coefficients<float>::makeLowPass(sampleRate, cutoffFrequencyCustom, 1.0f);

    lowPassFilterSteel.coefficients = juce::dsp::IIR::Coefficients<float>::makeLowPass(sampleRate, cutoffFrequencySteel, 1.0f); 
    lowPassFilterCopper.coefficients = juce::dsp::IIR::Coefficients<float>::makeLowPass(sampleRate, cutoffFrequencyCopper, 1.0f);
    lowPassFilterBrass.coefficients = juce::dsp::IIR::Coefficients<float>::makeLowPass(sampleRate, cutoffFrequencyBrass, 1.0f);
    lowPassFilterTitanium.coefficients = juce::dsp::IIR::Coefficients<float>::makeLowPass(sampleRate, cutoffFrequencyTitanium, 1.0f);
    lowPassFilterStainlessSteel.coefficients = juce::dsp::IIR::Coefficients<float>::makeLowPass(sampleRate, cutoffFrequencyStainlessSteel, 1.0f);
    lowPassFilterBronze.coefficients = juce::dsp::IIR::Coefficients<float>::makeLowPass(sampleRate, cutoffFrequencyBronze, 1.0f);
    lowPassFilterAluminum.coefficients = juce::dsp::IIR::Coefficients<float>::makeLowPass(sampleRate, cutoffFrequencyAluminum, 1.0f);
    lowPassFilterTungsten.coefficients = juce::dsp::IIR::Coefficients<float>::makeLowPass(sampleRate, cutoffFrequencyTungsten, 1.0f);
    lowPassFilterSilver.coefficients = juce::dsp::IIR::Coefficients<float>::makeLowPass(sampleRate, cutoffFrequencySilver, 1.0f);
    lowPassFilterGold.coefficients = juce::dsp::IIR::Coefficients<float>::makeLowPass(sampleRate, cutoffFrequencyGold, 1.0f);

    higPassFilterSteel.coefficients = juce::dsp::IIR::Coefficients<float>::makeHighPass(sampleRate, cutoffFrequencyHightSteel, 1.0f);
    higPassFilterCopper.coefficients = juce::dsp::IIR::Coefficients<float>::makeHighPass(sampleRate, cutoffFrequencyHightCopper, 1.0f);
    higPassFilterBrass.coefficients = juce::dsp::IIR::Coefficients<float>::makeHighPass(sampleRate, cutoffFrequencyHightBrass, 1.0f);

    /*bandPassFilterSteel.coefficients = juce::dsp::IIR::Coefficients<float>::makeBandPass(sampleRate,  widthbandPassFilterSteel, centreFrequencybandPassFilterSteel);
    bandPassFilterCopper.coefficients = juce::dsp::IIR::Coefficients<float>::makeBandPass(sampleRate, centreFrequencybandPassFilterCopper, widthbandPassFilterCopper);*/

    double numSamples = Parameters::maxDelayTime * 0.001 * sampleRate;

    int maxDelayInSamples = int(std::ceil(numSamples)); //zakruglenie
    delayLine.setMaximumDelayInSamples(maxDelayInSamples);
    delayLine.reset();

    feedbackL = 0.0f;
    feedbackR = 0.0f;
}

void New_reverb_springAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

//#ifndef JucePlugin_PreferredChannelConfigurations
bool New_reverb_springAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  //#if JucePlugin_IsMidiEffect
  //  juce::ignoreUnused (layouts);
  //  return true;
  //#else
  //  // This is the place where you check if the layout is supported.
  //  // In this template code we only support mono or stereo.
  //  // Some plugin hosts, such as certain GarageBand versions, will only
  //  // load plugins that support stereo bus layouts.
  //  if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
  //   && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
  //      return false;

  //  // This checks if the input layout matches the output layout
  // #if ! JucePlugin_IsSynth
  //  if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
  //      return false;
  // #endif

  //  return true;
  //#endif
    const auto mono = juce::AudioChannelSet::mono();
    const auto stereo = juce::AudioChannelSet::stereo();
    const auto mainIn = layouts.getMainInputChannelSet();
    const auto mainOut = layouts.getMainOutputChannelSet();

    //DBG("isBusesLayoutSupported, in: " << mainIn.getDescription()
    //        << ", out: " << mainOut.getDescription());

    if (mainIn == mono && mainOut == mono) { return true; }
    if (mainIn == mono && mainOut == stereo) { return true; }
    if (mainIn == stereo && mainOut == stereo) { return true; }

    return false;


}
//#endif

void New_reverb_springAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, [[maybe_unused]] juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();


    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());




    params.update();

    



    float sampleRate = float(getSampleRate());

    lowPassFilterCustom.coefficients = juce::dsp::IIR::Coefficients<float>::makeLowPass(sampleRate, params.freqFreq, 1.0f);


    float* channelDataL = buffer.getWritePointer(0);
    float* channelDataR = buffer.getWritePointer(1);

    int selectedSpring = params.springType; // Получаем значение от 0 до 13

    switch (selectedSpring) 
    {
    case 0: 
    {
        // Логика для пружины 1
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
            params.smoothen();

            float delayInSamples = delTimeSteel * 0.001f * sampleRate;
            delayLine.setDelay(delayInSamples);


            float dryL = channelDataL[sample];
            float dryR = channelDataR[sample];
            // 3
            delayLine.pushSample(0, dryL + feedbackL);
            delayLine.pushSample(1, dryR + feedbackR);
            // 4
            float wetL = delayLine.popSample(0);
            float wetR = delayLine.popSample(1);

            // Применяем фильтр нижних частот к влажному сигналу
            wetL = lowPassFilterSteel.processSample(wetL);
            wetR = lowPassFilterSteel.processSample(wetR);

            /*if (params.feedbackBool == true) {
                params.feedback = 0.0f;
            }*/

            feedbackL = wetL * feedBackSteel;
            feedbackR =
                wetR * feedBackSteel;



            channelDataL[sample] = dryL + wetL * params.mix * 0.5f;
            channelDataR[sample] = dryR + wetR * params.mix * 0.5f;

        }



        break;
    }
    case 1: {
        // Логика для пружины 2
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
            params.smoothen();

            float delayInSamples = delTimeCopper * 0.001f * sampleRate;
            delayLine.setDelay(delayInSamples);


            float dryL = channelDataL[sample];
            float dryR = channelDataR[sample];
            // 3
            delayLine.pushSample(0, dryL + feedbackL);
            delayLine.pushSample(1, dryR + feedbackR);
            // 4
            float wetL = delayLine.popSample(0);
            float wetR = delayLine.popSample(1);

            // Применяем фильтр нижних частот к влажному сигналу
            wetL = lowPassFilterCopper.processSample(wetL);
            wetR = lowPassFilterCopper.processSample(wetR);

            /*if (params.feedbackBool == true) {
                params.feedback = 0.0f;
            }*/

            feedbackL = wetL * feedBackCoper;
            feedbackR =
                wetR * feedBackCoper;



            channelDataL[sample] = dryL + wetL * params.mix * 0.5f;
            channelDataR[sample] = dryR + wetR * params.mix * 0.5f;









        }



        


        break;
    }
    case 2: {
        // Логика для пружины 3
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
            params.smoothen();

            float delayInSamples = delTimeBrass * 0.001f * sampleRate;
            delayLine.setDelay(delayInSamples);


            float dryL = channelDataL[sample];
            float dryR = channelDataR[sample];
            // 3
            delayLine.pushSample(0, dryL + feedbackL);
            delayLine.pushSample(1, dryR + feedbackR);
            // 4
            float wetL = delayLine.popSample(0);
            float wetR = delayLine.popSample(1);

            // Применяем фильтр нижних частот к влажному сигналу
            wetL = lowPassFilterBrass.processSample(wetL);
            wetR = lowPassFilterBrass.processSample(wetR);

            /*if (params.feedbackBool == true) {
                params.feedback = 0.0f;
            }*/

            feedbackL = wetL * feedBackBrass;
            feedbackR =
                wetR * feedBackBrass;



            channelDataL[sample] = dryL + wetL * params.mix * 0.5f;
            channelDataR[sample] = dryR + wetR * params.mix * 0.5f;









        }


        break;
    }
    case 3: {
        // Логика для пружины 4
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
            params.smoothen();

            float delayInSamples = delTimeSteelHigh * 0.001f * sampleRate;
            delayLine.setDelay(delayInSamples);


            float dryL = channelDataL[sample];
            float dryR = channelDataR[sample];
            // 3
            delayLine.pushSample(0, dryL + feedbackL);
            delayLine.pushSample(1, dryR + feedbackR);
            // 4
            float wetL = delayLine.popSample(0);
            float wetR = delayLine.popSample(1);

            // Применяем фильтр нижних частот к влажному сигналу
            wetL = higPassFilterSteel.processSample(wetL);
            wetR = higPassFilterSteel.processSample(wetR);

            /*if (params.feedbackBool == true) {
                params.feedback = 0.0f;
            }*/

            feedbackL = wetL * feedBackSteelHigh;
            feedbackR =
                wetR * feedBackSteelHigh;



            channelDataL[sample] = dryL + wetL * params.mix * 0.5f;
            channelDataR[sample] = dryR + wetR * params.mix * 0.5f;









        }






        break;
    }
    
    case 4:
    {
        // Логика для пружины 5
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
            params.smoothen();

            float delayInSamples = delTimeCopperHigh * 0.001f * sampleRate;
            delayLine.setDelay(delayInSamples);


            float dryL = channelDataL[sample];
            float dryR = channelDataR[sample];
            // 3
            delayLine.pushSample(0, dryL + feedbackL);
            delayLine.pushSample(1, dryR + feedbackR);
            // 4
            float wetL = delayLine.popSample(0);
            float wetR = delayLine.popSample(1);

            // Применяем фильтр нижних частот к влажному сигналу
            wetL = higPassFilterCopper.processSample(wetL);
            wetR = higPassFilterCopper.processSample(wetR);

            /*if (params.feedbackBool == true) {
                params.feedback = 0.0f;
            }*/

            feedbackL = wetL * feedBackCopperHigh;
            feedbackR =
                wetR * feedBackCopperHigh;



            channelDataL[sample] = dryL + wetL * params.mix * 0.5f;
            channelDataR[sample] = dryR + wetR * params.mix * 0.5f;

        }



        break;
    }

    case 5:
    {
        // Логика для пружины 6
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
            params.smoothen();

            float delayInSamples = delTimeBrassHigh * 0.001f * sampleRate;
            delayLine.setDelay(delayInSamples);


            float dryL = channelDataL[sample];
            float dryR = channelDataR[sample];
            // 3
            delayLine.pushSample(0, dryL + feedbackL);
            delayLine.pushSample(1, dryR + feedbackR);
            // 4
            float wetL = delayLine.popSample(0);
            float wetR = delayLine.popSample(1);

            // Применяем фильтр нижних частот к влажному сигналу
            wetL = higPassFilterBrass.processSample(wetL);
            wetR = higPassFilterBrass.processSample(wetR);

            /*if (params.feedbackBool == true) {
                params.feedback = 0.0f;
            }*/

            feedbackL = wetL * feedBacBrassHigh;
            feedbackR =
                wetR * feedBacBrassHigh;



            channelDataL[sample] = dryL + wetL * params.mix * 0.5f;
            channelDataR[sample] = dryR + wetR * params.mix * 0.5f;

        }



        break;
    }


    case 6:
    {
        // Логика для пружины 7
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
            params.smoothen();

            float delayInSamples = delTimeTitanium * 0.001f * sampleRate;
            delayLine.setDelay(delayInSamples);


            float dryL = channelDataL[sample];
            float dryR = channelDataR[sample];
            // 3
            delayLine.pushSample(0, dryL + feedbackL);
            delayLine.pushSample(1, dryR + feedbackR);
            // 4
            float wetL = delayLine.popSample(0);
            float wetR = delayLine.popSample(1);

            // Применяем фильтр нижних частот к влажному сигналу
            wetL = lowPassFilterTitanium.processSample(wetL);
            wetR = lowPassFilterTitanium.processSample(wetR);

            /*if (params.feedbackBool == true) {
                params.feedback = 0.0f;
            }*/

            feedbackL = wetL * feedBackTitanium;
            feedbackR =
                wetR * feedBackTitanium;



            channelDataL[sample] = dryL + wetL * params.mix * 0.5f;
            channelDataR[sample] = dryR + wetR * params.mix * 0.5f;

        }



        break;
    }

    case 7:
    {
        // Логика для пружины 8 Stainless Steel нержавейка
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
            params.smoothen();

            float delayInSamples = delTimeStainlessSteel * 0.001f * sampleRate;
            delayLine.setDelay(delayInSamples);


            float dryL = channelDataL[sample];
            float dryR = channelDataR[sample];
            // 3
            delayLine.pushSample(0, dryL + feedbackL);
            delayLine.pushSample(1, dryR + feedbackR);
            // 4
            float wetL = delayLine.popSample(0);
            float wetR = delayLine.popSample(1);

            // Применяем фильтр нижних частот к влажному сигналу
            wetL = lowPassFilterStainlessSteel.processSample(wetL);
            wetR = lowPassFilterStainlessSteel.processSample(wetR);

            /*if (params.feedbackBool == true) {
                params.feedback = 0.0f;
            }*/

            feedbackL = wetL * feedBackStainlessSteel;
            feedbackR =
                wetR * feedBackStainlessSteel;



            channelDataL[sample] = dryL + wetL * params.mix * 0.5f;
            channelDataR[sample] = dryR + wetR * params.mix * 0.5f;

        }



        break;
    }

        
    case 8:
    {
        // Логика для пружины 9 Bronze 
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
            params.smoothen();

            float delayInSamples = delTimeBronze * 0.001f * sampleRate;
            delayLine.setDelay(delayInSamples);


            float dryL = channelDataL[sample];
            float dryR = channelDataR[sample];
            // 3
            delayLine.pushSample(0, dryL + feedbackL);
            delayLine.pushSample(1, dryR + feedbackR);
            // 4
            float wetL = delayLine.popSample(0);
            float wetR = delayLine.popSample(1);

            // Применяем фильтр нижних частот к влажному сигналу
            wetL = lowPassFilterBronze.processSample(wetL);
            wetR = lowPassFilterBronze.processSample(wetR);

            /*if (params.feedbackBool == true) {
                params.feedback = 0.0f;
            }*/

            feedbackL = wetL * feedBackBronze;
            feedbackR =
                wetR * feedBackBronze;



            channelDataL[sample] = dryL + wetL * params.mix * 0.5f;
            channelDataR[sample] = dryR + wetR * params.mix * 0.5f;

        }



        break;
    }

    case 9:
    {
        // Логика для пружины 10 Aluminum
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
            params.smoothen();

            float delayInSamples = delTimeAluminum * 0.001f * sampleRate;
            delayLine.setDelay(delayInSamples);


            float dryL = channelDataL[sample];
            float dryR = channelDataR[sample];
            // 3
            delayLine.pushSample(0, dryL + feedbackL);
            delayLine.pushSample(1, dryR + feedbackR);
            // 4
            float wetL = delayLine.popSample(0);
            float wetR = delayLine.popSample(1);

            // Применяем фильтр нижних частот к влажному сигналу
            wetL = lowPassFilterAluminum.processSample(wetL);
            wetR = lowPassFilterAluminum.processSample(wetR);

            /*if (params.feedbackBool == true) {
                params.feedback = 0.0f;
            }*/

            feedbackL = wetL * feedBackAluminum;
            feedbackR =
                wetR * feedBackAluminum;



            channelDataL[sample] = dryL + wetL * params.mix * 0.5f;
            channelDataR[sample] = dryR + wetR * params.mix * 0.5f;

        }



        break;
    }

    case 10:
    {
        // Логика для пружины 11 Tungsten Вольфрам
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
            params.smoothen();

            float delayInSamples = delTimeTungsten * 0.001f * sampleRate;
            delayLine.setDelay(delayInSamples);


            float dryL = channelDataL[sample];
            float dryR = channelDataR[sample];
            // 3
            delayLine.pushSample(0, dryL + feedbackL);
            delayLine.pushSample(1, dryR + feedbackR);
            // 4
            float wetL = delayLine.popSample(0);
            float wetR = delayLine.popSample(1);

            // Применяем фильтр нижних частот к влажному сигналу
            wetL = lowPassFilterTungsten.processSample(wetL);
            wetR = lowPassFilterTungsten.processSample(wetR);

            /*if (params.feedbackBool == true) {
                params.feedback = 0.0f;
            }*/

            feedbackL = wetL * feedBackTungsten;
            feedbackR =
                wetR * feedBackTungsten;



            channelDataL[sample] = dryL + wetL * params.mix * 0.5f;
            channelDataR[sample] = dryR + wetR * params.mix * 0.5f;

        }

        break;
    }

    case 11:
    {
        // Логика для пружины 12 Silver
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
            params.smoothen();

            float delayInSamples = delTimeSilver * 0.001f * sampleRate;
            delayLine.setDelay(delayInSamples);


            float dryL = channelDataL[sample];
            float dryR = channelDataR[sample];
            // 3
            delayLine.pushSample(0, dryL + feedbackL);
            delayLine.pushSample(1, dryR + feedbackR);
            // 4
            float wetL = delayLine.popSample(0);
            float wetR = delayLine.popSample(1);

            // Применяем фильтр нижних частот к влажному сигналу
            wetL = lowPassFilterSilver.processSample(wetL);
            wetR = lowPassFilterSilver.processSample(wetR);

            /*if (params.feedbackBool == true) {
                params.feedback = 0.0f;
            }*/

            feedbackL = wetL * feedBackSilver;
            feedbackR =
                wetR * feedBackSilver;



            channelDataL[sample] = dryL + wetL * params.mix * 0.5f;
            channelDataR[sample] = dryR + wetR * params.mix * 0.5f;

        }

        break;
    }
        
    case 12:
    {
        // Логика для пружины 13 Silver
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
            params.smoothen();

            float delayInSamples = delTimeGold * 0.001f * sampleRate;
            delayLine.setDelay(delayInSamples);


            float dryL = channelDataL[sample];
            float dryR = channelDataR[sample];
            // 3
            delayLine.pushSample(0, dryL + feedbackL);
            delayLine.pushSample(1, dryR + feedbackR);
            // 4
            float wetL = delayLine.popSample(0);
            float wetR = delayLine.popSample(1);

            // Применяем фильтр нижних частот к влажному сигналу
            wetL = lowPassFilterGold.processSample(wetL);
            wetR = lowPassFilterGold.processSample(wetR);

            /*if (params.feedbackBool == true) {
                params.feedback = 0.0f;
            }*/

            feedbackL = wetL * feedBackGold;
            feedbackR =
                wetR * feedBackGold;



            channelDataL[sample] = dryL + wetL * params.mix * 0.5f;
            channelDataR[sample] = dryR + wetR * params.mix * 0.5f;

        }

        break;
    }

    case 13:
    {
        // Логика для пружины 14 Custom
       

        for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
            params.smoothen();

            

            float delayInSamples = params.delayTime * 0.001f * sampleRate;
            delayLine.setDelay(delayInSamples);


            float dryL = channelDataL[sample];
            float dryR = channelDataR[sample];
            // 3
            delayLine.pushSample(0, dryL + feedbackL);
            delayLine.pushSample(1, dryR + feedbackR);
            // 4
            float wetL = delayLine.popSample(0);
            float wetR = delayLine.popSample(1);

            // Применяем фильтр нижних частот к влажному сигналу
            

            wetL = lowPassFilterCustom.processSample(wetL);
            wetR = lowPassFilterCustom.processSample(wetR);

            /*if (params.feedbackBool == true) {
                params.feedback = 0.0f;
            }*/

            feedbackL = wetL * params.feedback;
            feedbackR =
                wetR * params.feedback;



            channelDataL[sample] = dryL + wetL * params.mix * 0.5f;
            channelDataR[sample] = dryR + wetR * params.mix * 0.5f;

        }

        break;
    }



    

    default: {
        // Обработка некорректного значения (опционально)
        break;
        }
    }



    


#if JUCE_DEBUG
    protectYourEars(buffer);
#endif
}

//==============================================================================
bool New_reverb_springAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
    
}

juce::AudioProcessorEditor* New_reverb_springAudioProcessor::createEditor()
{
    return new New_reverb_springAudioProcessorEditor (*this);
    //return new juce::GenericAudioProcessorEditor(*this);//avtomaticheskoe_GUI!!!!
}

//==============================================================================
void New_reverb_springAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    //sohranenie znacheniy params
    copyXmlToBinary(*apvts.copyState().createXml(), destData);
}

void New_reverb_springAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml.get() != nullptr && xml->hasTagName(apvts.state.getType())) {
        apvts.replaceState(juce::ValueTree::fromXml(*xml));
    }
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new New_reverb_springAudioProcessor();
}
