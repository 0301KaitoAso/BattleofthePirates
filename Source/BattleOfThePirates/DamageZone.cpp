// Fill out your copyright notice in the Description page of Project Settings.


#include "DamageZone.h"
#include "PlayerCharacter.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Actor.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h" 
#include "Blueprint/UserWidget.h"

// クラスメンバーとしてWeakActorを宣言する
TWeakObjectPtr<AActor> WeakActor = nullptr;

// コンストラクタ
ADamageZone::ADamageZone()
    : DamageAmount(1.0f)
    , DamageInterval(1.0f)
    , Radius(6000.0f)
    , bIsPlayerInZone(true)
    , TimeSinceLastDamage(0.0f)
{
    // Tick を有効にする
    PrimaryActorTick.bCanEverTick = true;

    // スフィアコリジョンを作成
    USphereComponent* SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
    SphereComponent->InitSphereRadius(Radius);
    SphereComponent->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
    RootComponent = SphereComponent;

    // オーバーラップイベントをバインド
    SphereComponent->OnComponentBeginOverlap.AddDynamic(this, &ADamageZone::OnOverlapBegin);
    SphereComponent->OnComponentEndOverlap.AddDynamic(this, &ADamageZone::OnOverlapEnd); 


}

// BeginPlayの中で、レベル遷移時のタイマークリア処理を追加
void ADamageZone::BeginPlay()
{
    Super::BeginPlay();


    // ウィジェットを生成
    if (DamageZoneWidgetClass)
    {
        DamageZoneWidget = CreateWidget<UUserWidget>(GetWorld(), DamageZoneWidgetClass);
        if (DamageZoneWidget)
        {
            DamageZoneWidget->AddToViewport(); // ウィジェットをビューポートに追加
            DamageZoneWidget->SetVisibility(ESlateVisibility::Hidden); // 初期状態で非表示
        }
    }
}

// 毎フレームの処理
void ADamageZone::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    //GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("OK"));

    if (!bIsPlayerInZone)
    {
        
        TimeSinceLastDamage += DeltaTime;
        if (TimeSinceLastDamage >= DamageInterval)
        {
            //GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("OK"));
            // プレイヤーキャラクターを取得するための配列
            TArray<AActor*> PlayerActors;
            UGameplayStatics::GetAllActorsOfClass(GetWorld(), APlayerCharacter::StaticClass(), PlayerActors);

            // 取得したプレイヤーアクターにダメージを与える
            for (AActor* Actor : PlayerActors)
            {
                if (Actor && Actor->ActorHasTag("Player"))
                {
                    AddDamage(Actor);
                }
            }

            TimeSinceLastDamage = 0.0f; // 時間リセット
        }
    }
}


// プレイヤーがエリアに入ったとき
void ADamageZone::OnOverlapBegin(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool  bFromSweep,
    const FHitResult& SweepResult)
{
    if (OtherActor && (OtherActor != this))
    {
        if (OtherActor->ActorHasTag("Player"))
        {
            // ウィジェットを非表示にする
            if (DamageZoneWidget)
            {
                DamageZoneWidget->SetVisibility(ESlateVisibility::Hidden);
            }

            bIsPlayerInZone = true; // プレイヤーがエリアに入った
            TimeSinceLastDamage = 0.0f; // ダメージ時間リセット
        }
    }
}

// プレイヤーがエリアから出たとき
void ADamageZone::OnOverlapEnd(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex)
{
    if (OtherActor && (OtherActor != this))
    {
        if (OtherActor->ActorHasTag("Player"))
        {
            // ウィジェットを表示する
            if (DamageZoneWidget)
            {
                DamageZoneWidget->SetVisibility(ESlateVisibility::Visible);
            }

            bIsPlayerInZone = false; // プレイヤーがエリアから出た
            TimeSinceLastDamage = 0.0f; // 時間リセット
        }
    }
}


// ダメージを与える関数
void ADamageZone::AddDamage(AActor* Target)
{
    APlayerCharacter* pPlayerCharacter = Cast<APlayerCharacter>(Target);
    if (pPlayerCharacter)
    {
        pPlayerCharacter->TakeDamage(DamageAmount);
    }
}


