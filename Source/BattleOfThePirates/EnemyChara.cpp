//----------------------------------------------------------
// ファイル名		：EnemyChara.cpp
// 概要				：敵キャラを制御するCharacterオブジェクト
// 作成者			：23CU0138 山本緋色
//----------------------------------------------------------

// インクルード
#include "EnemyChara.h"
#include "PlayerCharacter.h"
#include "BossEnemyShip.h"
#include "CannonBallEnemy.h"
#include "CannonBallHoming.h"
#include "Components/CapsuleComponent.h"
#include "Components/MeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameUtility.h"

// コンストラクタ
AEnemyChara::AEnemyChara()
	: m_pPlayerCharacter(NULL)
	, m_searchInterval(1.5f)
	, m_chaseSpeed(0.1f)
	, m_chaseRotSpeed(0.5f)
	, m_chaseStopTime(10.f)
	, m_hitDamage(5.f)
	, m_searchIntervalCnt(0.f)
	, m_chaseStopTimeCnt(0.f)
	, m_deathEnemyTimeCnt(0.f)
	, m_bSearchResult(false)
	, m_bChaseStop(false)
	, m_bHitRock(false)
	, m_bDeathEnemy(false)
	, m_explosion(nullptr)
	, m_cannonBallClass(NULL)
	, m_firingInterval(5.0f)
	, m_lastFiringTime(0.0f) // 今は使ってない
	, m_maxHP(15.f)
{
	// 毎フレーム、このクラスのTick()を呼ぶかどうかを決めるフラグ
	PrimaryActorTick.bCanEverTick = true;
}

// ゲームスタート時、または生成時に呼ばれる
void AEnemyChara::BeginPlay()
{
	Super::BeginPlay();

	StartRandomTimer();

	// ゲーム全体に対するActorの検索処理はコストが高いため、BeginPlayで一回保存しておくだけにする
	// 検索対象は全てのActor
	m_pPlayerCharacter = Cast<APlayerCharacter>(CGameUtility::GetActorFromTag(this, "Player"));

	if (!m_pPlayerCharacter)
	{
		UE_LOG(LogTemp, Warning, TEXT("Can't find PlayerCharacter"));
	}

	// ヒットした時に呼ばれるイベント関数を登録	
	UStaticMeshComponent* MeshComponent = FindComponentByClass<UStaticMeshComponent>();
	MeshComponent->OnComponentHit.AddDynamic(this, &AEnemyChara::OnHit);


	// WaveManagerのインスタンスを取得
	TArray<AActor*> WaveManagers;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AWaveManager::StaticClass(), WaveManagers);

	if (WaveManagers.Num() > 0)
	{
		WaveManager = Cast<AWaveManager>(WaveManagers[0]); // 最初のWaveManagerを取得
	}

	// プレイヤークラスのインスタンス
	m_playerInstance = Cast<APlayerCharacter>(UGameplayStatics::GetActorOfClass(GetWorld(), APlayerCharacter::StaticClass()));

	// 初期HPを最大HPに設定する
	m_currentHP = m_maxHP;

}

// 毎フレームの更新処理
void AEnemyChara::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 探索処理
	UpdateSearch(DeltaTime);

	// 追尾処理
	UpdateChase(DeltaTime);

	DeathEnemy(DeltaTime);
}

// 各入力関係メソッドとのバインド処理
void AEnemyChara::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

