// Fill out your copyright notice in the Description page of Project Settings.

#include "HDEnemyHeavy.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimSequence.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Abilities/GameplayAbility.h"
#include "AbilitySystem/GameAbility/HDGA_Dead.h"
#include "AbilitySystem/GameAbility/HDGA_EnemyMeleeAttack.h"

AHDEnemyHeavy::AHDEnemyHeavy(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    // Stats: 나머지는 FHDEnemyStats 기본값. 걷는 플레이어(160~200)는 따라잡고 달리면(400~500) 벌어진다
    Stats.MaxHealth         = 400.f;
    Stats.WalkSpeed         = 350.f;
    Stats.AttackRange       = 240.f;
    Stats.AttackDamage      = 35.f;
    Stats.AttackWindup      = 0.47f;    // Attack1·Attack3 에서 팔이 가장 앞으로 나가는 시점
    Stats.AttackCooldown    = 2.5f;

    // Armor: 몸통 3(주무기 도탄), 팔다리 2(주무기 65%), 머리 1(약점. 2배는 AHDCharacterNonPlayer 기본값)
    ArmorProfile.BodyArmor  = 3;
    ArmorProfile.ArmArmor   = 2;
    ArmorProfile.LegArmor   = 2;
    ArmorProfile.HeadArmor  = 1;

    // Mesh: 팹 팩(SciFi_Beast06)은 저장소에 없다. 없으면 크게 키운 Manny 로 대신한다
    USkeletalMeshComponent* SkeletalMeshComponent = GetMesh();
    static ConstructorHelpers::FObjectFinderOptional<USkeletalMesh> BullMeshRef(TEXT("/Game/SciFi_Beast06/Mesh/SK_SciFi_Beast06_Skin1.SK_SciFi_Beast06_Skin1"), LOAD_Quiet | LOAD_NoWarn);
    if (BullMeshRef.Succeeded())
    {
        SkeletalMeshComponent->SetSkeletalMesh(BullMeshRef.Get());
        SkeletalMeshComponent->SetRelativeScale3D(FVector(1.2f));

        // 팩 없이 로드하면 컴파일 오류가 나므로 메시가 있을 때만 찾는다
        static ConstructorHelpers::FClassFinder<UAnimInstance> BullAnimRef(TEXT("/Game/Helldivers/Animation/ABP_HDEnemyBull"));
        if (BullAnimRef.Succeeded())
        {
            SkeletalMeshComponent->SetAnimInstanceClass(BullAnimRef.Class);
        }

        // 기본 사망 몽타주는 마네킹 스켈레톤용이다. 죽으면 래그돌로 쓰러진다
        DeadMontage = nullptr;

        static ConstructorHelpers::FObjectFinder<UAnimSequence> SwingRef(TEXT("/Game/SciFi_Beast06/Animations/Anim_SciFi_Beast06_Attack1.Anim_SciFi_Beast06_Attack1"));
        if (SwingRef.Succeeded())
        {
            AttackAnimations.Add(SwingRef.Object);
        }

        static ConstructorHelpers::FObjectFinder<UAnimSequence> LungeRef(TEXT("/Game/SciFi_Beast06/Animations/Anim_SciFi_Beast06_Attack3.Anim_SciFi_Beast06_Attack3"));
        if (LungeRef.Succeeded())
        {
            AttackAnimations.Add(LungeRef.Object);
        }
    }
    else
    {
        static ConstructorHelpers::FObjectFinder<USkeletalMesh> CharacterMeshRef(TEXT("/Script/Engine.SkeletalMesh'/Game/Asset/Characters/Mannequins/Meshes/SKM_Manny.SKM_Manny'"));
        if (CharacterMeshRef.Succeeded())
        {
            SkeletalMeshComponent->SetSkeletalMesh(CharacterMeshRef.Object);
        }
        SkeletalMeshComponent->SetRelativeScale3D(FVector(1.3f));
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
