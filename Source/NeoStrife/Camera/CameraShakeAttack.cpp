// Fill out your copyright notice in the Description page of Project Settings.


#include "../Camera/CameraShakeAttack.h"

UCameraShakeAttack::UCameraShakeAttack()
{
    OscillationDuration = .15f;
    OscillationBlendInTime = .05f;
    OscillationBlendOutTime = .05f;

    LocOscillation.X.Amplitude = FMath::RandRange(-1.2f, 1.2f);
    LocOscillation.X.Frequency = FMath::RandRange(-1.2f, 1.2f);
    LocOscillation.Y.Amplitude = FMath::RandRange(-1.2f, 1.2f);
    LocOscillation.Y.Frequency = FMath::RandRange(-1.2f, 1.2f);
    LocOscillation.Z.Amplitude = FMath::RandRange(-1.2f, 1.2f);
    LocOscillation.Z.Frequency = FMath::RandRange(-1.2f, 1.2f);

    RotOscillation.Pitch.Amplitude = 0.0f;
    RotOscillation.Pitch.Frequency = 0.0f;
    RotOscillation.Yaw.Amplitude = 0.0f;
    RotOscillation.Yaw.Frequency = 0.0f;
    RotOscillation.Roll.Amplitude = 0.0f;
    RotOscillation.Roll.Frequency = 0.0f;

    FOVOscillation.Amplitude = 0;
    FOVOscillation.Frequency = 0;
    FOVOscillation.InitialOffset = EInitialOscillatorOffset::EOO_OffsetRandom;
    FOVOscillation.Waveform = EOscillatorWaveform::SineWave;
}
