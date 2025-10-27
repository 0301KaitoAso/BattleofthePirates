// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameLevelSave.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEOFTHEPIRATES_API UGameLevelSave : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UGameLevelSave();

	// ƒŒƒxƒ‹–¼‚ğ•Û‘¶‚·‚éŠÖ”
	void SaveLevelName(const FString& LevelName);

	// •Û‘¶‚³‚ê‚½ƒŒƒxƒ‹–¼‚ğæ“¾‚·‚éŠÖ”
	FString GetSavedLevelName() const;

private:
	// •Û‘¶‚·‚éƒŒƒxƒ‹–¼
	FString SavedLevelName;
	
};
