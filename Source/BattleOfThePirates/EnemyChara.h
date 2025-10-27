//----------------------------------------------------------
// ファイル名		：EnemyChara.h
// 概要				：敵キャラを制御するCharacterオブジェクト
// 作成者			：23CU0138 山本緋色
//----------------------------------------------------------

// インクルードガード
#pragma once

// インクルード
#include "CoreMinimal.h"
#include "WaveManager.h"
#include "GameFramework/Character.h"
#include "EnemyChara.generated.h"

// 前方宣言
class APlayerCharacter;

UCLASS()
class BATTLEOFTHEPIRATES_API AEnemyChara : public ACharacter
{
	GENERATED_BODY()

public:
	// コンストラクタ
	AEnemyChara();

protected:
	// ゲームスタート時、または生成時に呼ばれる処理
	virtual void BeginPlay() override;

public:
	// 毎フレームの更新処理
	virtual void Tick(float DeltaTime) override;

	// 各入力関係メソッドとのバインド処理
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

public:
	// 探索処理
	void UpdateSearch(float _deltaTime);

	// 追尾処理
	void UpdateChase(float _deltaTime);

	// 死亡処理
	void DeathEnemy(float _deltaTime);

	// 衝突判定
	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	// HP変化を外部から呼び出せる処理
	void TakeDamage(int _damage);

private:
	UPROPERTY()
	APlayerCharacter* m_pPlayerCharacter; // プレイヤーキャラクターのポインタ

	UPROPERTY(EditAnywhere, Category = "Search")
	float m_searchInterval; // 探索インターバル
	UPROPERTY(EditAnywhere, Category = "Chase")
	float m_chaseSpeed; // 通常時の追尾速度
	UPROPERTY(EditAnywhere, Category = "Chase")
	float m_chaseRotSpeed; // 追尾中キャラ回転速度
	UPROPERTY(EditAnywhere, Category = "Chase")
	float m_chaseStopTime; // 追尾停止時間
	UPROPERTY(EditAnywhere, Category = "Chase")
	float m_hitDamage; // ヒット時与えるダメージ量
	
	float m_searchIntervalCnt; // 探索時間カウント
	float m_chaseStopTimeCnt; // 追尾停止時間カウント
	float m_deathEnemyTimeCnt; // 死亡時間カウント

	bool m_bSearchResult; // 探索結果
	bool m_bChaseStop; // 追尾停止フラグ
	bool m_bHitRock; // 岩衝突フラグ
	bool m_bDeathEnemy; // 死亡フラグ

	FVector m_forwardVec; // 前方

	UPROPERTY(EditAnywhere)
	float RaycastDistance = 50.0f;
	UPROPERTY(EditAnywhere)
	float RaycastWidth = 10.0f; // レイの幅

private:
	// 大砲を撃つための処理
	void FiringCannon();

private:
	UPROPERTY(EditAnywhere, Category = "Explosion")
	TSubclassOf<AActor> m_explosion;				// 爆発エフェクト・サウンド

	APlayerCharacter* m_playerInstance;				// プレイヤーのインスタンスを保持するポインタ

	// ---------------------------------------------------------------------------
	// 大砲発射用
	// ---------------------------------------------------------------------------	
	UPROPERTY(EditAnywhere, Category = "Setup")
	TSubclassOf<class ACannonBallEnemy> m_cannonBallClass;	// 砲弾のクラスを指定

	//UPROPERTY(EditAnywhere, Category = "Setup")
	//TSubclassOf<class ACannonBallHoming> m_cannonBallHomingClass;	// 砲弾のクラスを指定

	FString name;

	FTimerHandle AttackTimer; // 攻撃間隔タイマー
	void StartRandomTimer();

	UPROPERTY(EditAnywhere, Category = "Shooting")
	float m_firingInterval;				// 大砲発射の間隔
	float m_lastFiringTime;			    // 最後に大砲を発射した時間を格納	

	// ---------------------------------------------------------------------------
	// HP用
	// ---------------------------------------------------------------------------	
	UPROPERTY(EditDefaultsOnly, Category = "HP")
	float m_maxHP;			// 最大HP

	UPROPERTY(EditDefaultsOnly, Category = "HP")
	float m_currentHP;		// 現在のHP

public:
	UPROPERTY()
	AWaveManager* WaveManager;

/*
public:
	UPROPERTY(EditAnywhere, Category = "Component")
	USceneComponent* m_pBaseComponent;				// ベースコンポーネント

	UPROPERTY(EditAnywhere, Category = "Component")
	UCapsuleComponent* m_pCapsuleComponent;			// カプセルコリジョン

	UPROPERTY(EditAnywhere, Category = "Component")
	UStaticMeshComponent* m_pStaticMeshComponent;	// スタティックメッシュ
	*/
};