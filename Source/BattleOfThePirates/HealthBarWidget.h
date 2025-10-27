

#pragma once

#include "PlayerCharacter.h"
#include "BossEnemyShip.h"
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HealthBarWidget.generated.h"


/**
 * 
 */
UCLASS()
class BATTLEOFTHEPIRATES_API UHealthBarWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
    // Begin Play alternative
    virtual void NativeConstruct() override;

    // プレイヤーHPの割合を計算する関数
    UFUNCTION(BlueprintPure)
    float CalculateHealthPercentage();

    // プレイヤースタミナの割合を計算する関数
    UFUNCTION(BlueprintPure)
    float SutaminaPercentage();

    // プレイヤーSP攻撃の割合を計算する関数
    UFUNCTION(BlueprintPure)
    float SPAttackPercentage();

    // プレイヤー
    UPROPERTY(VisibleAnywhere)
    APlayerCharacter* Player;

    UFUNCTION(BlueprintPure)
    float CalculateSmoothHealthPercentage();

    // 前回のHP割合
    float PreviousHealthPercentage;

    // 補間スピード
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Health Bar")
    float InterpolationSpeed = 5.0f; // 値を調整して補間スピードを変更

    // DeltaTimeを保持するための変数を追加
    float DeltaTimeAccumulator; // DeltaTimeを蓄積するための変数

public:
    // SPゲージがマックスかどうか確認用
    UPROPERTY(BlueprintReadWrite)
    bool b_mSPmax;

protected:
    // ボスHPの割合を計算する関数
    UFUNCTION(BlueprintPure)
    float BossHealthPercentage();

    // ボス船
    UPROPERTY(VisibleAnywhere)
    ABossEnemyShip* BossShip;

    // ボスの前回のHP割合
    float BossPreviousHealthPercentage;

    // ボスのHP補間用
    UFUNCTION(BlueprintPure)
    float BosshpSmoothHealthPercentage();
};
