// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Blueprint/UserWidget.h"
#include "DamageZone.generated.h"

UCLASS()
class BATTLEOFTHEPIRATES_API ADamageZone : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADamageZone();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
    // 毎フレームの処理
    virtual void Tick(float DeltaTime) override;

     // プレイヤーがこの範囲に入ったかどうかをチェック
    UFUNCTION()
    void OnOverlapBegin(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool  bFromSweep,
        const FHitResult& SweepResult
    );


    // プレイヤーがこの範囲から出たときの処理
    UFUNCTION()
    void OnOverlapEnd(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex
    );

private:
    // 円の半径
    UPROPERTY(EditAnywhere, Category = "Damage Zone")
    float Radius;

    // ダメージ量
    UPROPERTY(EditAnywhere, Category = "Damage Zone")
    float DamageAmount;

    // ダメージを与えるインターバル（秒）
    UPROPERTY(EditAnywhere, Category = "Damage Zone")
    float DamageInterval; // ダメージを与える間隔

    // プレイヤーがエリア内にいるかどうかのフラグ
    bool bIsPlayerInZone;

    // 時間計測用
    float TimeSinceLastDamage;

    // ダメージを与える関数
    void AddDamage(AActor* Target);
    // ウィジェットクラス
    UPROPERTY(EditAnywhere, Category = "UI")
    TSubclassOf<UUserWidget> DamageZoneWidgetClass; // ウィジェットのクラスを指定

    UUserWidget* DamageZoneWidget; // ウィジェットのインスタンス

};
