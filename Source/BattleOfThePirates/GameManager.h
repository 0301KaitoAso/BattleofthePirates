// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameManager.generated.h"

class UHealthBarWidget;

/**
 * 
 */
UCLASS()
class BATTLEOFTHEPIRATES_API AGameManager : public AGameModeBase
{
	GENERATED_BODY()

public:
    AGameManager();

protected:
    virtual void BeginPlay() override;

public:
    // レベル遷移を行う関数
    UFUNCTION(BlueprintCallable, Category = "Game")
    void TransitionToLevel(FName LevelName);

private:
    //UPROPERTY(EditAnywhere, Category = "Gameplay")
    //TSubclassOf<class AWaveManager> WaveManagerClass; // WaveManager クラスの参照

    // WaveManager のインスタンス
    //AWaveManager* WaveManagerInstance; 

public:
    UFUNCTION(BlueprintCallable)
    void StartLevelTransitionTimer(float Delay, FName LevelName);

private:
    void HandleLevelTransition();

    FTimerHandle LevelTransitionTimer; // レベル遷移用のタイマー

    FName PendingLevelTransition;

	
};
