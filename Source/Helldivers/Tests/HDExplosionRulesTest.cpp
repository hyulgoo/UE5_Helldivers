// Fill out your copyright notice in the Description page of Project Settings.

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Weapon/HDExplosionRules.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHDExplosionRulesTest, "Helldivers.Combat.Explosion", EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FHDExplosionRulesTest::RunTest(const FString& Parameters)
{
    struct FPostureCase
    {
        const TCHAR*    Message;
        bool            bLowPosture;
        float           Distance;
        float           DamageRange;
        float           Expected;
    };

    const FPostureCase PostureCases[] =
    {
        { TEXT("Posture: standing inside"),     false,  10.f,   400.f,  1.f },
        { TEXT("Posture: standing outside"),    false,  300.f,  400.f,  1.f },
        { TEXT("Posture: low at center"),       true,   0.f,    400.f,  1.f },
        { TEXT("Posture: low inside"),          true,   139.f,  400.f,  1.f },
        { TEXT("Posture: low just outside"),    true,   141.f,  400.f,  0.1f },
        { TEXT("Posture: low at edge"),         true,   400.f,  400.f,  0.1f },
        { TEXT("Posture: zero range center"),   true,   0.f,    0.f,    1.f },
    };

    for (const FPostureCase& PostureCase : PostureCases)
    {
        TestEqual(PostureCase.Message, HDExplosion::GetPostureDamageScale(PostureCase.bLowPosture, PostureCase.Distance, PostureCase.DamageRange), PostureCase.Expected, 0.001f);
    }

    return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
