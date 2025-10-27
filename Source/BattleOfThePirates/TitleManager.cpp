// Fill out your copyright notice in the Description page of Project Settings.


#include "TitleManager.h"
#include "GameLevelSave.h" 
#include "Kismet/GameplayStatics.h" 
#include "Components/InputComponent.h" 

// Sets default values
ATitleManager::ATitleManager()
{
    // Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = true;

    // InputComponentを自動的に作成（通常はこれで十分）
}

// Called when the game starts or when spawned
void ATitleManager::BeginPlay()
{
    Super::BeginPlay();

    // GameLevelSaveサブシステムを取得
    GameLevelSaveSubsystem = GetGameInstance()->GetSubsystem<UGameLevelSave>();

    // 入力を設定
    SetupInputComponent();

    // プレイヤーコントローラーを取得し、入力を有効にする
    APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
    if (PlayerController)
    {
        EnableInput(PlayerController);
    }
}

// Called every frame
void ATitleManager::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

// 入力バインドを設定する関数
void ATitleManager::SetupInputComponent()
{
    // このアクターは自動的にInputComponentを持つため、手動で作成する必要はありません。
    InputComponent = NewObject<UInputComponent>(this, UInputComponent::StaticClass());
    InputComponent->RegisterComponent(); // InputComponentを登録する

    // "TitleBotton" アクションが押されたときに Level_Transition を呼び出す
    InputComponent->BindAction("TitleBotton", IE_Pressed, this, &ATitleManager::Level_Transition);
}

void ATitleManager::Level_Transition()
{
    // 保存されたレベル名を取得
    FString LevelName = GameLevelSaveSubsystem->GetSavedLevelName();

    // レベル遷移を行う
    if (!LevelName.IsEmpty())
    {
        UGameplayStatics::OpenLevel(this, FName(*LevelName));
    }
}
