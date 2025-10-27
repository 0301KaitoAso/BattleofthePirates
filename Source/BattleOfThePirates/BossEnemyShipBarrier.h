// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BossEnemyShipBarrier.generated.h"

UCLASS()
class BATTLEOFTHEPIRATES_API ABossEnemyShipBarrier : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABossEnemyShipBarrier();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

    // ダメージを受ける処理
    void TakeDamage(int Damage);

    // バリアが破壊されたかどうかのチェック
    bool IsDestroyed() const;

private:
	UPROPERTY(EditDefaultsOnly, Category = "HP")
	int m_maxHP;			// 最大HP

	UPROPERTY(EditDefaultsOnly, Category = "HP")
	int m_currentHP;		// 現在のHP

    // バリアの状態
    bool bIsDestroyed;

};
