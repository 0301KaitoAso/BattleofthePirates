// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthBarWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Components/ProgressBar.h"

void UHealthBarWidget::NativeConstruct()
{
    Super::NativeConstruct();

    Player = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
    PreviousHealthPercentage = CalculateHealthPercentage(); // 初期値を設定
    DeltaTimeAccumulator = 0.0f; // DeltaTimeの初期化

    b_mSPmax = false;

    // ボスアクターを取得
    TArray<AActor*> FoundActors;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), ABossEnemyShip::StaticClass(), FoundActors);

    if (FoundActors.Num() > 0)
    {
        BossShip = Cast<ABossEnemyShip>(FoundActors[0]);
        BossPreviousHealthPercentage = BossHealthPercentage();
    }
}

float UHealthBarWidget::CalculateHealthPercentage()
{
    if (Player)
    {
        return Player->m_currentHP / Player->m_maxHP;
    }
    return 0.f;
}

float UHealthBarWidget::SutaminaPercentage()
{
    if (Player)
    {
        return Player->m_dashDurationTime / Player->m_dashMaxDurationTime;
    }
    return 0.f;
}

float UHealthBarWidget::SPAttackPercentage()
{
    if (Player)
    {
        if (Player->m_currentSpecialCharge == 3.0f)
        {
            b_mSPmax = true;
        }
        else {
            b_mSPmax = false;
        }

        return Player->m_currentSpecialCharge / Player->m_maxSpecialCharge;
    }
    return 0.f;
}

float UHealthBarWidget::BossHealthPercentage()
{
    if (BossShip)
    {
        return BossShip->m_currentHP / BossShip->m_maxHP;
    }
    return 0.f;
}

float UHealthBarWidget::CalculateSmoothHealthPercentage()
{
    // スムーズに補間を適用
    DeltaTimeAccumulator += GetWorld()->GetDeltaSeconds(); // DeltaTimeを累積
    float CurrentHealthPercentage = CalculateHealthPercentage();

    // FInterpToで補間を計算
    PreviousHealthPercentage = FMath::FInterpTo(PreviousHealthPercentage, CurrentHealthPercentage, DeltaTimeAccumulator, InterpolationSpeed);

    // DeltaTimeをリセット
    DeltaTimeAccumulator = 0.0f;

    return PreviousHealthPercentage;
}

float UHealthBarWidget::BosshpSmoothHealthPercentage()
{
    // スムーズに補間を適用
    DeltaTimeAccumulator += GetWorld()->GetDeltaSeconds(); // DeltaTimeを累積
    float CurrentHealthPercentage = BossHealthPercentage();

    // FInterpToで補間を計算
    PreviousHealthPercentage = FMath::FInterpTo(PreviousHealthPercentage, CurrentHealthPercentage, DeltaTimeAccumulator, InterpolationSpeed);

    // DeltaTimeをリセット
    DeltaTimeAccumulator = 0.0f;

    return PreviousHealthPercentage;
}