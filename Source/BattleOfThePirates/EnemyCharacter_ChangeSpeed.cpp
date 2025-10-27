//-----------------------------------------
// ファイル名		：EnemyCharacter_ChangeSpeed.h
// 概要				：エネミーのスピードを管理
// 作成者			：23cu0138 山本緋色
//-----------------------------------------
#include "EnemyCharacter_ChangeSpeed.h"
#include "EnemyCharacter_AIC.h"
#include "EnemyCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"

UEnemyCharacter_ChangeSpeed::UEnemyCharacter_ChangeSpeed()
{
	bNotifyBecomeRelevant = true;
	// BehaviorTreeのサービス欄に表示する名前
	NodeName = TEXT("Change Speed");
}

void UEnemyCharacter_ChangeSpeed::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::OnBecomeRelevant(OwnerComp, NodeMemory);
	if (AEnemyCharacter_AIC* AIC = Cast<AEnemyCharacter_AIC>(OwnerComp.GetAIOwner()))
	{
		if (AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(AIC->GetPawn()))
		{
			// Editorのサービス詳細で設定された速度を、敵キャラに設定
			Enemy->GetCharacterMovement()->MaxWalkSpeed = m_speed;
		}
	}
}