// 探索処理
void AEnemyChara::UpdateSearch(float _deltaTime)
{
	// プレイヤーが見つからなければ終了
	if (!m_pPlayerCharacter) { return; }

	// 死亡してたら終了
	if (m_bDeathEnemy) { return; }

	// 追尾停止中には更新しない
	//if (m_bChaseStop) { return; }
	if (m_bHitRock) { return; }

	// 探索時間を加算
	m_searchIntervalCnt += _deltaTime;

	// 探索時間を加算インターバルの時間に達していなければ終了
	if (m_searchIntervalCnt < m_searchInterval) { return; }

	// インターバルのカウントをリセット
	m_searchIntervalCnt = 0.f;

	// 雑魚敵、プレイヤーの座標を取得
	FVector thisPos = GetActorLocation();
	FVector playerPos = m_pPlayerCharacter->GetActorLocation();
	FVector ForwardVector = GetActorForwardVector();
	FVector StartVector = thisPos + (ForwardVector * 500.f);
	FVector EndVector = thisPos + (ForwardVector * -500.f);

	// コリジョン判定で無視する項目
	FCollisionQueryParams CollisionParams;
	CollisionParams.AddIgnoredActor(this);
	CollisionParams.AddIgnoredActor(m_pPlayerCharacter);

	// 始点と終点
	FVector Start = thisPos;
	FVector End = playerPos;
	FVector StartRock = StartVector;
	FVector EndRock = EndVector;

	// ヒットしたオブジェクトを格納する変数
	TArray<struct FHitResult> OutHits;
	// レイでコリジョン判定
	bool IsHit = GetWorld()->LineTraceMultiByObjectType(OutHits, StartRock, EndRock, FCollisionObjectQueryParams::AllObjects, CollisionParams);

	// ヒットするオブジェクトがある場合
	if (IsHit && OutHits.Num() > 0)
	{
		// 接触したら終了
		for (int idx = 0; idx < OutHits.Num(); idx++)
		{
			FHitResult hitResult = OutHits[idx];

			// ヒットするオブジェクトをキャスト
			AActor* pActor = Cast<AActor>(hitResult.GetActor());
			if (pActor->ActorHasTag("Rock"))
			{
				// 接触したので探索失敗で終了
				// 探索・追尾を一度止める
				m_searchIntervalCnt = 0.f;
				m_chaseStopTimeCnt = 0.f;
				m_bHitRock = true;
				m_bSearchResult = false;
			}
			else if (pActor->ActorHasTag("BossEnemy"))
			{
				// 爆発エフェクト・サウンドを表示
				if (m_explosion)
				{
					FVector currentLocation = GetActorLocation();
					AActor* pExplosion = GetWorld()->SpawnActor<AActor>(m_explosion, currentLocation, FRotator::ZeroRotator);
				}
				// 自分を破壊
				m_bDeathEnemy = true;
			}
		}
	}

	// ヒットしたオブジェクトを格納する変数
	TArray<struct FHitResult> OutEnemyHits;
	// レイでコリジョン判定
	bool HitEnemy = GetWorld()->LineTraceMultiByObjectType(OutEnemyHits, Start, End, FCollisionObjectQueryParams::AllObjects, CollisionParams);
	
	// ヒットするオブジェクトがある場合
	if (HitEnemy && OutEnemyHits.Num() > 0)
	{
		// 接触したら終了
		for (int idx = 0; idx < OutEnemyHits.Num(); idx++)
		{
			FHitResult hitResult = OutEnemyHits[idx];

			// ヒットするオブジェクトをキャスト
			AActor* pActor = Cast<AActor>(hitResult.GetActor());
			if (pActor->ActorHasTag("Enemy"))
			{
				// 接触したので探索失敗で終了
		        // 探索・追尾を一度止める
				m_searchIntervalCnt = 0.f;
				m_chaseStopTimeCnt = 0.f;
				m_bChaseStop = true;
				m_bSearchResult = false;
			}
		}
	}
	
	// ここまで来たら、距離も遮蔽物の条件も満たしている
	// UE_LOG(LogTemp, Warning, REXT("Player Found"))
	m_bSearchResult = true;
}

// 追尾処理
void AEnemyChara::UpdateChase(float _deltatime)
{
	// 探索失敗していれば終了
	if (!m_bSearchResult) { return; }

	// 死亡してたら終了
	if (m_bDeathEnemy) { return; }

	// 敵キャラクター自身、プレイヤーの座標を取得
	FVector thisPos = GetActorLocation();
	FVector playerPos = m_pPlayerCharacter->GetMesh()->GetComponentLocation();

	// プレイヤーを向けるように回転（補間を用いて旋回する）
	FRotator playerRot = UKismetMathLibrary::FindLookAtRotation(thisPos, playerPos);
	FRotator newRot = FMath::RInterpTo(GetActorRotation(), playerRot, _deltatime, m_chaseRotSpeed);
	FRotator reverseRot = FMath::RInterpTo(GetActorRotation(), playerRot * -1, _deltatime, m_chaseRotSpeed);

	// 追尾停止中の処理
	if (m_bHitRock)
	{
		// 追尾停止時間のカウントを加算
		m_chaseStopTimeCnt += _deltatime;

		// アクターの前方向ベクトルを取得
		FVector ForwardVector = GetActorForwardVector();
		// 現在の位置を取得
		FVector CurrentLocation = GetActorLocation();
		FRotator CurrentRotation = GetActorRotation();
		// 新しい位置を計算
		FVector NewLocation = CurrentLocation + (ForwardVector * 1.0);
		// アクターの位置を設定
		SetActorRotation(FRotator(GetActorRotation().Pitch, reverseRot.Yaw, GetActorRotation().Roll));
		SetActorLocation(NewLocation);

		// 追尾停止時間を過ぎたら	
		if (m_chaseStopTime <= m_chaseStopTimeCnt)
		{
			// 追尾停止のフラグを下げる
			m_bHitRock = false;
		}

		// 追尾停止中のため、以降の処理は行わない
		return;
	}
	// 追尾停止中の処理
	if (m_bChaseStop)
	{
		// 追尾停止時間のカウントを加算
		m_chaseStopTimeCnt += _deltatime;

		// アクターの前方向ベクトルを取得
		FVector ForwardVector = GetActorForwardVector();
		// 現在の位置を取得
		FVector CurrentLocation = GetActorLocation();
		// 新しい位置を計算
		FVector NewLocation = CurrentLocation + (ForwardVector * 1.0);
		// アクターの位置を設定
		SetActorLocation(NewLocation);

		// 追尾停止時間を過ぎたら	
		if (m_chaseStopTime <= m_chaseStopTimeCnt)
		{
			// 追尾停止のフラグを下げる
			m_bChaseStop = false;
		}

		// 追尾停止中のため、以降の処理は行わない
		return;
	}
	
	SetActorRotation(FRotator(GetActorRotation().Pitch, newRot.Yaw, GetActorRotation().Roll));

	// プレイヤーに向かって移動（補間を用いて距離を縮める）
	FVector newPos = FMath::VInterpTo(thisPos, playerPos, _deltatime, m_chaseSpeed);
	SetActorLocation(FVector(newPos.X, newPos.Y, GetActorLocation().Z));// キャラクターのMovementComponentを取得
	

}

