// Fill out your copyright notice in the Description page of Project Settings.


#include "BossEnemyShip.h"
#include "CannonBallHoming.h"
#include "GameManager.h"
#include "Kismet/GameplayStatics.h" // プレイヤーの位置を取得するために必要
#include "DrawDebugHelpers.h" // デバッグ用の描画を追加
#include "Components/BoxComponent.h"
#include "PlayerCharacter.h" // プレイヤーキャラクターのヘッダファイル
#include "Components/StaticMeshComponent.h" // Static Mesh Component用
#include "Components/MeshComponent.h"
#include "EnemyChara.h"
#include "Materials/MaterialInstanceDynamic.h" // 動的マテリアルインスタンス用
#include "GameUtility.h"


// Sets default values
ABossEnemyShip::ABossEnemyShip()
    : m_moveSpeed(500.0f) // デフォルトの移動速度
    , m_circleRadius(13000.0f) // ターゲット位置のデフォルト半径
    , m_currentTargetIndex(0) // 初期ターゲットインデックスを0に設定
    , m_isWarping(false) // 初期ワープフラグをfalseに設定
    , m_isMovingStraight(false)
    , m_nextTarget(FVector::ZeroVector) // 初期値をゼロベクターに設定
    , m_lastVisitedTarget(FVector::ZeroVector) // 初期値をゼロベクターに設定
    , m_isMovingToCenter(false) // 初期中心移動フラグをfalseに設定
    , m_centerLocation(FVector(0.0f, 0.0f, 0.0f)) // 中心位置を設定
    , FireRate(2.0f)
    , HomingFireRate(2.0f)
    , AttackCooldown(5.0f) // クールタイムを5秒に設定
    , MeteorSpawnHeight(1000.0f) // メテオの出現高さを1000ユニットに設定
    , MeteoForward(0.0f) // 弾の出現位置を前にする値
    , m_maxHP(3.f)
    , m_explosion(nullptr)
    , m_currentHP(0.f)
    , BarrierInstance(nullptr)
    , MeteorCount(5) // 5個のランダムメテオをスポーン
    , MeteorSpawnRadius(300.0f) // スポーン半径を300ユニットに設定
    , MeteorSpawnInterval(0.5f) // スポーン間隔を0.5秒に設定
    , CurrentMeteorCount(0) // 現在のランダムメテオカウント
    , LevelName("")
    , bHasTransitioned(false)
    , bHasEffectShown(false) // 初期化
    , ForwardOffsetDistance(300.0f)
    , m_bDeathEnemy(false)
    , m_meteorAttackSound(nullptr)

{
    // Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = true;
    // 円周上のターゲット位置を更新
    refreshTargetPositions();

    // ボス船の初期位置を設定
    SetActorLocation(FVector(0.0f, 0.0f, 0.0f));

    // 初期ターゲットを設定
    m_currentTarget = m_targetPositions[m_currentTargetIndex];

    // レベル名格納先
    if (UWorld* World = GetWorld())
    {
        if (UGameInstance* GameInstance = World->GetGameInstance())
        {
            LevelSaveSystem = GameInstance->GetSubsystem<UGameLevelSave>();
        }
    }
  
}

// Called when the game starts or when spawned
void ABossEnemyShip::BeginPlay()
{
    Super::BeginPlay();

    // ゲーム全体に対するActorの検索処理はコストが高いため、BeginPlayで一回保存しておくだけにする
    // 検索対象は全てのActor
    m_pPlayerCharacter = Cast<APlayerCharacter>(CGameUtility::GetActorFromTag(this, "Player"));

    if (!m_pPlayerCharacter)
    {
        UE_LOG(LogTemp, Warning, TEXT("Can't find PlayerCharacter"));
    }

    // 初期ターゲットを設定
    m_currentTarget = m_targetPositions[m_currentTargetIndex];

    // バリアのインスタンスを取得
    TArray<AActor*> Barriers;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), ABossEnemyShipBarrier::StaticClass(), Barriers);

    if (Barriers.Num() > 0)
    {
        BarrierInstance = Cast<ABossEnemyShipBarrier>(Barriers[0]); // バリアを取得
    }

    // 攻撃を定期的に実行するためのタイマーを設定
    GetWorld()->GetTimerManager().SetTimer(AttackTimer, this, &ABossEnemyShip::FireCannon, HomingFireRate, true);

    // メテオ攻撃の定期的な実行
   //GetWorld()->GetTimerManager().SetTimer(AttackTimer2, this, &ABossEnemyShip::MeteorAttack, AttackCooldown, true);

   // ランダムメテオ攻撃の定期的な実行
    //GetWorld()->GetTimerManager().SetTimer(AttackTimer2, this, &ABossEnemyShip::RandomMeteorAttack, AttackCooldown, true);

    // ランダムメテオ攻撃の準備を定期的に実行
    GetWorld()->GetTimerManager().SetTimer(AttackTimer2, this, &ABossEnemyShip::PrepareMeteorAttack, AttackCooldown, true);

    // 初期HPを最大HPに設定する
    m_currentHP = m_maxHP;


    if (DamageEffectBP)
    {
        // エフェクトアクターを初期化
        DamageEffectActor = GetWorld()->SpawnActor<AActor>(DamageEffectBP, GetActorLocation(), GetActorRotation(), FActorSpawnParameters{});
        if (DamageEffectActor)
        {
            DamageEffectActor->AttachToActor(this, FAttachmentTransformRules::KeepWorldTransform); // ボスに追従させる
            DamageEffectActor->SetActorHiddenInGame(true); // 初期状態では非表示
        }
    }

    // ヒットした時に呼ばれるイベント関数を登録	
    UStaticMeshComponent* MeshComponent = FindComponentByClass<UStaticMeshComponent>();
    if (MeshComponent)
    {
        MeshComponent->OnComponentHit.AddDynamic(this, &ABossEnemyShip::OnHit);
    }
}

