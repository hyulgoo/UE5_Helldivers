#pragma once

#include "CoreMinimal.h"
#include "EagleAirStrikeDirectionTypes.generated.h"

UENUM(BlueprintType)
enum class EHDEagleAirStrikeDirection : uint8
{
	Front,
    Left,
    Right,
    Back,
    Count,
};