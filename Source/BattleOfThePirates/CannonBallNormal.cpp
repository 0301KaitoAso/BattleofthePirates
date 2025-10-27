//-----------------------------------------
// ファイル名		：CannonBallNormal.cpp
// 概要				：砲弾制御（ノーマル）
// 作成者			：23cu0335 矢越栄吉
//-----------------------------------------

// インクルード
#include "CannonBallNormal.h"
#include "BossEnemyShip.h"
#include "EnemyChara.h"
#include "BossEnemyShipBarrier.h"

// オーバーラップ接触し始めた時の処理
void ACannonBallNormal::OnOverlapBegin(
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

	// 雑魚船にオーバーラップした場合
	if (OtherActor->ActorHasTag("Enemy"))
	{
		// オーバーラップした敵にキャストする				
		if (AEnemyChara* pEnemyChara = Cast<AEnemyChara>(OtherActor))
		{
			// ダメージを与える
			pEnemyChara->TakeDamage(m_damage);
		}
		// 破壊する処理
		DestroyActor();
	}
	// ボス船にオーバーラップした場合
	else if (OtherActor->ActorHasTag("BossEnemy"))
	{
		// オーバーラップしたボスにキャストする
		if (ABossEnemyShip* pBossEnemyShip = Cast<ABossEnemyShip>(OtherActor))
		{
			// ダメージを与える
			pBossEnemyShip->TakeDamage(m_damage);
		}
		// 破壊する処理
		DestroyActor();
	}
	// 雑魚船のバリアにオーバーラップした場合
	else if (OtherActor->ActorHasTag("BossEnemyBarrier"))
	{
		// オーバーラップしたバリアにキャストする
		if (ABossEnemyShipBarrier* pBossEnemyShipBarrie = Cast<ABossEnemyShipBarrier>(OtherActor))
		{
			// ダメージを与える
			pBossEnemyShipBarrie->TakeDamage(m_damage);
		}
		// 破壊する処理
		DestroyActor();
	}
	// 床にオーバーラップした場合
	else if (OtherActor->ActorHasTag("Floor"))
	{
		// 破壊する処理
		DestroyActor();
	}
}