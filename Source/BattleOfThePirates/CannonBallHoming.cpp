// Fill out your copyright notice in the Description page of Project Settings.


#include "CannonBallHoming.h"
#include "PlayerCharacter.h"
#include "Kismet/GameplayStatics.h"

ACannonBallHoming::ACannonBallHoming()
    : HomingStrength(0.1f) // ホーミングの強さを設定（小さい値でゆるいホーミング）
    , Lifetime(3.0f) // 砲弾の生存時間を5秒に設定
{
}

void ACannonBallHoming::BeginPlay()
{
    Super::BeginPlay();

    // タイマーを設定し、指定時間後にDestroyCannonBallを呼び出す
    GetWorld()->GetTimerManager().SetTimer(LifetimeTimer, this, &ACannonBallHoming::DestroyCannonBall, Lifetime, false);
}


void ACannonBallHoming::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // プレイヤーの位置を取得
    APlayerCharacter* Player = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
    if (Player)
    {
        TargetLocation = Player->GetActorLocation(); // プレイヤーの位置を取得
    }

    // ホーミング処理
    FVector DirectionToTarget = (TargetLocation - GetActorLocation()).GetSafeNormal(); // プレイヤーへの方向を計算
    m_direction = FMath::Lerp(m_direction, DirectionToTarget, HomingStrength); // 既存の方向とターゲット方向を補間

    // 移動処理
    UpdateMove(DeltaTime);
}

void ACannonBallHoming::SetDirection(FVector NewDirection)
{
    m_direction = NewDirection.GetSafeNormal(); // 新しい方向を設定し、正規化
}

void ACannonBallHoming::SetTarget(FVector NewTarget)
{
    // 新しいターゲット位置を設定する
    TargetLocation = NewTarget;
}

void ACannonBallHoming::DestroyCannonBall()
{
    // 破壊する処理
    DestroyActor();
}

// オーバーラップ接触し始めた時の処理
void ACannonBallHoming::OnOverlapBegin(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool  bFromSweep,
    const FHitResult& SweepResult
)
{
    if (OtherActor->ActorHasTag("Player"))
    {
        // Overlapが呼ばれていたらログを表示する
        //GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Hit"));

        // オーバーラップしたプレイヤーにキャストする
        APlayerCharacter* pPlayerCharacter = Cast<APlayerCharacter>(OtherActor);

        if (pPlayerCharacter)
        {
            // 横に当たった場合
            if (OtherComp->ComponentHasTag("PlayerSide"))
            {
                // ダメージ倍率を変更
                m_damageMultiplier = 2.f;

                // ダメージを与える
                pPlayerCharacter->TakeDamage(m_damage * m_damageMultiplier);
                // 破壊する処理
                DestroyActor();
            }
            // 前か後ろに当たった場合
            else if (OtherComp->ComponentHasTag("PlayerFrontBack"))
            {
                // ダメージを与える
                pPlayerCharacter->TakeDamage(m_damage);
                // 破壊する処理
                DestroyActor();
            }
        }       
    }
    else if (
        OtherActor->ActorHasTag("CannonBallNormal") || 
        OtherActor->ActorHasTag("SpecialAttck") ||
        OtherActor->ActorHasTag("Floor")
        )
    {
        // 破壊する処理
        DestroyActor();
    }
}