// Called every frame
void ABossEnemyShip::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // 移動処理を実行
    if (m_currentHP > 0) {
        handleMovement(DeltaTime);
    }
    

    // レイキャストで敵をチェック
    //CheckForEnemiesWithRaycast();
}

void ABossEnemyShip::handleMovement(float DeltaTime)
{
    FVector currentLocation = GetActorLocation();

    if (m_isWarping)
    {
        // ワープ後の直進ターゲットに向かう方向を計算
        FVector direction = (m_straightTargetAfterWarp - currentLocation).GetSafeNormal();

        // 移動速度に基づいて新しい位置を計算
        FVector newLocation = currentLocation + direction * m_moveSpeed * DeltaTime;
        SetActorLocation(newLocation);

        if (FVector::Dist(newLocation, m_straightTargetAfterWarp) < 10.0f)
        {
            // フラグをリセット
            m_isWarping = false;
            m_isMovingToCenter = true; // 中心移動フラグを設定

            // 中心を通る次のターゲット位置を設定
            m_nextTarget = m_currentTarget;
            m_currentTarget = m_centerLocation;
        }

        // 移動方向に向かってボス船の回転を設定
        SetActorRotation(direction.Rotation());
    }
    else if (m_isMovingToCenter)
    {
        // 中心に向かう方向を計算
        FVector direction = (m_centerLocation - currentLocation).GetSafeNormal();

        // 移動速度に基づいて新しい位置を計算
        FVector newLocation = currentLocation + direction * m_moveSpeed * DeltaTime;
        SetActorLocation(newLocation);

        if (FVector::Dist(newLocation, m_centerLocation) < 10.0f)
        {
            // 中心に到達したら次のターゲットに向かう
            m_isMovingToCenter = false;
            m_isMovingStraight = true;
            m_currentTarget = m_nextTarget;
        }

        // 移動方向に向かってボス船の回転を設定
        SetActorRotation(direction.Rotation());
    }
    else if (m_isMovingStraight)
    {
        // 現在のターゲットに向かう方向を計算
        FVector direction = (m_currentTarget - currentLocation).GetSafeNormal();

        // 移動速度に基づいて新しい位置を計算
        FVector newLocation = currentLocation + direction * m_moveSpeed * DeltaTime;
        SetActorLocation(newLocation);

        if (FVector::Dist(newLocation, m_currentTarget) < 10.0f)
        {
            // ぶるぶるを防ぐためにターゲット位置にスナップ
            SetActorLocation(m_currentTarget);

            // フラグをリセット
            m_isMovingStraight = false;

            // ターゲットインデックスとターゲット位置を更新
            m_currentTargetIndex = (m_currentTargetIndex + 1) % m_targetPositions.Num();
            m_currentTarget = m_targetPositions[m_currentTargetIndex];
        }

        // 移動方向に向かってボス船の回転を設定
        SetActorRotation(direction.Rotation());
    }
    else
    {
        // 現在のターゲットに向かう方向を計算
        FVector direction = (m_currentTarget - currentLocation).GetSafeNormal();

        // 移動速度に基づいて新しい位置を計算
        FVector newLocation = currentLocation + direction * m_moveSpeed * DeltaTime;
        SetActorLocation(newLocation);

        if (FVector::Dist(newLocation, m_currentTarget) < 10.0f)
        {
            // ぶるぶるを防ぐためにターゲット位置にスナップ
            SetActorLocation(m_currentTarget);

            // ワープ処理を開始
            m_isWarping = true;

            // 現在のターゲットと最後に訪れたターゲット位置を除外してランダムなワープ位置を選択
            FVector warpLocation = selectRandomWarpLocation(currentLocation, { m_currentTarget, m_lastVisitedTarget });
            SetActorLocation(warpLocation);

            // ワープ後の直進ターゲット位置を設定
            setStraightTarget(warpLocation);

            // 現在のターゲットをワープ位置に更新
            m_currentTarget = warpLocation;
        }

        // 移動方向に向かってボス船の回転を設定
        SetActorRotation(direction.Rotation());
    }
}

