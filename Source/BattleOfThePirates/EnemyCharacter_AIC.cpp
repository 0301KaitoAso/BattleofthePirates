//-----------------------------------------
// ファイル名		：EnemyCharacter_AIC.cpp
// 概要				：エネミーキャラクターのAIコントローラー
// 作成者			：23cu0138 山本緋色
//-----------------------------------------

#include "EnemyCharacter_AIC.h"
#include "UObject/ConstructorHelpers.h"

AEnemyCharacter_AIC::AEnemyCharacter_AIC(const class FObjectInitializer& ObjectInitializer)
{
	// ビヘイビアツリーとブラックボードのセット
	m_pBehaviorComp = ObjectInitializer.CreateDefaultSubobject<UBehaviorTreeComponent>(this, TEXT("BehaviorComp"));
	m_pBlackboardComp = ObjectInitializer.CreateDefaultSubobject<UBlackboardComponent>(this, TEXT("BlackboardComp"));

	// 作成したビヘイビアツリーを設定
	ConstructorHelpers::FObjectFinder<UBehaviorTree> BTFinder(TEXT("/Game/Enemy/BT_Enemy.BT_Enemy"));
	BehaviorTree = BTFinder.Object;

	// プレイヤーキーの設定
	m_PlayerKeyName = "Player";
}

void AEnemyCharacter_AIC::BeginPlay()
{
	Super::BeginPlay();
}

void AEnemyCharacter_AIC::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	// AIControllerがPawn所持した際にBBとBTを使用
	m_pBlackboardComp->InitializeBlackboard(*BehaviorTree->BlackboardAsset);
	m_pBehaviorComp->StartTree(*BehaviorTree);
}

void AEnemyCharacter_AIC::OnUnPossess()
{
	Super::OnUnPossess();
	m_pBehaviorComp->StopTree();
}

void AEnemyCharacter_AIC::SetPlayerKey(APawn* player)
{
	ensure(m_pBlackboardComp);

	// 発見時にブラックボードに作成したフラグをたてる
	//FName SeeKeyName = "bFindPlayer";
	//BlackboardComp->SetValueAsBool(SeeKeyName, true);

	// ブラックボードで作成したPlayerというキーにプレイヤー情報を入れる
	m_pBlackboardComp->SetValueAsObject(m_PlayerKeyName, player);
}

APlayerCharacter* AEnemyCharacter_AIC::GetPlayerKey()
{
	ensure(m_pBlackboardComp);

	return Cast<APlayerCharacter>(m_pBlackboardComp->GetValueAsObject(m_PlayerKeyName));
}
