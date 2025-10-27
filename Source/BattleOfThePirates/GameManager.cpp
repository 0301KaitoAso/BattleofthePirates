// Fill out your copyright notice in the Description page of Project Settings.


#include "GameManager.h"
#include "WaveManager.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "Blueprint/UserWidget.h" 


AGameManager::AGameManager()
//    :WaveManagerInstance(nullptr)
{
    // WaveManager クラスを指定
    //static ConstructorHelpers::FClassFinder<AWaveManager> WaveManagerBPClass(TEXT("/Game/Blueprints/WaveManagerBP")); // ブループリントパスに変更
    //if (WaveManagerBPClass.Class != nullptr)
    //{
    //    WaveManagerClass = WaveManagerBPClass.Class; // クラスを設定
    //}

}

void AGameManager::StartLevelTransitionTimer(float Delay, FName LevelName)
{
    PendingLevelTransition = LevelName;

    GetWorld()->GetTimerManager().SetTimer(LevelTransitionTimer, this, &AGameManager::HandleLevelTransition, Delay, false);
}

void AGameManager::HandleLevelTransition()
{
    TransitionToLevel(PendingLevelTransition);
}

void AGameManager::TransitionToLevel(FName LevelName)
{
    UGameplayStatics::OpenLevel(this, LevelName);
}


void AGameManager::BeginPlay()
{
    Super::BeginPlay();

    //if (WaveManagerClass)
    //{
    //    // WaveManager のインスタンスを生成
    //    WaveManagerInstance = GetWorld()->SpawnActor<AWaveManager>(WaveManagerClass, FVector::ZeroVector, FRotator::ZeroRotator);
    //}

   
}