void ABossEnemyShip::refreshTargetPositions()
{
    // 既存のターゲット位置をクリア
    m_targetPositions.Empty();

    // 円周上にターゲット位置を計算
    for (int32 i = 0; i < 6; ++i)
    {
        float angle = FMath::DegreesToRadians(i * 60.0f); // 60度の間隔
        m_targetPositions.Add(FVector(FMath::Cos(angle) * m_circleRadius, FMath::Sin(angle) * m_circleRadius, 0.0f));
    }
}

FVector ABossEnemyShip::selectRandomWarpLocation(FVector currentLocation, const TArray<FVector>& excludedLocations)
{
    TArray<FVector> availablePositions;

    // 指定された位置を除外して利用可能な位置を選択
    for (const FVector& position : m_targetPositions)
    {
        if (!excludedLocations.Contains(position) && position != m_lastVisitedTarget)
        {
            availablePositions.Add(position);
        }
    }

    // 利用可能な位置からランダムに選択
    if (availablePositions.Num() > 0)
    {
        return availablePositions[FMath::RandRange(0, availablePositions.Num() - 1)];
    }

    // すべてのターゲット位置からランダムに選択（フォールバック）
    return m_targetPositions[FMath::RandRange(0, m_targetPositions.Num() - 1)];
}

// 原点を考慮して、ワープ先から反対側のターゲット位置を計算
FVector ABossEnemyShip::getOppositeTarget(FVector warpLocation)
{
    // サークルの中心 (0, 0, 0) を通る対角線上の反対側のターゲット位置を計算
    FVector oppositeLocation = -warpLocation;
    return oppositeLocation;
}

// ワープ後の直進ターゲット位置を設定
void ABossEnemyShip::setStraightTarget(FVector warpLocation)
{
    // ワープ後の反対側のターゲット位置を設定
    m_straightTargetAfterWarp = getOppositeTarget(warpLocation);
}




void ABossEnemyShip::MeteorAttack()
{
    if (IsBarrierDestroyed()) // バリアが壊れたか確認
    {
        FVector PlayerLocation = GetPlayerLocation();
        if (MeteorClass)
        {
            // メテオの出現位置を計算
            //FVector MeteorSpawnLocation = PlayerLocation + FVector(0, 0, MeteorSpawnHeight);

            // メテオの出現位置を計算
            // プレイヤーの前方にオフセットを追加する
            FVector ForwardOffset = PlayerLocation + (GetActorForwardVector() * MeteoForward); // MeteoForward前方へのオフセット距離
            FVector MeteorSpawnLocation = ForwardOffset + FVector(0, 0, MeteorSpawnHeight); // 高さを追加

            //サークルをスポーン
            AActor* Circle = GetWorld()->SpawnActor<AActor>(CircleClass, PlayerLocation, FRotator::ZeroRotator);

            // メテオをスポーン
            AActor* Meteor = GetWorld()->SpawnActor<AActor>(MeteorClass, MeteorSpawnLocation, FRotator::ZeroRotator);


            // ここにメテオが落ちる処理を追加予定
        }
    }
    
}

// メテオ攻撃準備関数
void ABossEnemyShip::PrepareMeteorAttack()
{
    if (bHasTransitioned) return; // ボスがやられた場合は攻撃しない

    if (IsBarrierDestroyed()) // バリアが壊れているか確認
    {
        // サウンドを再生
        UGameplayStatics::PlaySoundAtLocation(this, m_meteorAttackSound, GetActorLocation());

        // 何秒後にRandomMeteorAttackを呼び出す
        GetWorld()->GetTimerManager().SetTimer(AttackTimer2, this, &ABossEnemyShip::RandomMeteorAttack, 0.5f, false);
    }
   
}

