//-----------------------------------------
// ファイル名		：CannonBallSpecial.cpp
// 概要				：スペシャル攻撃制御
// 作成者			：23cu0335 矢越栄吉
//-----------------------------------------

// インクルード
#include "CannonBallSpecial.h"
#include "Particles/ParticleSystemComponent.h"
#include "PlayerCharacter.h"
#include "BossEnemyShip.h"
#include "EnemyChara.h"
#include "BossEnemyShipBarrier.h"
#include <Kismet/GameplayStatics.h>

// コンストラクタ
ACannonBallSpecial::ACannonBallSpecial()
	: m_pChargeSound(nullptr)
	, m_bChargeSound(false)
	, m_pFiringSound(nullptr)
	, m_bFiringSound(false)
	, m_particle(nullptr)
	, m_maxSize(5.f)
	, m_durationTime(2.f)
	, m_destroyTime(2.f)
	, m_startSize(0.1f)
	, m_elapsedTime(0.f)
	, m_state(SPECIAL_STATE_CHARGE)
	, m_bCanMove(false)
	, m_playerInstance(nullptr)
{
	// パーティクルを生成
	m_particle = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("m_particleComponent"));
	// ルートコンポーネントににアタッチ
	if (m_particle)
	{
		m_particle->SetupAttachment(RootComponent);
	}

	// プレイヤークラスのインスタンス
	m_playerInstance = Cast<APlayerCharacter>(UGameplayStatics::GetActorOfClass(GetWorld(), APlayerCharacter::StaticClass()));
}

// 毎フレームの更新処理
void ACannonBallSpecial::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 時間を計測
	m_elapsedTime += DeltaTime;

	// ステート管理
	switch (m_state)
	{
	// 溜め状態
	case ACannonBallSpecial::SPECIAL_STATE_CHARGE:
	{
		// サイズを計算する
		float currentSize = FMath::Lerp(m_startSize, m_maxSize, m_elapsedTime / m_durationTime);

		// パーティクルコンポーネントのサイズを設定
		if (m_particle)
		{
			m_particle->SetRelativeScale3D(FVector(currentSize));
		}

		// 最大サイズになったら
		if (currentSize >= m_maxSize)
		{
			// 移動状態にする
			m_state = SPECIAL_STATE_MOVE;
			// 移動可能にする
			m_bCanMove = true;
		}

		// 一度のみ発射のサウンドを再生
		if (m_pChargeSound && !m_bChargeSound)
		{
			UGameplayStatics::PlaySoundAtLocation(this, m_pChargeSound, GetActorLocation());
			m_bChargeSound = true;
		}

		break;
	}
	// 移動状態
	case ACannonBallSpecial::SPECIAL_STATE_MOVE:
	{
		// 移動可能の場合
		if (m_bCanMove)
		{
			// 砲弾を前に進める
			const FVector NewLocation = m_direction * m_speed * DeltaTime;
			AddActorLocalOffset(NewLocation);
		}

		// 破壊までにかかる時間が経過したら
		if (m_elapsedTime >= m_durationTime + m_destroyTime)
		{
			// 破壊する
			m_state = SPECIAL_STATE_DESTROY;
		}

		// 一度のみ発射のサウンドを再生
		if (m_pFiringSound && !m_bFiringSound)
		{
			UGameplayStatics::PlaySoundAtLocation(this, m_pFiringSound, GetActorLocation());
			m_bFiringSound = true;
		}

		break;
	}
	// 破壊
	case ACannonBallSpecial::SPECIAL_STATE_DESTROY:
	{
		// プレイヤーに攻撃終了を伝える
		if (m_playerInstance)
		{
			m_playerInstance->TakeFinishSpecialAttck();
		}
		
		// 自身を破壊
		Destroy();
		
		break;
	}
	}
}

// 移動処理
void ACannonBallSpecial::UpdateMove(float _deltaTime)
{
	// 勝手に移動させない
}

// オーバーラップ接触し始めた時の処理
void ACannonBallSpecial::OnOverlapBegin(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool  bFromSweep,
	const FHitResult& SweepResult
)
{
	// NULLなら実行しない
	if (!OtherActor) { return; }
	// 移動可能なら実行
	//if (!m_bCanMove) { return; }

	// 雑魚船にオーバーラップした場合
	if (OtherActor->ActorHasTag("Enemy"))
	{
		// オーバーラップした敵にキャストする				
		if (AEnemyChara* pEnemyChara = Cast<AEnemyChara>(OtherActor))
		{
			// ダメージを与える
			pEnemyChara->TakeDamage(m_damage);

			// 爆発エフェクト・サウンドを表示
			if (m_explosion)
			{
				FVector currentLocation = GetActorLocation();
				AActor* pExplosion = GetWorld()->SpawnActor<AActor>(m_explosion, currentLocation, FRotator::ZeroRotator);
			}
		}
	}
	// ボス船にオーバーラップした場合
	else if (OtherActor->ActorHasTag("BossEnemy"))
	{
		// オーバーラップしたボスにキャストする
		if (ABossEnemyShip* pBossEnemyShip = Cast<ABossEnemyShip>(OtherActor))
		{
			// ダメージを与える
			pBossEnemyShip->TakeDamage(m_damage);

			// 爆発エフェクト・サウンドを表示
			if (m_explosion)
			{
				FVector currentLocation = GetActorLocation();
				AActor* pExplosion = GetWorld()->SpawnActor<AActor>(m_explosion, currentLocation, FRotator::ZeroRotator);
			}
		}
	}
	// 雑魚船のバリアにオーバーラップした場合
	else if (OtherActor->ActorHasTag("BossEnemyBarrier"))
	{
		// オーバーラップしたバリアにキャストする
		if (ABossEnemyShipBarrier* pBossEnemyShipBarrie = Cast<ABossEnemyShipBarrier>(OtherActor))
		{
			// ダメージを与える
			pBossEnemyShipBarrie->TakeDamage(m_damage);

			// 爆発エフェクト・サウンドを表示
			if (m_explosion)
			{
				FVector currentLocation = GetActorLocation();
				AActor* pExplosion = GetWorld()->SpawnActor<AActor>(m_explosion, currentLocation, FRotator::ZeroRotator);
			}
		}
	}
}