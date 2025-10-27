// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameLevelSave.h"
#include "BossEnemyShipBarrier.h"
#include "BossEnemyShip.generated.h"

// 前方宣言
class APlayerCharacter; // プレイヤーキャラクターのクラス
class AEnemyChara; // エネミーキャラクターのクラス


UCLASS()
class BATTLEOFTHEPIRATES_API ABossEnemyShip : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABossEnemyShip();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	//--------------------------------------------------------
	// 移動用
	//--------------------------------------------------------
private:

	APlayerCharacter* m_pPlayerCharacter; // プレイヤーキャラクターのポインタ

	// ボス船の移動処理を実行
	void handleMovement(float DeltaTime);

	// 円周上のターゲット位置を更新
	void refreshTargetPositions();

	// 指定された位置を除外してランダムなワープ位置を選択
	FVector selectRandomWarpLocation(FVector currentLocation, const TArray<FVector>& excludedLocations);

	// ボス船の移動速度
	UPROPERTY(EditAnywhere, Category = "Movement")
	float m_moveSpeed;

	// ターゲット位置が配置される円の半径
	UPROPERTY(EditAnywhere, Category = "Movement")
	float m_circleRadius;

	// ターゲット位置の配列
	TArray<FVector> m_targetPositions;

	// 現在のターゲット位置
	FVector m_currentTarget;

	// 配列内の現在のターゲット位置のインデックス
	int32 m_currentTargetIndex;

	// ボス船が現在ワープ中かどうかのフラグ
	bool m_isWarping;

	// ボス船がターゲットに向かって直進中かどうかのフラグ
	bool m_isMovingStraight;

	// ワープ後の直進ターゲット位置
	FVector m_straightTargetAfterWarp;

	// ワープ後の反対側のターゲット位置を計算
	FVector getOppositeTarget(FVector warpLocation);

	// ワープ後の直進ターゲット位置を設定
	void setStraightTarget(FVector warpLocation);

	// 最後に訪れたターゲット位置
	FVector m_lastVisitedTarget;

	// 中心を通る移動のフラグ
	bool m_isMovingToCenter;

	// 中心位置
	FVector m_centerLocation;

	// 次のターゲット位置
	FVector m_nextTarget;

public:
	// 衝突判定
	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	// レイキャストによる敵判定を行う
	void CheckForEnemiesWithRaycast();


private:
	bool m_bDeathEnemy; // 死亡フラグ

private:

	// タイマー用ハンドル
	FTimerHandle FireTimerHandle;

	// 攻撃間隔
	float FireRate;

private:

	// ランダムメテオスポーン用のタイマー
	FTimerHandle MeteorSpawnTimer; 

	// 現在のランダムメテオカウント
	int32 CurrentMeteorCount; 

	// 単一のランダムメテオをスポーンするメソッド
	void SpawnMeteor(); 

	// メテオ攻撃処理
	void MeteorAttack();

	//ランダムメテオ攻撃処理
	void RandomMeteorAttack();

	// プレイヤーの位置を取得
	FVector GetPlayerLocation() const;

	// プレイヤーの前方ベクトルを取得
	FVector GetPlayerForwardVector() const;


	// プロパティ
	UPROPERTY(EditAnywhere, Category = "Meteor")
	float AttackCooldown; // 攻撃のクールタイム

	UPROPERTY(EditAnywhere, Category = "Meteor")
	float MeteorSpawnHeight; // メテオの出現高さ

	UPROPERTY(EditAnywhere, Category = "Meteor")
	float MeteoForward; // 弾の出現位置を前にずらせる

	UPROPERTY(EditAnywhere, Category = "Meteor")
	TSubclassOf<AActor> MeteorClass; // メテオのクラス

	UPROPERTY(EditAnywhere, Category = "Meteor")
	TSubclassOf<AActor> CircleClass; // サークルのクラス

	FTimerHandle AttackTimer2; // 攻撃用のタイマー


	// メテオの個数
	UPROPERTY(EditAnywhere, Category = "Meteor")
	int32 MeteorCount; // スポーンさせるランダムメテオの個数

	// 円の半径
	UPROPERTY(EditAnywhere, Category = "Meteor")
	float MeteorSpawnRadius; // ランダムメテオのスポーン半径

	// メテオのスポーン間隔
	UPROPERTY(EditAnywhere, Category = "Meteor")
	float MeteorSpawnInterval; // ランダムメテオのスポーン間隔

	// プレイヤー前方のオフセット距離
	UPROPERTY(EditAnywhere, Category = "Meteor")
	float ForwardOffsetDistance; // プレイヤーの前方にスポーンするオフセットの距離

	// メテオ落下のサウンドを格納
	UPROPERTY(EditAnywhere, Category = "Meteor")
	USoundBase* m_meteorAttackSound;

	UFUNCTION()
	void PrepareMeteorAttack(); // メテオ攻撃準備関数の宣言

public:
	//ホーミング攻撃処理
	void FireCannon();

	//HP変化を外部から呼び出せる処理
	void TakeDamage(int _damage);

private:

	// 大砲の弾のクラス
	UPROPERTY(EditAnywhere, Category = "Attack")
	TSubclassOf<class ACannonBallHoming> CannonBallHomingClass; // ホーミング弾のクラス

	// 攻撃の間隔
	UPROPERTY(EditAnywhere, Category = "Attack")
	float HomingFireRate; // 攻撃速度

	// タイマー用
	FTimerHandle AttackHomingTimer; // タイマー管理用



	UPROPERTY(EditAnywhere, Category = "Explosion")
	TSubclassOf<AActor> m_explosion;				// 爆発エフェクト・サウンド

	FTimerHandle AttackTimer; // 攻撃用のタイマー

public:
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category = "HP")
	float m_currentHP;		// 現在のHP

	UPROPERTY(EditDefaultsOnly, Category = "HP")
	float m_maxHP;			// 最大HP

private:
	// バリアのインスタンス
	ABossEnemyShipBarrier* BarrierInstance; 

	// バリアが壊れたかどうかのチェック
	bool IsBarrierDestroyed() const;

	//----------------------------------------------------------------------------
	// レベル遷移用
	//----------------------------------------------------------------------------

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level")
	FString LevelName;

	UFUNCTION(BlueprintCallable, Category = "Level")
	bool IsEnemydown();

private:
	// レベル遷移済みかどうかを示すフラグ
	bool bHasTransitioned;

	UGameLevelSave* LevelSaveSystem;

private:

	bool bHasEffectShown; // エフェクトを表示したかどうかのフラグ

	UPROPERTY(EditAnywhere, Category = "Effects")
	TSubclassOf<AActor> DamageEffectBP; // エフェクト用のActorのブループリントクラス

	AActor* DamageEffectActor; // エフェクトのアクター

	void ShowEffect(); // エフェクトを表示するメソッド
	void HideEffect(); // エフェクトを非表示にするメソッド

};