void ABossEnemyShip::RandomMeteorAttack()
{
    if (bHasTransitioned) return; // ボスがやられた場合は攻撃しない

    CurrentMeteorCount = 0; // 現在のメテオカウントをリセット
    GetWorld()->GetTimerManager().SetTimer(MeteorSpawnTimer, this, &ABossEnemyShip::SpawnMeteor, MeteorSpawnInterval, true); // メテオを0.2秒ごとにスポーン
   
    // 次の攻撃準備を再度設定
    GetWorld()->GetTimerManager().SetTimer(AttackTimer2, this, &ABossEnemyShip::PrepareMeteorAttack, AttackCooldown, false);
}

void ABossEnemyShip::SpawnMeteor()
{
    if (CurrentMeteorCount < MeteorCount) // 最大数に達していない場合
    {
        FVector PlayerLocation = GetPlayerLocation();

        // ランダムな距離を計算（0からMeteorSpawnRadiusの間）
        float Radius = FMath::RandRange(0.0f, MeteorSpawnRadius);

        // プレイヤーの右側ベクトルを取得
        FVector RightVector = GetPlayerForwardVector();

        // プレイヤーの右側にオフセットを追加した位置を計算
        FVector SpawnLocation = PlayerLocation + RightVector * ForwardOffsetDistance;

        // ランダムなY座標のオフセットを追加
        FVector RandomPosition = SpawnLocation + FVector(FMath::Cos(FMath::RandRange(0.0f, 2 * PI)) * Radius,
            FMath::Sin(FMath::RandRange(0.0f, 2 * PI)) * Radius,
            MeteorSpawnHeight);

        // サークルの出現位置を計算
        FVector RandomcirclePosition = SpawnLocation + FVector(FMath::Cos(FMath::RandRange(0.0f, 2 * PI)) * Radius,
            FMath::Sin(FMath::RandRange(0.0f, 2 * PI)) * Radius,
            0.0f);

        // メテオをスポーン
        if (MeteorClass)
        {
            // サークルをスポーン
            AActor* Circle = GetWorld()->SpawnActor<AActor>(CircleClass, RandomcirclePosition, FRotator::ZeroRotator);

            // メテオをスポーン
            AActor* Meteor = GetWorld()->SpawnActor<AActor>(MeteorClass, RandomPosition, FRotator::ZeroRotator);
        }

        CurrentMeteorCount++; // メテオカウントをインクリメント
    }
    else
    {
        // スポーンが完了したらタイマーをクリア
        GetWorld()->GetTimerManager().ClearTimer(MeteorSpawnTimer);
    }
}

void ABossEnemyShip::FireCannon()
{
    if (bHasTransitioned) return; // ボスがやられた場合は攻撃しない

    FVector PlayerLocation = GetPlayerLocation();
    if (CannonBallHomingClass) // 新たに設定したCannonBallHomingのクラスを使用
    {
        // 大砲の発射位置を算出
        FVector SpawnLocation = GetActorLocation() + GetActorForwardVector() *-1.0f * 500.0f; // BossEnemyShipの右側から発射
        SpawnLocation.Z += 400.0f; // 高さを調整

        // 大砲をスポーン
        ACannonBallHoming* CannonBall = GetWorld()->SpawnActor<ACannonBallHoming>(CannonBallHomingClass, SpawnLocation, FRotator::ZeroRotator);

        if (CannonBall)
        {
            // プレイヤーへの初期方向を設定（弾が初期位置から発射される方向
            CannonBall->SetDirection(GetActorForwardVector()); // 発射方向を設定
            CannonBall->SetTarget(PlayerLocation); // プレイヤーをターゲットとして設定
        }
    }
}

FVector ABossEnemyShip::GetPlayerLocation() const
{
    // プレイヤーキャラクターを取得
    APlayerCharacter* Player = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
    if (Player)
    {
        return Player->GetActorLocation(); // プレイヤーの位置を返す

    }
    return FVector::ZeroVector; // プレイヤーが見つからなければゼロベクトルを返す
}

FVector ABossEnemyShip::GetPlayerForwardVector() const
{
    // プレイヤーキャラクターを取得
    APlayerCharacter* Player = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
    if (Player)
    {
        return Player->GetActorForwardVector(); // プレイヤーの位置を返す

    }
    return FVector::ZeroVector; // プレイヤーが見つからなければゼロベクトルを返す
}

