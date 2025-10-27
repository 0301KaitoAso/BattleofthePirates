//-----------------------------------------
// ファイル名		：EnemyCharacter.h
// 概要				：エネミーキャラクター制御
// 作成者			：23cu0138 山本緋色
//-----------------------------------------
#pragma once

#include "CoreMinimal.h"
#include "WaveManager.h"
//#include "RoamingPoint.h"
#include "GameFramework/Character.h"
#include "EnemyCharacter.generated.h"


UCLASS()
class BATTLEOFTHEPIRATES_API AEnemyCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AEnemyCharacter();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

public:
	// コンポーネント格納
	//UPROPERTY(EditAnywhere)
	//USceneComponent* m_pBaseComponent;				// ルートコンポーネント
	UPROPERTY(EditAnywhere)
	UCapsuleComponent* m_pCapsuleComponent;			// スフィアコリジョン
	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* m_pStaticMeshComponent;	// スタティックメッシュ

public:
	UPROPERTY(VisibleAnywhere, Category = "AI")
	class UPawnSensingComponent* PawnSensingComp;

	UFUNCTION()
	void OnSeePlayer(APawn* Pawn);

	//HP変化を外部から呼び出せる処理
	void TakeDamage(int _damage);

private:
	// 大砲を撃つための処理
	void FiringCannon();	

private:
	// ---------------------------------------------------------------------------
	// 大砲発射用
	// ---------------------------------------------------------------------------	
	UPROPERTY(EditAnywhere, Category = "Setup")
	TSubclassOf<class ACannonBallEnemy> m_cannonBallClass;	// 砲弾のクラスを指定

	FString name;

	UPROPERTY(EditAnywhere, Category = "Shooting")
	float m_firingInterval;				// 大砲発射の間隔
	float m_lastFiringTime;			    // 最後に大砲を発射した時間を格納	

	// ---------------------------------------------------------------------------
	// HP用
	// ---------------------------------------------------------------------------	
	UPROPERTY(EditDefaultsOnly, Category = "HP")
	int m_maxHP;			// 最大HP

	UPROPERTY(EditDefaultsOnly, Category = "HP")
	int m_currentHP;		// 現在のHP

public:
	UPROPERTY()
	AWaveManager* WaveManager;

};