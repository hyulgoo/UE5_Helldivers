// Fill out your copyright notice in the Description page of Project Settings.

#include "Weapon/HDExplosionRules.h"

float HDExplosion::GetPostureDamageScale(bool bLowPosture, float Distance, float DamageRange)
{
    return bLowPosture && Distance > DamageRange * InnerRadiusRatio ? LowPostureDamageRatio : 1.f;
}
