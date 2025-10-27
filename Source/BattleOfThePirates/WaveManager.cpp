// Fill out your copyright notice in the Description page of Project Settings.


#include "WaveManager.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "EnemyCharacter.h"
#include "EnemyChara.h"


// Sets default values
AWaveManager::AWaveManager()
	:CurrentWave(1)
    ,CurrentEnemyCount(0)
    , bMovieStart(false)
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AWaveManager::BeginPlay()
{
	Super::BeginPlay();
	StartWave(); // ゲーム開始時に最初のウェーブを開始

}

// Called every frame
void AWaveManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	CheckEnemiesDefeated(); // 毎フレーム、敵が全滅したか確認

}

void AWaveManager::StartWave()
{
    // ウェーブが進むごとに敵船の数を増加
    //int32 NumberOfEnemies = 5 + (CurrentWave - 1) * 2;
    int32 NumberOfEnemies = 9;

    if (CurrentWave == 2 && !bMovieStart)
    {
        NumberOfEnemies = 5;

        SpawnEnemies(1, true); // ウェーブ3ではボス敵船をスポーン
        SpawnEnemies(NumberOfEnemies, false); // 通常の敵船をスポーン

        //ムービーを再生する
        bMovieStart = true;

    }
    else
    {
        SpawnEnemies(NumberOfEnemies, false); // 通常の敵船をスポーン
    }
    CurrentWave++; // 次のウェーブに進む
}

void AWaveManager::SpawnEnemies(int32 NumberOfEnemies, bool bIsBossWave)
{
    for (int32 i = 0; i < NumberOfEnemies; ++i)
    {
        FVector SpawnLocation;
        FRotator SpawnRotation = FRotator::ZeroRotator; // スポーンの回転を初期化

        AActor* SpawnedEnemy = nullptr;

        // ボス敵船か通常の敵船かでスポーンするクラスを選択
        if (bIsBossWave)
        {
            SpawnLocation = BossSpawnPositions[i % BossSpawnPositions.Num()];
            if (BossShipClass) {
                SpawnedEnemy = GetWorld()->SpawnActor<AActor>(BossShipClass, SpawnLocation, SpawnRotation);
            }
            

            bMovieStart = false;
        }
        else
        {
            if (CurrentWave == 1)
            {
                // 現在の敵船の数が6未満なら通常の敵船をスポーン
                if (CurrentEnemyCount < 6)
                {
                    SpawnLocation = SpawnPositions[i % SpawnPositions.Num()];
                    SpawnedEnemy = GetWorld()->SpawnActor<AActor>(EnemyShipClass, SpawnLocation, SpawnRotation);
                }
                // それ以外はEnemyShip2Classをスポーン
                else
                {
                    SpawnLocation = SpawnPositions2[(CurrentEnemyCount - 6) % SpawnPositions2.Num()]; // 敵船2のスポーン位置を取得
                    SpawnedEnemy = GetWorld()->SpawnActor<AActor>(EnemyShip2Class, SpawnLocation, SpawnRotation);
                }
            }
            //スポーンさせるのでWaveで敵が出るのを制限
            //else
            //{
            //    // 現在の敵船の数が6未満なら通常の敵船をスポーン
            //    if (CurrentEnemyCount < 3)
            //    {
            //        SpawnLocation = SpawnPositions[i % SpawnPositions.Num()];
            //        SpawnedEnemy = GetWorld()->SpawnActor<AActor>(EnemyShipClass, SpawnLocation, SpawnRotation);
            //    }
            //    // それ以外はEnemyShip2Classをスポーン
            //    else
            //    {
            //        SpawnLocation = SpawnPositions2[(CurrentEnemyCount - 3) % SpawnPositions2.Num()]; // 敵船2のスポーン位置を取得
            //        SpawnedEnemy = GetWorld()->SpawnActor<AActor>(EnemyShip2Class, SpawnLocation, SpawnRotation);
            //    }
            //}
        }

        CurrentEnemyCount++; // スポーンした敵船の数をカウント
    }
    
}

void AWaveManager::CheckEnemiesDefeated()
{
    // 敵船が全滅したら次のウェーブを開始
    if (CurrentEnemyCount <= 0)
    {
        StartWave(); // 次のウェーブを開始
    }
}

void AWaveManager::OnEnemyShipDestroyed()
{
    CurrentEnemyCount--; // 敵船が破壊されたらカウントを減らす
    CheckEnemiesDefeated(); // 敵船が全滅したか確認
}


