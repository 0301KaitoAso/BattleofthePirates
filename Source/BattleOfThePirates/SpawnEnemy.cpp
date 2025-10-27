// Fill out your copyright notice in the Description page of Project Settings.


#include "SpawnEnemy.h"
#include "EnemyChara.h"
#include "Kismet/GameplayStatics.h"

// コンストラクタ
ASpawnEnemy::ASpawnEnemy()
    : SpawnInterval(2.0f)   // スポーン間隔を初期化(2秒ごとにスポーン)
    , SpawnTimer(0.0f)
    , MaxEnemies(25)
{
    PrimaryActorTick.bCanEverTick = true;
}

// BeginPlay
void ASpawnEnemy::BeginPlay()
{
    Super::BeginPlay();
}

// Tick
void ASpawnEnemy::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // スポーンタイマーを更新
    SpawnTimer += DeltaTime;

    // スポーン間隔を越えたら敵をスポーン
    if (SpawnTimer >= SpawnInterval)
    {
        SpawnEnemyCharacter();
        SpawnTimer = 0.0f; // タイマーをリセット
    }
}

// 敵キャラクターをスポーンする関数
void ASpawnEnemy::SpawnEnemyCharacter()
{
    // 現在の敵キャラクターの数を取得
    TArray<AActor*> CurrentEnemies;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), AEnemyChara::StaticClass(), CurrentEnemies);

    // 敵キャラクターの数が最大値以下の場合にスポーン
    if (CurrentEnemies.Num() < MaxEnemies)
    {
        // スポーン位置を取得
        FVector SpawnLocation = GetActorLocation();


        // 敵キャラクターをスポーン
        AEnemyChara* SpawnedEnemy = GetWorld()->SpawnActor<AEnemyChara>(EnemyClass, SpawnLocation, this->SpawnRotation);

        /*if (SpawnedEnemy)
        {
            UE_LOG(LogTemp, Warning, TEXT("敵がスポーンされました: %s"), *SpawnedEnemy->GetName());
        }*/
    }
}
