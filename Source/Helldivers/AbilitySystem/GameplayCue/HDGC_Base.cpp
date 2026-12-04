// Fill out your copyright notice in the Description page of Project Settings.

#include "HDGC_Base.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "TimerManager.h"
#include "Define/HDDefine.h"

bool UHDGC_Base::OnExecute_Implementation(AActor* Target, const FGameplayCueParameters& Parameters) const
{
    NULL_CHECK_WITH_RETURNTYPE(Target, false);

    if (bUseNiagara && IsNiagaraMissing() == false)
    {
        PlayNiagaraSystem(Target, Parameters);
    }
    else
    {
        PlayParticleSystem(Target, Parameters);
    }

    PlaySound(Target, Parameters);

    return true;
}

void UHDGC_Base::PlayNiagaraSystem(AActor* Target, const FGameplayCueParameters& Parameters) const
{
    VALID_CHECK(Target);
    CONDITION_CHECK_WITHOUT_LOG(NiagaraSystems.IsEmpty() == false);

    const int32 Index = FMath::RandRange(0, NiagaraSystems.Num() - 1);
    // 나이아가라 시스템은 +Z 가 위라서 법선을 Z 축에 맞춘다
    const FRotator Rotation = FRotationMatrix::MakeFromZ(Parameters.Normal).Rotator();
    UNiagaraComponent* NiagaraComponent = UNiagaraFunctionLibrary::SpawnSystemAtLocation(Target, NiagaraSystems[Index], Parameters.Location, Rotation, FVector(NiagaraScale));
    NULL_CHECK_WITHOUT_LOG(NiagaraComponent);
    CONDITION_CHECK_WITHOUT_LOG(NiagaraDuration > 0.f);

    FTimerHandle DeactivateTimerHandle;
    Target->GetWorld()->GetTimerManager().SetTimer(DeactivateTimerHandle, FTimerDelegate::CreateWeakLambda(NiagaraComponent, [NiagaraComponent]() { NiagaraComponent->Deactivate(); }), NiagaraDuration, false);
}

bool UHDGC_Base::IsNiagaraMissing() const
{
    return NiagaraSystems.IsEmpty() == false
        && NiagaraSystems.ContainsByPredicate([](const TObjectPtr<UNiagaraSystem>& System) { return System != nullptr; }) == false;
}

void UHDGC_Base::PlayParticleSystem(AActor* Target, const FGameplayCueParameters& Parameters) const
{
    VALID_CHECK(Target);
    CONDITION_CHECK_WITHOUT_LOG(ParticleSystems.IsEmpty() == false);

    const int32 Index = FMath::RandRange(0, ParticleSystems.Num() - 1);
    UGameplayStatics::SpawnEmitterAtLocation(Target, ParticleSystems[Index], Parameters.Location, Parameters.Normal.Rotation(), FVector(ParticleScale));
}

void UHDGC_Base::PlaySound(AActor* Target, const FGameplayCueParameters& Parameters) const
{
    VALID_CHECK(Target);
    CONDITION_CHECK_WITHOUT_LOG(EffectSounds.IsEmpty() == false);

    const int32 Index = FMath::RandRange(0, EffectSounds.Num() - 1);
    UGameplayStatics::PlaySoundAtLocation(Target, EffectSounds[Index], Parameters.Location, SoundVolume);
}
