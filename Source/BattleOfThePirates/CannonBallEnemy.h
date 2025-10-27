//-----------------------------------------
// ファイル名		：CannonBallEnmy.h
// 概要				：砲弾制御（ノーマル）
// 作成者			：23cu0335 矢越栄吉
//-----------------------------------------

// インクルードガード
#pragma once

// インクルード
#include "CoreMinimal.h"
#include "CannonBallBase.h"
#include "CannonBallEnemy.generated.h"

UCLASS()
class BATTLEOFTHEPIRATES_API ACannonBallEnemy : public ACannonBallBase
{
	GENERATED_BODY()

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
