// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WaveManager.generated.h"

UCLASS()
class BATTLEOFTHEPIRATES_API AWaveManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWaveManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void StartWave(); // 新しいウェーブを開始する関数
	void CheckEnemiesDefeated(); // 敵船が全滅したか確認する関数

private:
	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> EnemyShipClass; // 通常の敵船のクラス

	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> EnemyShip2Class; // 通常の敵船2のクラス

	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> BossShipClass; // ボス敵船のクラス

	UPROPERTY(EditAnywhere)
	TArray<FVector> SpawnPositions; // 敵船のスポーン位置

	UPROPERTY(EditAnywhere)
	TArray<FVector> SpawnPositions2; // 敵船2のスポーン位置

	UPROPERTY(EditAnywhere)
	TArray<FVector> BossSpawnPositions; // ボス敵船のスポーン位置

	int32 CurrentWave; // 現在のウェーブ番号
	int32 CurrentEnemyCount; // 現在スポーンしている敵船の数

	void SpawnEnemies(int32 NumberOfEnemies, bool bIsBossWave = false); // 敵船をスポーンする関数

public:
	void OnEnemyShipDestroyed(); // 敵船が破壊されたときの処理を行う関数

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Movie")
	bool bMovieStart;	// ムービーを再生するかどうか

};
