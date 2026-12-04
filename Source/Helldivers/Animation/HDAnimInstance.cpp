// Fill out your copyright notice in the Description page of Project Settings.


#include "HDAnimInstance.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/GameplayAbilityHelper.h"
#include "Component/HDCombatComponent.h"
#include "Component/HDMovementStateComponent.h"
#include "Character/CharacterTypes/HDCharacterStateTypes.h"
#include "Define/HDDefine.h"
#include "Define/HDGameplayTag.h"
#include "Define/HDSocketNames.h"

void UHDAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	Owner = Cast<ACharacter>(GetOwningActor());
	NULL_CHECK(Owner);

	CharacterMovement = Owner->GetCharacterMovement();
	NULL_CHECK(CharacterMovement);

    // 적에는 두 컴포넌트가 없다. NativeUpdateAnimation 이 null 을 확인한다
    Combat = Owner->GetComponentByClass<UHDCombatComponent>();
    MovementState = Owner->GetComponentByClass<UHDMovementStateComponent>();
}

void UHDAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	NULL_CHECK(CharacterMovement);

	// Character Input State
	Velocity = CharacterMovement->Velocity;
	GroundSpeed = Velocity.Size2D();
	bIsIdle = GroundSpeed < MovingThreshould;
	bIsFalling = CharacterMovement->IsFalling();
	bIsJumping = bIsFalling & (Velocity.Z > JumpingThreshould);

	// Character Yaw for strafing
	const FRotator AimRotation = Owner->GetBaseAimRotation();
	const FRotator MovementRotation = UKismetMathLibrary::MakeRotFromX(Owner->GetVelocity());
	FRotator DeltaRot = UKismetMathLibrary::NormalizedDeltaRotator(MovementRotation, AimRotation);
	DeltaRotation = FMath::RInterpTo(DeltaRotation, DeltaRot, DeltaSeconds, 6.f);

	CharacterRotationLastFrame = CharacterRotation;
	CharacterRotation = Owner->GetActorRotation();
	DeltaRot = UKismetMathLibrary::NormalizedDeltaRotator(CharacterRotation, CharacterRotationLastFrame);
	// 시간이 흐르지 않은 갱신(DeltaSeconds 0)이면 0 나누기라 Lean 이 한 프레임 끝까지 튄다
	const float Target = DeltaSeconds > KINDA_SMALL_NUMBER ? DeltaRot.Yaw / DeltaSeconds : 0.f;
	const float Interp = FMath::FInterpTo(Lean, Target, DeltaSeconds, 6.f);
	Lean = FMath::Clamp(Interp, -90.f, 90.f);

	// MovementState
    if (MovementState)
    {
        CharacterMovementState = MovementState->GetMovementState();
        CharacterStanceState = MovementState->GetStanceState();

        // 급강하는 떨어지는 중으로 알리지 않는다. 점프·착지 상태를 거치지 않고 공중에서 바로 엎드림 동작으로 간다
        const UAbilitySystemComponent* ASC = FGameplayAbilityHelper::GetAbilitySystemComponentFromActor(Owner);
        if (ASC && ASC->HasMatchingGameplayTag(Tag_Character_State_Diving))
        {
            bIsFalling = false;
            bIsJumping = false;
        }

        SprintExitBlendTime = MovementState->IsLastSprintExitInstant() ? 0.f : DefaultSprintExitBlendTime;
        YawOffset = bIsLookingViewport ? DeltaRotation.Yaw : 0.f;
    }

    // Combat
    if (Combat)
    {
        USkeletalMeshComponent* CharacterMesh = Owner->GetMesh();
        VALID_CHECK(CharacterMesh);

        bIsShouldering      = Combat->IsShoulder();
        bIsRotateRootBone   = Combat->IsUseRotateBone();
        bIsLookingViewport  = Combat->IsCharacterLookingViewport();
        TurningInPlace      = Combat->GetTurnInPlace();
        AimOffset_Yaw       = bIsShouldering ? 0.f : Combat->GetAimOffset_Yaw();
        AimOffset_Pitch     = Combat->GetAimOffset_Pitch();
        bIsEquipped         = Combat->IsEquippedWeapon();

        //if (CombatState != EHDCombatState::Unoccupied && CombatState != EHDCombatState::Fire && CombatState != EHDCombatState::Reloading)
        //{
        //    HitTarget = Combat->GetHitTarget();
        //}
        //else 
        if (bIsEquipped)
        {
            USkeletalMeshComponent* WeaponMesh = Combat->GetWeaponMesh();
            if (WeaponMesh)
            {
                LeftHandTransform = WeaponMesh->GetSocketTransform(HDSOCKETNAME_LEFTHAND, ERelativeTransformSpace::RTS_World);
                HitTarget = Combat->GetHitTarget();
                FVector OutPosition;
                FRotator OutRotation;
                CharacterMesh->TransformToBoneSpace(HDBONENAME_RIGHTHAND, LeftHandTransform.GetLocation(), FRotator::ZeroRotator, OutPosition, OutRotation);
                LeftHandTransform.SetLocation(OutPosition);
                LeftHandTransform.SetRotation(FQuat(OutRotation));
            }

            //const FTransform& MuzzleFlashSocketTransform = WeaponMesh->GetSocketTransform(HDSOCKETNAME_MUZZLEFLASH, ERelativeTransformSpace::RTS_World);
            //const FRotator LookAtRotation = UKismetMathLibrary::FindLookAtRotation(MuzzleFlashSocketTransform.GetLocation(), HitTarget);
            //RightHandRotation = LookAtRotation;
        }

       //bUseFABRIK = (CombatState == EHDCombatState::Unoccupied || CombatState == EHDCombatState::Fire);
       //bIsUpperSlotValid = (CombatState == EHDCombatState::Fire || CombatState == EHDCombatState::Throwing);
    }
}
