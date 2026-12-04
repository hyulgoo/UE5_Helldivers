// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

// 폭발 피해 규칙. 월드·액터를 참조하지 않는다(자동 테스트 Helldivers.Combat.Explosion)
namespace HDExplosion
{
    constexpr float InnerRadiusRatio        = 0.35f;    // 피해 반경 가운데 안쪽으로 보는 비율. 안쪽에서는 자세가 피해를 줄이지 않는다
    constexpr float LowPostureDamageRatio   = 0.1f;     // 낮은 자세(엎드림·급강하)가 바깥쪽에서 받는 피해 비율

    // 자세에 따른 피해 배율. 안쪽 경계(InnerRadiusRatio)까지는 1
    HELLDIVERS_API float    GetPostureDamageScale(bool bLowPosture, float Distance, float DamageRange);
}
