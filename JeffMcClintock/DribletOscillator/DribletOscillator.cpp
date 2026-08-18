/* Copyright (c) 2007-2025 SynthEdit Ltd

Permission to use, copy, modify, and /or distribute this software for any
purpose with or without fee is hereby granted, provided that the above
copyright notice and this permission notice appear in all copies.

THIS SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
MERCHANTABILITY AND FITNESS.IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
#define _USE_MATH_DEFINES
#include <math.h>
#include "Processor.h"

using namespace gmpi;

struct DribletOscillator final : public Processor
{
	AudioInPin pinPitch;
	AudioInPin pinPulseWidth;
	IntInPin pinWaveform;
	AudioInPin pinSync;
	AudioInPin pinPhaseMod;
	AudioInPin pinPMDepthdmy;
	BoolInPin pinDisable;
	IntInPin pinResetMode;
	AudioOutPin pinAudioOut;
	AudioOutPin pinDiag1Out;
	AudioOutPin pinDiag2Out;
	FloatInPin pinVoiceActive;

	double phase{};
	double inc{};

	DribletOscillator()
	{
	}

	void subProcess( int sampleFrames )
	{
		// get pointers to in/output buffers.
		auto pitch = getBuffer(pinPitch);
		auto pulseWidth = getBuffer(pinPulseWidth);
		auto sync = getBuffer(pinSync);
		auto phaseMod = getBuffer(pinPhaseMod);
		auto pMDepthdmy = getBuffer(pinPMDepthdmy);
		auto audioOut = getBuffer(pinAudioOut);
		auto diag1 = getBuffer(pinDiag1Out);
		auto diag2 = getBuffer(pinDiag2Out);

		const double hz = 440.f * powf(2., 10.0 * *pitch - 5.0);
		const double inc = hz / host->getSampleRate();

		for( int s = sampleFrames; s > 0; --s )
		{
			*diag1 = 0.0f;
			*diag2 = 0.0f;

			double windowRatio = *phaseMod * 10.0;
			double carrierRatio = windowRatio * *pulseWidth * 10.0;

			double carrierphase = fmod(phase, 2.0) - 1;
			double windowPhase = std::clamp(windowRatio * carrierphase + 1.0 , 0.0, 2.0);
			auto window = 0.5 - 0.5 * cos(windowPhase * M_PI);
			double wav = cos(carrierRatio * carrierphase * 2.0 * M_PI);

			double carrierphase2 = fmod(phase + 1.0, 2.0) - 1;
			double windowPhase2 = std::clamp(windowRatio * carrierphase2 + 1.0, 0.0, 2.0);
			auto window2 = 0.5 - 0.5 * cos(windowPhase2 * M_PI);
			double wav2 = cos(carrierRatio * carrierphase2 * 2.0 * M_PI);

			*diag1 = window;
			*diag2 = window2;
			/*
			double sum{};
			for( double grainIdx = -16.0 ; grainIdx < 17.0 ; grainIdx += 1.0 )
			{
				double hanningPhase = phase + grainIdx * grainOverlap;
				if(hanningPhase <= 0.0 || hanningPhase >= 2.0)
					continue;

				auto window = 0.5 - 0.5 * cosf(hanningPhase * M_PI);
				auto wav = cos(hanningPhase * 2.0 * M_PI);

				if (grainIdx == 0.0)
				{
					*diag1 = window;
				}
				if (grainIdx == 1.0)
				{
					*diag2 = window;
				}

				sum += window * wav;
			}
			*/


			*audioOut = static_cast<float>(wav * window + wav2 * window2);

			phase += inc;

			// Increment buffer pointers.
			++pitch;
			++pulseWidth;
			++sync;
			++phaseMod;
			++pMDepthdmy;
			++audioOut;
			++diag1;
			++diag2;
		}
	}

	void onSetPins() override
	{
		// Check which pins are updated.
		if( pinPitch.isStreaming() )
		{
		}
		if( pinPulseWidth.isStreaming() )
		{
		}
		if( pinWaveform.isUpdated() )
		{
		}
		if( pinSync.isStreaming() )
		{
		}
		if( pinPhaseMod.isStreaming() )
		{
		}
		if( pinPMDepthdmy.isStreaming() )
		{
		}
		if( pinDisable.isUpdated() )
		{
		}
		if( pinResetMode.isUpdated() )
		{
		}
		if( pinVoiceActive.isUpdated() )
		{
		}

		// Set state of output audio pins.
		pinAudioOut.setStreaming(true);

		// Set processing method.
		setSubProcess(&DribletOscillator::subProcess);
	}
};

namespace
{
auto r = Register<DribletOscillator>::withXml(R"XML(
<?xml version="1.0" encoding="UTF-8"?>
<Plugin id="SE Driblet Oscillator" name="Driblet Oscillator" category="Community/Under Construction">
    <Audio>
        <Pin name="Pitch" datatype="float" rate="audio" default="0.5"/>
        <Pin name="Pulse Width" datatype="float" rate="audio" default="0.5"/>
        <Pin name="Waveform" datatype="enum" default="1" metadata="Sine, Saw, Ramp, Triangle, Pulse, White Noise, Pink Noise"/>
        <Pin name="Sync" datatype="float" rate="audio" metadata="100, 0, 5, -5"/>
        <Pin name="Phase Mod" datatype="float" rate="audio"/>
        <Pin name="PM Depth dmy" datatype="float" rate="audio" private="true"/>
        <Pin name="Disable" datatype="bool"/>
        <Pin name="Reset Mode" datatype="enum" metadata="VCO (Freerun),DCO (Sync)"/>
        <Pin name="Audio Out" datatype="float" rate="audio" direction="out"/>
        <Pin name="Diag1 Out" datatype="float" rate="audio" direction="out"/>
        <Pin name="Diag2 Out" datatype="float" rate="audio" direction="out"/>
        <Pin name="VoiceActive" datatype="float" private="true" isPolyphonic="true" hostConnect="Voice/Active"/>
    </Audio>
</Plugin>
)XML");
}
