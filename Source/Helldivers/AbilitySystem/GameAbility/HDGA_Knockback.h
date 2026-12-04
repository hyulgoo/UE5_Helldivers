// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/GameAbility/HDGA_Base.h"
#include "HDGA_Knockback.generated.h"

class IHDCharacterRagdollInterface;

UCLASS()
class HELLDIVERS_API UHDGA_Knockback : public UHDGA_Base
{
	GENERATED_BODY()
	
public:
	UHDGA_Knockback(const FObjectInitializer& ObjectInitializer);
	
	virtual void                                    ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override final;
	virtual void                                    EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override final;

private:
	void		                                    CheckCharacterRagdollState();
	void		                                    RecoveryFromRagdoll();

private:
	UPROPERTY()
	TScriptInterface<IHDCharacterRagdollInterface>	RagdollInterface;
	
	// 래그돌을 시작한 월드 시각. 비탈에서 구르느라 멈추지 않아도 MaxRagdollSeconds 안에 일어난다
	double											RagdollStartTime = 0.0;
	bool											bRecoveryFromRagdoll = false;
	FTimerHandle									StateCheckTimerHandle = FTimerHandle();
	FTimerHandle									RecoveryFromRagdollTimerHandle = FTimerHandle();
};
