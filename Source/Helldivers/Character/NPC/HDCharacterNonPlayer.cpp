// Fill out your copyright notice in the Description page of Project Settings.

#include "HDCharacterNonPlayer.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimSequence.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Component/HDAbilitySystemComponent.h"
#include "Attribute/HDHealthAttributeSet.h"
#include "AI/HDEnemyAIController.h"
#include "Collision/HDCollision.h"
#include "Define/HDSocketNames.h"

AHDCharacterNonPlayer::AHDCharacterNonPlayer(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    NPCAbilitySystemComponent = CreateDefaultSubobject<UHDAbilitySystemComponent>(TEXT("HDAbilitySystem"));

    // AI
    AIControllerClass = AHDEnemyAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

    // Movement: 컨트롤러 포커스 방향으로 돈다. 부모의 45 는 적에게 너무 느리다
    UCharacterMovementComponent* CharacterMovementComponent = GetCharacterMovement();
    CharacterMovementComponent->bOrientRotationToMovement = false;
    CharacterMovementComponent->bUseControllerDesiredRotation = true;
    CharacterMovementComponent->RotationRate = FRotator(0.f, 540.f, 0.f);

    // Camera: 몸이 긴 적이 플레이어 뒤로 넘어오면 스프링암을 당기므로 카메라를 막지 않는다
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
    GetMesh()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);

    // Weapon: 메시는 자식이 정한다
    EnemyWeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("EnemyWeaponMesh"));
    EnemyWeaponMesh->SetupAttachment(GetMesh(), HDSOCKETNAME_RIGRHTHAND);
    EnemyWeaponMesh->SetCollisionProfileName(HDCOLLISION_PROFILE_NOCOLLISION);

    // Armor: 모든 적은 머리가 약점이다. 장갑 등급은 자식이 정한다
    ArmorProfile.HeadDamageMultiplier = 2.f;
}

void AHDCharacterNonPlayer::BeginPlay()
{
    Super::BeginPlay();

    SetAbilitySystemComponent(this, NPCAbilitySystemComponent);
}

void AHDCharacterNonPlayer::PlayAttackAnimation()
{
    CONDITION_CHECK_WITHOUT_LOG(AttackAnimations.IsEmpty() == false);

    UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
    NULL_CHECK(AnimInstance);

    constexpr float BlendInTime = 0.1f;
    constexpr float BlendOutTime = 0.2f;
    constexpr float PlayRate = 1.f;
    constexpr int32 LoopCount = 1;
    constexpr float BlendOutTriggerTime = -1.f;
    const int32 Index = FMath::RandRange(0, AttackAnimations.Num() - 1);
    AnimInstance->PlaySlotAnimationAsDynamicMontage(AttackAnimations[Index], TEXT("DefaultSlot"), BlendInTime, BlendOutTime, PlayRate, LoopCount, BlendOutTriggerTime, AttackAnimationStartTime);
}

void AHDCharacterNonPlayer::SetDead()
{
    CONDITION_CHECK_WITHOUT_LOG(bIsDead == false);
    bIsDead = true;

    Super::SetDead();

	const float RandomDeadEventDelayTime = FMath::FRandRange(DeadEventDelayTime, DeadEventDelayTime * 1.5f);
    FTimerHandle DeadTimerHandle;
	GetWorld()->GetTimerManager().SetTimer(DeadTimerHandle, FTimerDelegate::CreateWeakLambda(this, [this]() { Destroy(); } ), RandomDeadEventDelayTime, false);

    AHDEnemyAIController* EnemyAIController = Cast<AHDEnemyAIController>(GetController());
    if (EnemyAIController)
    {
        EnemyAIController->OnControlledPawnDead();
    }

    OnEnemyDied.Broadcast(this);
}

void AHDCharacterNonPlayer::InitializeAttributeValues()
{
    // DataTable·GE 경로는 쓰지 않는다. BPGE_InitAttributeNPC 는 MaxHealth 만 정해 CurrentHealth 가 0 으로 남는다
    UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
    NULL_CHECK(ASC);

    // 최대 체력을 먼저 정해야 현재 체력이 0 으로 잘리지 않는다(UHDHealthAttributeSet::PreAttributeChange)
    ASC->SetNumericAttributeBase(UHDHealthAttributeSet::GetMaxHealthAttribute(), Stats.MaxHealth);
    ASC->SetNumericAttributeBase(UHDHealthAttributeSet::GetCurrentHealthAttribute(), Stats.MaxHealth);

    GetCharacterMovement()->MaxWalkSpeed = Stats.WalkSpeed;
}
