// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CannonBallBase.h"
#include "CannonBallHoming.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEOFTHEPIRATES_API ACannonBallHoming : public ACannonBallBase
{
	GENERATED_BODY()

public:
    ACannonBallHoming();

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

protected:
	// オーバーラップ接触し始めた際に呼ばれるイベント関数を登録
	virtual void OnOverlapBegin(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool  bFromSweep,
		const FHitResult& SweepResult
	);

private:
    FVector TargetLocation; // プレイヤーの位置
    float HomingStrength; // ホーミングの強さ
    FTimerHandle LifetimeTimer; // ライフタイマーのハンドル

	UPROPERTY(EditAnywhere, Category = "CannonBall")
    float Lifetime; // 砲弾の生存時間

public:
    void SetTarget(FVector NewTarget); // ターゲットを設定する関数

    void SetDirection(FVector NewDirection); // 新しい方向を設定する関数

    void DestroyCannonBall(); // 砲弾を消去する関数
	
};
