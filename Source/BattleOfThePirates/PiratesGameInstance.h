// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "GameLevelSave.h"
#include "PiratesGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEOFTHEPIRATES_API UPiratesGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
private:
	UGameLevelSave* m_GameLevelSave;

};
