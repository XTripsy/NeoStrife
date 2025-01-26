// Fill out your copyright notice in the Description page of Project Settings.


#include "../Camera/CameraShakeDamaged.h"

UCameraShakeDamaged::UCameraShakeDamaged()
{
    OscillationDuration = .5f;
    OscillationBlendInTime = .1f;
    OscillationBlendOutTime = .3f;

    LocOscillation.X.Amplitude = FMath::RandRange(-2.0f, 2.0f);
    LocOscillation.X.Frequency = FMath::RandRange(-2.0f, 2.0f);
    LocOscillation.Y.Amplitude = FMath::RandRange(-2.0f, 2.0f);
    LocOscillation.Y.Frequency = FMath::RandRange(-2.0f, 2.0f);
    LocOscillation.Z.Amplitude = FMath::RandRange(-2.0f, 2.0f);
    LocOscillation.Z.Frequency = FMath::RandRange(-2.0f, 2.0f);

    RotOscillation.Pitch.Amplitude = FMath::RandRange(-2.0f, 2.0f);
    RotOscillation.Pitch.Frequency = FMath::RandRange(-2.0f, 2.0f);
    RotOscillation.Yaw.Amplitude = FMath::RandRange(-2.0f, 2.0f);
    RotOscillation.Yaw.Frequency = FMath::RandRange(-2.0f, 2.0f);
    RotOscillation.Roll.Amplitude = FMath::RandRange(-2.0f, 2.0f);
    RotOscillation.Roll.Frequency = FMath::RandRange(-2.0f, 2.0f);

    FOVOscillation.Amplitude = 5.0f;
    FOVOscillation.Frequency = 5.0f;
    FOVOscillation.InitialOffset = EInitialOscillatorOffset::EOO_OffsetRandom;
    FOVOscillation.Waveform = EOscillatorWaveform::SineWave;
}
