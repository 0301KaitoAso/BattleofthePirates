// Fill out your copyright notice in the Description page of Project Settings.


#include "BossEnemyShipBarrier.h"

// Sets default values
ABossEnemyShipBarrier::ABossEnemyShipBarrier()
	: bIsDestroyed(false)
	, m_maxHP(3)
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ABossEnemyShipBarrier::BeginPlay()
{
	Super::BeginPlay();

	// 初期HPを最大HPに設定する
	m_currentHP = m_maxHP;
	
}

// Called every frame
void ABossEnemyShipBarrier::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ABossEnemyShipBarrier::TakeDamage(int _damage)
{
    // ダメージを受けていない時は実行しない
    if (_damage <= 0) { return; }

    // ダメージ分HPを減少させる
    m_currentHP -= _damage;

    // HPが負の値にならないように補正する
    // 第一引数：補正する変数
    // 第二引数：最小値
    // 第三引数：最大値
    m_currentHP = FMath::Clamp(m_currentHP, 0, m_maxHP);
    UE_LOG(LogTemp, Log, TEXT("m_currentHP: %d"), m_currentHP);

    // HPが0になったら自身を削除する
    if (m_currentHP <= 0)
    {
        bIsDestroyed = true; // バリアが壊れた

        Destroy();
    }
}

bool ABossEnemyShipBarrier::IsDestroyed() const
{
    return bIsDestroyed;
}

