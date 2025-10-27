//-----------------------------------------
// ファイル名		：CannonBallBase.h
// 概要				：砲弾制御（ベース）
// 作成者			：23cu0335 矢越栄吉
//-----------------------------------------

// インクルードガード
#pragma once

// インクルード
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CannonBallBase.generated.h"

// 前方宣言
class USphereComponent;
class UStaticMeshComponent;
class USoundBase;

UCLASS()
class BATTLEOFTHEPIRATES_API ACannonBallBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// コンストラクタ
	ACannonBallBase();

protected:
	// ゲームスタート時、または生成時に呼ばれる処理
	virtual void BeginPlay() override;

public:	
	// 毎フレームの更新処理
	virtual void Tick(float DeltaTime) override;

public:
	// 発射の向きを受け取る
	virtual void ReceiveDirection(FVector _direction);

protected:
	// 移動処理
	virtual void UpdateMove(float _deltaTime);

	// 破壊する処理
	virtual void DestroyActor();

	// オーバーラップ接触し始めた際に呼ばれるイベント関数を登録
	UFUNCTION()
	virtual void OnOverlapBegin(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool  bFromSweep,
		const FHitResult& SweepResult
	);

protected:
	UPROPERTY(EditAnywhere, Category = "Component")
	USceneComponent* m_pBaseComponent;				// ベースコンポーネント

	UPROPERTY(EditAnywhere, Category = "Component")
	USphereComponent* m_pSphereComponent;			// スフィアコリジョン

	UPROPERTY(EditAnywhere, Category = "Component")
	UStaticMeshComponent* m_pStaticMeshComponent;	// スタティックメッシュ

	UPROPERTY(EditAnywhere, Category = "Explosion")
	TSubclassOf<AActor> m_explosion;				// 爆発エフェクト・サウンド

	UPROPERTY(EditAnywhere, Category = "CannonBall")
	float m_speed;									// 移動速度

	UPROPERTY(EditAnywhere, Category = "CannonBall")
	float m_damage;									// ダメージ数

	UPROPERTY(EditAnywhere, Category = "CannonBall")
	float m_damageMultiplier;						// ダメージ倍率

	FVector m_direction;							// 移動方向
};
