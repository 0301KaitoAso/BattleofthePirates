//-----------------------------------------
// ファイル名		：EnemyCharacter_AIC.h
// 概要				：エネミーキャラクターのAIコントローラー
// 作成者			：23cu0138 山本緋色
//-----------------------------------------

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "PlayerCharacter.h"
#include "EnemyCharacter_AIC.generated.h"

UCLASS()
class BATTLEOFTHEPIRATES_API AEnemyCharacter_AIC : public AAIController
{
	GENERATED_BODY()

public:
	AEnemyCharacter_AIC(const class FObjectInitializer& ObjectInitializer);

public:
	// プレイヤーキーをセットする
	void SetPlayerKey(APawn* player);

	UFUNCTION()
	APlayerCharacter* GetPlayerKey();
	// ビヘイビアツリー格納
	UPROPERTY()
	UBehaviorTreeComponent* m_pBehaviorComp;
	// ブラックボード格納
	UPROPERTY()
	UBlackboardComponent* m_pBlackboardComp;
	// プレイヤーキー
	UPROPERTY(EditDefaultsOnly, Category = AI)
	FName m_PlayerKeyName;

protected:
	// AIControllerのPawn所持
	virtual void OnPossess(class APawn* InPawn) override;

	// AIControllerのPawn所持解除
	virtual void OnUnPossess() override;

	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = AI)
	class UBehaviorTree* BehaviorTree;

	FORCEINLINE UBehaviorTreeComponent* GetBehaviorComp() const { return m_pBehaviorComp; }
	FORCEINLINE UBlackboardComponent* GetBlackboardComp() const { return m_pBlackboardComp; }
};