// 衝突判定
void AEnemyChara::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NomalImpulse, const FHitResult& Hit)
{
	// 死亡してたら終了
	if (m_bDeathEnemy) { return; }

	// PlayerにHitしたら
	if (OtherActor->ActorHasTag("Player"))
	{
		//GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Hit"));
		// プレイヤーにキャストしたアイテム獲得時のイベントを起こす
		APlayerCharacter* pPlayer = Cast<APlayerCharacter>(OtherActor);
		if (!pPlayer) { return; } // NULLチェック

		// ダメージを与える
		if (pPlayer)
		{
			pPlayer->TakeDamage(m_hitDamage);
		}
		// 爆発エフェクト・サウンドを表示
		if (m_explosion)
		{
			FVector currentLocation = GetActorLocation();
			AActor* pExplosion = GetWorld()->SpawnActor<AActor>(m_explosion, currentLocation, FRotator::ZeroRotator);
		}
		
		// 自分を破壊(仮)
		m_bDeathEnemy = true;

		// 探索・追尾を一度止める
		m_searchIntervalCnt = 0.f;
		m_chaseStopTimeCnt = 0.f;
		m_bChaseStop = true;
	}
}

// 大砲を撃つための関数
void AEnemyChara::FiringCannon()
{
	// 死亡してたら終了
	if (m_bDeathEnemy) { return; }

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
	StartRandomTimer();
}

void AEnemyChara::TakeDamage(int _damage)
{
	// ダメージを受けていない時は実行しない
	if (_damage <= 0) { return; }

	// 死亡してたら終了
	if (m_bDeathEnemy) { return; }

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
		// 爆発エフェクト・サウンドを表示
		if (m_explosion)
		{
			FVector currentLocation = GetActorLocation();
			AActor* pExplosion = GetWorld()->SpawnActor<AActor>(m_explosion, currentLocation, FRotator::ZeroRotator);
		}
		// プレイヤーに死亡を伝える
		if (m_playerInstance)
		{
			m_playerInstance->TakeEnemyKill();
		}

		m_bDeathEnemy = true;
	}
}

void AEnemyChara::StartRandomTimer()
{
	// ランダムな時間（1秒から5秒の間）を設定
	float RandomTime = FMath::RandRange(1.0f, 5.0f);
	GetWorld()->GetTimerManager().SetTimer(AttackTimer, this, &AEnemyChara::FiringCannon, RandomTime);

}

// 死亡処理
void AEnemyChara::DeathEnemy(float _deltaTime)
{
	if (!m_bDeathEnemy) { return; }

	m_deathEnemyTimeCnt += _deltaTime;

	// 回転
	FRotator CurrentRotation = GetActorRotation();
	CurrentRotation.Pitch += 15.f * _deltaTime;
	SetActorRotation(CurrentRotation);

	// 移動
	FVector CurrentLocation = GetActorLocation();
	CurrentLocation.Z -= 100.f * _deltaTime;
	SetActorLocation(CurrentLocation);

	// 追尾停止時間を過ぎたら	
	if (m_deathEnemyTimeCnt >= 2.f)
	{
		// 爆発エフェクト・サウンドを表示
		if (m_explosion)
		{
			FVector currentLocation = GetActorLocation();
			AActor* pExplosion = GetWorld()->SpawnActor<AActor>(m_explosion, currentLocation, FRotator::ZeroRotator);
		}
		// HPが0になったときにWaveManagerのOnEnemyShipDestroyed()を呼び出す
		if (WaveManager)
		{
			WaveManager->OnEnemyShipDestroyed();
		}
		Destroy();
		// 追尾停止のフラグを下げる
		m_bDeathEnemy = false;
	}
}