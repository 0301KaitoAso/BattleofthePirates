// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TutorialManager.generated.h"

UCLASS()
class BATTLEOFTHEPIRATES_API ATutorialManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATutorialManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level")
	FName LevelName;

	// レベル遷移済みかどうかを示すフラグ
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category = "Level")
	bool bHasTransitioned;

	UFUNCTION(BlueprintCallable, Category = "Level")
	bool IsEnemyShipdown();

	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> EnemyShipClass; // 通常の敵船のクラス

	// スポーンする敵の数
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawn")
	int32 NumberOfEnemiesToSpawn;

	UPROPERTY(EditAnywhere)
	TArray<FVector> SpawnPositions; // 敵船のスポーン位置

	// スポーン処理
	void SpawnEnemies(int32 NumberToSpawn);

private:

	void LevelTransition();

	// エネミーがスポーンしているか
	bool bEnemySpawn;

};
