// Fill out your copyright notice in the Description page of Project Settings.

#include "HDEnemyCharger.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimSequence.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Abilities/GameplayAbility.h"
#include "AbilitySystem/GameAbility/HDGA_Dead.h"
#include "AbilitySystem/GameAbility/HDGA_EnemyMeleeAttack.h"

AHDEnemyCharger::AHDEnemyCharger(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    // Stats: 팹 팩(SciFi_Dog)이 있을 때의 예비 동작·포탑 조준 높이 말고는 FHDEnemyStats 기본값 그대로 쓴다

    // Mesh: 팩은 저장소에 없다. 없으면 칼을 든 Manny 로 대신한다
    USkeletalMeshComponent* SkeletalMeshComponent = GetMesh();
    static ConstructorHelpers::FObjectFinderOptional<USkeletalMesh> DogMeshRef(TEXT("/Game/SciFi_Dog/Mesh/SK_SciFi_Dog_Skin3.SK_SciFi_Dog_Skin3"), LOAD_Quiet | LOAD_NoWarn);
    if (DogMeshRef.Succeeded())
    {
        SkeletalMeshComponent->SetSkeletalMesh(DogMeshRef.Get());
        SkeletalMeshComponent->SetRelativeScale3D(FVector(1.8f));
        Stats.TurretAimHeight = -30.f;      // 등 높이가 캡슐 가운데보다 낮다

        // 팩 없이 로드하면 컴파일 오류가 나므로 메시가 있을 때만 찾는다
        static ConstructorHelpers::FClassFinder<UAnimInstance> DogAnimRef(TEXT("/Game/Helldivers/Animation/ABP_HDEnemyDog"));
        if (DogAnimRef.Succeeded())
        {
            SkeletalMeshComponent->SetAnimInstanceClass(DogAnimRef.Class);
        }

        // 기본 사망 몽타주는 마네킹 스켈레톤용이다. 죽으면 래그돌로 쓰러진다
        DeadMontage = nullptr;

        // 웅크렸다 앞으로 문다. 느린 웅크림을 건너뛰고 머리가 가장 앞으로 나가는 1.08초에 때린다
        static ConstructorHelpers::FObjectFinder<UAnimSequence> BiteRef(TEXT("/Game/SciFi_Dog/Animations/Anim_SciFi_Dog_Attack1.Anim_SciFi_Dog_Attack1"));
        if (BiteRef.Succeeded())
        {
            AttackAnimations.Add(BiteRef.Object);
            AttackAnimationStartTime = 0.6f;
            Stats.AttackWindup = 0.48f;
        }
    }
    else
    {
        static ConstructorHelpers::FObjectFinder<USkeletalMesh> CharacterMeshRef(TEXT("/Script/Engine.SkeletalMesh'/Game/Asset/Characters/Mannequins/Meshes/SKM_Manny.SKM_Manny'"));
        if (CharacterMeshRef.Succeeded())
        {
            SkeletalMeshComponent->SetSkeletalMesh(CharacterMeshRef.Object);
        }
        SkeletalMeshComponent->SetRelativeScale3D(FVector(1.1f));

        // Weapon
        static ConstructorHelpers::FObjectFinder<USkeletalMesh> WeaponMeshRef(TEXT("/Game/Asset/MilitaryWeapSilver/Weapons/Knife_A.Knife_A"));
        if (WeaponMeshRef.Succeeded())
        {
            EnemyWeaponMesh->SetSkeletalMesh(WeaponMeshRef.Object);
        }
    }

    // Abilities
    Abilities.Add(UHDGA_Dead::StaticClass());
    Abilities.Add(UHDGA_EnemyMeleeAttack::StaticClass());

    // 폭발 넉백 이벤트(Data.Knockback.Ragdoll)를 받는 GA
    static ConstructorHelpers::FClassFinder<UGameplayAbility> RagdollAbilityRef(TEXT("/Game/Helldivers/Blueprint/GameAbility/Ability/BPGA_Ragdoll"));
    if (RagdollAbilityRef.Succeeded())
    {
        Abilities.Add(RagdollAbilityRef.Class);
    }
}
