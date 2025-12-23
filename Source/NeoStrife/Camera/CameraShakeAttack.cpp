// Fill out your copyright notice in the Description page of Project Settings.


#include "../Camera/CameraShakeAttack.h"

UCameraShakeAttack::UCameraShakeAttack()
{
    OscillationDuration = .15f;
    OscillationBlendInTime = 1.0f;
    OscillationBlendOutTime = 1.0f;

    LocOscillation.X.Amplitude = FMath::RandRange(-2.0f, 2.0f);
    LocOscillation.X.Frequency = FMath::RandRange(-2.0f, 2.0f);
    LocOscillation.Y.Amplitude = FMath::RandRange(-2.0f, 2.0f);
    LocOscillation.Y.Frequency = FMath::RandRange(-2.0f, 2.0f);
    LocOscillation.Z.Amplitude = FMath::RandRange(-2.0f, 2.0f);
    LocOscillation.Z.Frequency = FMath::RandRange(-2.0f, 2.0f);

    RotOscillation.Pitch.Amplitude = 0.0f;
    RotOscillation.Pitch.Frequency = 0.0f;
    RotOscillation.Yaw.Amplitude = 0.0f;
    RotOscillation.Yaw.Frequency = 0.0f;
    RotOscillation.Roll.Amplitude = 0.0f;
    RotOscillation.Roll.Frequency = 0.0f;

    FOVOscillation.Amplitude = FMath::RandRange(5, 10);
    FOVOscillation.Frequency = FMath::RandRange(5, 10);
    FOVOscillation.InitialOffset = EInitialOscillatorOffset::EOO_OffsetRandom;
    FOVOscillation.Waveform = EOscillatorWaveform::SineWave;
}
