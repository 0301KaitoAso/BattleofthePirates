//-----------------------------------------
// ファイル名		：CannonBallSpecial.h
// 概要				：スペシャル攻撃制御
// 作成者			：23cu0335 矢越栄吉
//-----------------------------------------

// インクルードガード
#pragma once

// インクルード
#include "CoreMinimal.h"
#include "CannonBallBase.h"
#include "CannonBallSpecial.generated.h"

// 前方宣言
class UParticleSystemComponent;
class APlayerCharacter;
class USoundBase;

UCLASS()
class BATTLEOFTHEPIRATES_API ACannonBallSpecial : public ACannonBallBase
{
	GENERATED_BODY()

public:
	// コンストラクタ
	ACannonBallSpecial();

private:
	// スペシャル攻撃の状態
	enum SPECIAL_STATE
	{
		SPECIAL_STATE_CHARGE,	// 溜め
		SPECIAL_STATE_MOVE,		// 移動
		SPECIAL_STATE_DESTROY,	// 破壊
	};

public:
	// 毎フレームの更新処理
	virtual void Tick(float DeltaTime) override;
	
private:
	// 移動処理
	virtual void UpdateMove(float _deltaTime);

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
	UPROPERTY(EditAnywhere, Category = "Sound")
	USoundBase* m_pChargeSound;						// 溜めるサウンド
	bool m_bChargeSound;							// サウンドを１度のみ再生するためのフラグ

	UPROPERTY(EditAnywhere, Category = "Sound")
	USoundBase* m_pFiringSound;						// 発射サウンド
	bool m_bFiringSound;							// サウンドを１度のみ再生するためのフラグ
	
	UPROPERTY(EditAnywhere, Category = "Particle")
	UParticleSystemComponent* m_particle;			// 弾のパーティクルクラスを指定

	UPROPERTY(EditAnywhere, Category = "Size")
	float m_maxSize;								// パーティクルの最大サイズ

	UPROPERTY(EditAnywhere, Category = "Size")
	float m_durationTime;							// パーティクルが最大になる時間

	UPROPERTY(EditAnywhere, Category = "DestroyTime")
	float m_destroyTime;							// 破壊されるまでにかかる時間

	float m_startSize;								// 初期サイズ

	float m_elapsedTime;							// 経過時間

	SPECIAL_STATE m_state;							// ステート管理

	bool m_bCanMove;								// 移動可能か

	APlayerCharacter* m_playerInstance;				// プレイヤーのインスタンスを保持するポインタ
};
