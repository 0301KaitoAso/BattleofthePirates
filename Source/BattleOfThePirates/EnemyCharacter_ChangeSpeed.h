//-----------------------------------------
// ファイル名		：EnemyCharacter_ChangeSpeed.h
// 概要				：エネミーのスピードを管理
// 作成者			：23cu0138 山本緋色
//-----------------------------------------
#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Services/BTService_BlackboardBase.h"
#include "EnemyCharacter_ChangeSpeed.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEOFTHEPIRATES_API UEnemyCharacter_ChangeSpeed : public UBTService_BlackboardBase
{
	GENERATED_BODY()
	
public:
	UEnemyCharacter_ChangeSpeed();
	virtual void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)override;
private:
	// プレイヤー速度
	// 走り時の速度の初期値は200
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI", meta = (AllowPrivateAccess = "yes"))
	float m_speed = 50.f;
};