void ABossEnemyShip::TakeDamage(int _damage)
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
    //UE_LOG(LogTemp, Log, TEXT("m_currentHP: %d"), m_currentHP);

    if (m_currentHP <= m_maxHP * 0.5f && !bHasEffectShown)
    {
        ShowEffect();
        bHasEffectShown = true;
    }

    // HPが0になったら自身を削除する
    if (m_currentHP <= 0 && !bHasTransitioned)
    {
        if (LevelSaveSystem)
        {
            LevelSaveSystem->SaveLevelName("Stage1");
        }

        // 爆発エフェクト・サウンドを表示
        if (m_explosion)
        {
            FVector currentLocation = GetActorLocation();
            AActor* pExplosion = GetWorld()->SpawnActor<AActor>(m_explosion, currentLocation, FRotator::ZeroRotator);
        }

        // ボスが破壊された際にPlayerに通知
        APlayerCharacter* pPlayerCharacter = Cast<APlayerCharacter>(UGameplayStatics::GetActorOfClass(GetWorld(), APlayerCharacter::StaticClass()));
        if (pPlayerCharacter)
        {
            pPlayerCharacter->TakeBossEnemyKill();
        }
        // ボスが破壊された際にGameManagerに通知
        AGameManager* GameManager = Cast<AGameManager>(UGameplayStatics::GetActorOfClass(GetWorld(), AGameManager::StaticClass()));
        if (GameManager)
        {
            GameManager->StartLevelTransitionTimer(3.0f, "Gameclear"); // 3秒後にレベル遷移を開始      
        }
        bHasTransitioned = true;
        //Destroy();

    }
}

// 衝突判定
void ABossEnemyShip::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NomalImpulse, const FHitResult& Hit)
{
    // 死亡してたら終了
    if (m_bDeathEnemy) { return; }

    // NULLなら実行しない
    if (!OtherActor) { return; }

    // PlayerにHitしたら
    if (OtherActor->ActorHasTag("Player"))
    {
        // プレイヤーにキャスト
        APlayerCharacter* pPlayer = Cast<APlayerCharacter>(OtherActor);
        if (!pPlayer) { return; } // NULLチェック

        // ダメージを与える
        if (pPlayer)
        {
            pPlayer->TakeDamage(100);
        }

    }
   
    m_bDeathEnemy = true;
}

void ABossEnemyShip::CheckForEnemiesWithRaycast()
{
    // 雑魚敵、プレイヤーの座標を取得
    FVector thisPos = GetActorLocation();
    FVector ForwardVector = GetActorForwardVector();
    float HeightAdjustment = 2.0f;

    // 遮蔽物がないかを確認
    // レイの始点(雑魚敵の座標)
    FVector Start = thisPos;
    // レイの終点(1000ユニット先)
    FVector End = thisPos + (ForwardVector * 2000.0f);

    // デバッグ確認用のラインを描画
    DrawDebugLine(GetWorld(), Start, End, FColor::Green, false, 1.0f);

    // コリジョン判定で無視する項目を指定
    FCollisionQueryParams CollisionParams;
    CollisionParams.AddIgnoredActor(this);

    // ヒットした(=コリジョン判定を受けた)オブジェクトを格納する変数
    TArray<struct FHitResult> OutHits;

    // レイを飛ばし、全てのオブジェクトに対してコリジョン判定を行う
    // isHitは、1個でもヒットした場合にtrueになる
    bool IsHit = GetWorld()->LineTraceMultiByObjectType(OutHits, Start, End, FCollisionObjectQueryParams::AllObjects, CollisionParams);

    // ヒットするオブジェクトがある場合
    if (IsHit && OutHits.Num() > 0)
    {
        // 接触したら終了
        for (int idx = 0; idx < OutHits.Num(); idx++)
        {
            FHitResult hitResult = OutHits[idx];

            // ヒットするオブジェクトをキャスト
            AActor* pActor = Cast<AActor>(hitResult.GetActor());
            if (pActor->ActorHasTag("Enemy"))
            {
                //GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Enemy"));
            }
            else if (pActor->ActorHasTag("Player"))
            {
                //GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Player"));

            }
        }
    }
}

bool ABossEnemyShip::IsBarrierDestroyed() const
{
    return BarrierInstance == nullptr || BarrierInstance->IsDestroyed(); // バリアが壊れているか確認
}

void ABossEnemyShip::ShowEffect()
{
    if (DamageEffectActor)
    {
        DamageEffectActor->SetActorHiddenInGame(false); // エフェクトを表示
        DamageEffectActor->SetActorLocation(GetActorLocation()); // エフェクトの位置をボスに合わせる
    }
}

void ABossEnemyShip::HideEffect()
{
    if (DamageEffectActor)
    {
        DamageEffectActor->SetActorHiddenInGame(true); // エフェクトを非表示
    }
}

bool ABossEnemyShip::IsEnemydown()
{
    return bHasTransitioned;
}