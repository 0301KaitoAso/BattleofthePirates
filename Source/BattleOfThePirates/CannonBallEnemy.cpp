//-----------------------------------------
// ファイル名		：CannonBallEnemy.cpp
// 概要				：砲弾制御（ノーマル）
// 作成者			：23cu0335 矢越栄吉
//-----------------------------------------

// インクルード
#include "CannonBallEnemy.h"
#include "BossEnemyShip.h"
#include "EnemyChara.h"
#include "BossEnemyShipBarrier.h"
#include "PlayerCharacter.h"
#include "EnemyCharacter.h"
#include "Kismet/GameplayStatics.h"

// オーバーラップ接触し始めた時の処理
void ACannonBallEnemy::OnOverlapBegin(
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
        OtherActor->ActorHasTag("SpecialAttck") ||
        OtherActor->ActorHasTag("Floor"))
	{
		// 破壊する処理
		DestroyActor();
	}
}