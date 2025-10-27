//-----------------------------------------
// ファイル名		：CannonBallBase.cpp
// 概要				：砲弾制御（ベース）
// 作成者			：23cu0335 矢越栄吉
//-----------------------------------------

// インクルード
#include "CannonBallBase.h"
#include "EnemyCharacter.h"
#include "PlayerCharacter.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Sound/SoundBase.h"
#include "Particles/ParticleSystem.h"
#include "Particles/ParticleSystemComponent.h"
#include "Kismet/GameplayStatics.h"

// コンストラクタ
ACannonBallBase::ACannonBallBase()
	: m_pBaseComponent(nullptr)
	, m_pSphereComponent(nullptr)
	, m_pStaticMeshComponent(nullptr)
	, m_explosion(nullptr)
	, m_speed(3000)
	, m_damage(1.f)
	, m_damageMultiplier(1.f)
	, m_direction(FVector::ZeroVector)
{
	// 毎フレーム、このクラスのTick()を呼ぶかどうかを決めるフラグ
	// 必要に応じて、パフォーマンス向上のために切ることもできる。
	PrimaryActorTick.bCanEverTick = true;

	// 生成
	m_pBaseComponent = CreateDefaultSubobject<USceneComponent>(TEXT("m_pBaseComponent"));
	// ルートコンポーネントに設定する
	if (m_pBaseComponent)
	{
		RootComponent = m_pBaseComponent;
	}

	// スフィアコリジョンを生成
	m_pSphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("m_pShereComponent"));
	// ルートコンポーネントににアタッチ
	if (m_pSphereComponent)
	{
		m_pSphereComponent->SetupAttachment(RootComponent);
	}

	// メッシュを生成
	m_pStaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("m_pStaticMeshComponent"));
	// ルートコンポーネントににアタッチ
	if (m_pStaticMeshComponent)
	{
		m_pStaticMeshComponent->SetupAttachment(RootComponent);
	}

	// オーバーラップ開始のバインド
	if (m_pSphereComponent)
	{
		m_pSphereComponent->OnComponentBeginOverlap.AddDynamic(this, &ACannonBallBase::OnOverlapBegin);
	}
}

// ゲームスタート時、または生成時に呼ばれる
void ACannonBallBase::BeginPlay()
{
	Super::BeginPlay();
}

// 毎フレームの更新処理
void ACannonBallBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 移動処理
	UpdateMove(DeltaTime);
}

// 移動処理
void ACannonBallBase::UpdateMove(float _deltaTime)
{
	// 砲弾を前に進める
	const FVector NewLocation = m_direction * m_speed * _deltaTime;
	AddActorLocalOffset(NewLocation);
}

// 発射の向きを受け取る
void ACannonBallBase::ReceiveDirection(FVector _direction)
{
	m_direction = _direction;
}

// 破壊する処理
void ACannonBallBase::DestroyActor()
{
	// 爆発エフェクト・サウンドを表示
	if (m_explosion)
	{
		FVector currentLocation = GetActorLocation();
		AActor* pExplosion = GetWorld()->SpawnActor<AActor>(m_explosion, currentLocation, FRotator::ZeroRotator);
	}

	// 自身を削除
	Destroy();
}

// オーバーラップ接触し始めた時の処理
void ACannonBallBase::OnOverlapBegin(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool  bFromSweep,
	const FHitResult& SweepResult
)
{
	// 継承クラスに処理を書く
}
