//-----------------------------------------
// ファイル名		：EnemyCharacter.cpp
// 概要				：エネミーキャラクター制御
// 作成者			：23cu0138 山本緋色
//-----------------------------------------

#include "EnemyCharacter.h"
#include "Perception/PawnSensingComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "PlayerCharacter.h"
#include "EnemyCharacter_AIC.h"
#include "CannonBallEnemy.h"
#include "Kismet/GameplayStatics.h" // UGameplayStatics をインクルード
#include "Components/CapsuleComponent.h"

AEnemyCharacter::AEnemyCharacter()
	: m_cannonBallClass(NULL)
	, m_firingInterval(0.5f)
	, m_lastFiringTime(0.0f)
	, m_maxHP(3)
{
	PrimaryActorTick.bCanEverTick = true;

	PawnSensingComp = CreateDefaultSubobject<UPawnSensingComponent>(TEXT("PawnSensingComp"));

	// 視野
	PawnSensingComp->SetPeripheralVisionAngle(60.f);
	// 見える範囲
	PawnSensingComp->SightRadius = 10000;
	PawnSensingComp->OnSeePawn.AddDynamic(this, &AEnemyCharacter::OnSeePlayer);


	// 生成
	//m_pBaseComponent = CreateDefaultSubobject<USceneComponent>(TEXT("m_pBaseComponent"));
	// ルートコンポーネントにする
	//RootComponent = m_pBaseComponent;

	// スフィアコリジョンを生成
	m_pCapsuleComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("m_pShereComponent"));
	// ルートコンポーネントににアタッチ
	m_pCapsuleComponent->SetupAttachment(RootComponent);

	// メッシュを生成
	m_pStaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("m_pStaticMeshComponent"));
	// ルートコンポーネントににアタッチ
	m_pStaticMeshComponent->SetupAttachment(RootComponent);


}

// ゲームスタート時、または生成時に呼ばれる
void AEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	// WaveManagerのインスタンスを取得
	TArray<AActor*> WaveManagers;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AWaveManager::StaticClass(), WaveManagers);

	if (WaveManagers.Num() > 0)
	{
		WaveManager = Cast<AWaveManager>(WaveManagers[0]); // 最初のWaveManagerを取得
	}


	// 初期HPを最大HPに設定する
	m_currentHP = m_maxHP;
}

// 毎フレームの更新処理
void AEnemyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AEnemyCharacter::OnSeePlayer(APawn* Pawn)
{
	AEnemyCharacter_AIC* AIController = Cast<AEnemyCharacter_AIC>(GetController());
	// プレイヤー
	APlayerCharacter* player = Cast<APlayerCharacter>(Pawn);

	if (AIController && player)
	{
		// AIControllerにプレイヤー情報を設定
		AIController->SetPlayerKey(player);
	}

	// 視野に入ったら画面に"See"と表示
	//UKismetSystemLibrary::PrintString(this, "See", true, true, FColor::Blue, 2.f);
	//FiringCannon();
}

// 大砲を撃つための関数
void AEnemyCharacter::FiringCannon()
{
	// 現在の時間をチェックして、撃てるかどうかを確認
	//if (GetWorld()->GetTimeSeconds() < m_firingInterval + m_lastFiringTime) { return; }

	// 撃った時間を更新
	//m_lastFiringTime = GetWorld()->GetTimeSeconds();

	if (m_cannonBallClass)
	{
		// 発射位置と向きを格納
		FVector spawnLocation;
		FRotator spawnRotation;

		// 前方に発射位置と向きを設定
		spawnLocation = GetActorLocation() + GetActorForwardVector() * 100.0f;
		spawnRotation = GetActorRotation();

		FRotator a;

		// 砲弾をスポーン
		// 第一引数：スポーンするアクター
		// 第二引数：発射位置
		// 第三引数：発射向き
		ACannonBallEnemy* CannonBall = GetWorld()->SpawnActor<ACannonBallEnemy>(m_cannonBallClass, spawnLocation, a);


		if (CannonBall)
		{
			// 発射向きを砲弾に渡す
			FVector direction = spawnRotation.Vector();
			name = GetClass()->GetName();
			CannonBall->ReceiveDirection(direction);
		}
	}
}

void AEnemyCharacter::TakeDamage(int _damage)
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
		// HPが0になったときにWaveManagerのOnEnemyShipDestroyed()を呼び出す
		if (WaveManager)
		{
			WaveManager->OnEnemyShipDestroyed();
		}

		Destroy();
	}
}


