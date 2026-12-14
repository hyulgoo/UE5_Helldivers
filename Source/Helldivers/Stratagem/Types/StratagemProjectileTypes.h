#pragma once

#include "CoreMinimal.h"
#include "StratagemProjectileTypes.generated.h"

UENUM(BlueprintType)
enum class EHDStratagemProjectile : uint8
{
	Bullet,
    Bomb,
    Count,
};