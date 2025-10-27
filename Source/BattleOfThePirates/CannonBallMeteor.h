// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CannonBallBase.h"
#include "CannonBallMeteor.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEOFTHEPIRATES_API ACannonBallMeteor : public ACannonBallBase
{
	GENERATED_BODY()

//public:
//	// 発射の向きを受け取る
//	void ReceiveDirection(FVector _direction);
//
//protected:
//	// 移動処理
//	void UpdateMove(float _deltaTime);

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
	
};
