#ifndef PITCH_SHIFT_FILTER_H
#define PITCH_SHIFT_FILTER_H

#include <cstring>
#include <vector>

#include "../soloud/include/soloud.h"
#include "signalsmith-stretch/signalsmith-stretch.h"

class PitchShift;

class PitchShiftInstance : public SoLoud::FilterInstance {
  signalsmith::stretch::SignalsmithStretch<float> mStretch;
  PitchShift *mParent;
  unsigned int mChannelCount = 0;
  float mSampleRate = 0;
  float mLastShift = -1.0f;
  float mLastFormant = -1.0f;
  float mConfiguredBlock = 0;
  float *mInputChannels[MAX_CHANNELS] = {};
  float *mOutputChannels[MAX_CHANNELS] = {};
  std::vector<float> mOutputBuffer;

public:
  virtual void filter(float *aBuffer, unsigned int aSamples,
                      unsigned int aBufferSize, unsigned int aChannels,
                      float aSamplerate, SoLoud::time aTime);
  PitchShiftInstance(PitchShift *aParent);
  void setFilterParameter(unsigned int aAttributeId, float aValue);
};

class PitchShift : public SoLoud::Filter {

public:
  enum FILTERATTRIBUTE { WET = 0, SHIFT = 1, SEMITONES = 2, FORMANT = 3, BLOCK = 4 };
  float mWet;
  float mShift;
  float mSemitones;
  // 0: the formants move with the pitch. Above 0: they are kept where they
  // were, then multiplied by this factor.
  float mFormant;
  // Length in seconds of the stretcher's analysis block: longer is cleaner on
  // voices and costs more CPU.
  float mBlock;
  virtual int getParamCount();
  virtual const char *getParamName(unsigned int aParamIndex);
  virtual unsigned int getParamType(unsigned int aParamIndex);
  virtual float getParamMax(unsigned int aParamIndex);
  virtual float getParamMin(unsigned int aParamIndex);
  SoLoud::result setParam(unsigned int aParamIndex, float aValue);
  virtual SoLoud::FilterInstance *createInstance();
  PitchShift();
};

#endif
