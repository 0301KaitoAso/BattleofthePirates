// Fill out your copyright notice in the Description page of Project Settings.


#include "TutorialManager.h"
#include "EnemyChara.h"
#include "GameManager.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
ATutorialManager::ATutorialManager()
	: bHasTransitioned(false)
	, NumberOfEnemiesToSpawn(4)
	, bEnemySpawn(false)
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ATutorialManager::BeginPlay()
{
	Super::BeginPlay();
	
	// 指定した数の敵をスポーン
	SpawnEnemies(NumberOfEnemiesToSpawn);
}

// Called every frame
void ATutorialManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 現在の敵キャラクターの数を取得
	TArray<AActor*> CurrentEnemies;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AEnemyChara::StaticClass(), CurrentEnemies);

	UE_LOG(LogTemp, Log, TEXT("CurrentEnemies.Num(): %d"), CurrentEnemies.Num());

	if (CurrentEnemies.Num() >= 0)
	{
		bEnemySpawn = true;
	}

	if (CurrentEnemies.Num() == 0 && !bHasTransitioned && bEnemySpawn)
	{
		LevelTransition();
		bHasTransitioned = true;
	}

}

void ATutorialManager::SpawnEnemies(int32 NumberToSpawn)
{
	for (int32 i = 0; i < NumberToSpawn; i++)
	{
		FVector SpawnLocation;
		FRotator SpawnRotation = FRotator::ZeroRotator; // スポーンの回転を初期化
		AActor* SpawnedEnemy = nullptr;

		if (SpawnPositions.Num() != 0)
		{
			SpawnLocation = SpawnPositions[i % SpawnPositions.Num()];
			SpawnedEnemy = GetWorld()->SpawnActor<AActor>(EnemyShipClass, SpawnLocation, SpawnRotation);
		}
	}
}

void ATutorialManager::LevelTransition()
{
	AGameManager* GameManager = Cast<AGameManager>(UGameplayStatics::GetActorOfClass(GetWorld(), AGameManager::StaticClass()));
	if (GameManager)
	{
		GameManager->StartLevelTransitionTimer(3.0f, "NEXT"); // 3秒後にレベル遷移を開始
	}
}

bool ATutorialManager::IsEnemyShipdown()
{
	return bHasTransitioned;
}

