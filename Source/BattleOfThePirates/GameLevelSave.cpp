// Fill out your copyright notice in the Description page of Project Settings.


#include "GameLevelSave.h"

UGameLevelSave::UGameLevelSave()
	: SavedLevelName("Stage1")
{
	//GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red,(SavedLevelName));
}

void UGameLevelSave::SaveLevelName(const FString& LevelName)
{
	SavedLevelName = LevelName;
	//GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, (SavedLevelName));
}

FString UGameLevelSave::GetSavedLevelName() const
{
	return SavedLevelName;
}