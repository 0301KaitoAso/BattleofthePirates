// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SpawnEnemy.generated.h"

UCLASS()
class BATTLEOFTHEPIRATES_API ASpawnEnemy : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASpawnEnemy();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// 敵キャラクターをスポーンする関数
	void SpawnEnemyCharacter();

private:
	// スポーンする敵キャラクターのクラス
	UPROPERTY(EditAnywhere, Category = "Spawning")
	TSubclassOf<AEnemyChara> EnemyClass;

	// スポーン間隔（秒）
	UPROPERTY(EditAnywhere, Category = "Spawning")
	float SpawnInterval;

	// スポーンタイマー
	float SpawnTimer;

protected:

	// 最大敵キャラクター数
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawn Settings")
	int32 MaxEnemies;

	// スポーン時の回転を設定するための変数
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawn Settings")
	FRotator SpawnRotation;

};
