// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TitleManager.generated.h"

UCLASS()
class BATTLEOFTHEPIRATES_API ATitleManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATitleManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// 【入力バインド】レベル遷移
	UFUNCTION(BlueprintCallable)
	void Level_Transition();

private:
	// SaveSubsystemの参照を保持する変数
	UPROPERTY()
	UGameLevelSave* GameLevelSaveSubsystem;

	// プレイヤーからの入力を受け取るための関数
	void SetupInputComponent();

	// 入力コンポーネント
	UInputComponent* InputComponent;

};
