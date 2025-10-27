// Fill out your copyright notice in the Description page of Project Settings.


#include "CannonBallMeteor.h"
#include "PlayerCharacter.h"

//void ACannonBallMeteor::ReceiveDirection(FVector _direction)
//{
//
//}
//
//void ACannonBallMeteor::UpdateMove(float _deltaTime)
//{
//
//}
//
//// オーバーラップ接触し始めた時の処理
//void ACannonBallMeteor::OnOverlapBegin(
//	UPrimitiveComponent* OverlappedComponent,
//	AActor* OtherActor,
//	UPrimitiveComponent* OtherComp,
//	int32 OtherBodyIndex,
//	bool  bFromSweep,
//	const FHitResult& SweepResult
//)
//{
//	if (OtherActor->ActorHasTag("Player"))
//	{
//		// Overlapが呼ばれていたらログを表示する
//		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Hit"));
//
//		// オーバーラップした敵にキャストする
//		APlayerCharacter* pPlayerCharacter = Cast<APlayerCharacter>(OtherActor);
//
//		// ダメージを与える
//		if (pPlayerCharacter)
//		{
//			pPlayerCharacter->TakeDamage(m_damage);
//		}
//
//		// 破壊する処理
//		DestroyActor();
//	}
//	else if (OtherActor->ActorHasTag("Floor"))
//	{
//		// 破壊する処理
//		DestroyActor();
//	}
//}

// オーバーラップ接触し始めた時の処理
void ACannonBallMeteor::OnOverlapBegin(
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

		// オーバーラップした敵にキャストする
		APlayerCharacter* pPlayerCharacter = Cast<APlayerCharacter>(OtherActor);

		// ダメージを与える
		if (pPlayerCharacter)
		{
			pPlayerCharacter->TakeDamage(m_damage);
		}

		// 破壊する処理
		DestroyActor();
	}
	else if (OtherActor->ActorHasTag("Floor"))
	{
		// 破壊する処理
		DestroyActor();
	}
}
