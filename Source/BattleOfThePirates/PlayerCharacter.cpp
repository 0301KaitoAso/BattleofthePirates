//-----------------------------------------
// ファイル名		：PlayerCharacter.cpp
// 概要				：プレイヤーキャラクター制御
// 作成者			：23cu0335 矢越栄吉
//-----------------------------------------

// インクルード
#include "PlayerCharacter.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "CannonBallNormal.h"
#include "CannonBallSpecial.h"
#include "Sound/SoundBase.h"
#include "Kismet/GameplayStatics.h" 
#include "GameManager.h"
#include "GameFramework/CharacterMovementComponent.h"

// コンストラクタ
APlayerCharacter::APlayerCharacter()
	: m_maxHP(50.f)
	, m_currentHP(0.f)
	, m_damageUI(nullptr)
	, m_damageUIInstance(nullptr)
	, m_damageUIDisplayTime(0.3f)
	, m_pDefaultMesh(nullptr)
	, m_pBodyMesh(nullptr)
	, m_pSpringArm(nullptr)
	, m_springArmLenght(450.f)
	, m_springArmLenghtDash(470.f)
	, m_springArmChangeSpeed(10.0f)
	, m_pDefaultCamera(nullptr)
	, m_pLeftCamera(nullptr)
	, m_pRightCamera(nullptr)
	, m_pCurrentCamera(nullptr)
	, m_cameraRotateInput(FVector2D::ZeroVector)
	, m_cameraCountInput(0)
	, m_dCameraPitchLimit(FVector2D(-70.f, -15.f))
	, m_lrCameraPitchLimit(FVector2D(-10.f, 20.f))
	, m_lCameraYawLimit(FVector2D(-112.5f, -67.5f))
	, m_rCameraYawLimit(FVector2D(67.5f, 112.5f))
	, m_dashSpeed(3.f)
	, m_dashMaxDurationTime(3.f)
	, m_dashDurationTime(0.f)
	, m_dashPassesProportion(3.f)
	, m_bIsDashing(false)
	, m_pDashSound(nullptr)
	, m_bIsDashSound(false)
	, m_cannonBallNormal(nullptr)
	, m_aimingUI(nullptr)
	, m_aimingUIInstance(nullptr)
	, m_bIsAiming(false)
	, m_pFiringSound(nullptr)
	, m_firingInterval(1.f)
	, m_firingLastTime(0.f)
	, m_specialAttack(nullptr)
	, m_pSpecialAttackSound(nullptr)
	, m_forwardLocation(300.f)
	, m_bIsSpecialAttack(false)
	, m_bMaxCharge(false)
	, m_currentSpecialCharge(0.f)
	, m_maxSpecialCharge(5.f)	
	, m_explosion(nullptr)
	, m_swaySize(0.05f)
	, m_swaySpeed(0.3f)
	, m_moveSpeed(0.5f)
	, m_rotateRollLimit(10.f)
	, m_rotateRollSpeed(2.5f)
	, m_rotateInput(0.f)
	, m_forwardVec(GetActorForwardVector())
	, m_bIsBossEnemyKill(false)
	, m_bCanControl(true)
	, bHasTransitioned(false)
	, LevelName("")
{
	// 毎フレーム、このクラスのTick()を呼ぶかどうかを決めるフラグ
	// 必要に応じて、パフォーマンス向上のために切ることもできる。
	PrimaryActorTick.bCanEverTick = true;

	// デフォルトプレイヤーとして設定
	AutoPossessPlayer = EAutoReceiveInput::Player0;

	// ---------------------------------------------------------------------------
	// メッシュ初期設定
	// ---------------------------------------------------------------------------
	// 通常のメッシュを生成
	m_pDefaultMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("m_pDefaultMeshComponent"));
	// ルートコンポーネントににアタッチ
	if (m_pDefaultMesh)
	{
		m_pDefaultMesh->SetupAttachment(RootComponent);
	}

	// 胴体のメッシュを生成
	m_pBodyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("m_pBodyMeshComponent"));
	// ルートコンポーネントににアタッチ
	if (m_pDefaultMesh)
	{
		m_pBodyMesh->SetupAttachment(RootComponent);
	}

	// 7つの大砲の通常メッシュコンポーネントを生成
	// 0.船の先端
	// 1.2.3船の左
	// 4.5.6船の右
	for (int32 i = 0; i < 7; ++i)
	{
		UStaticMeshComponent* pCannonDefaultMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(*FString::Printf(TEXT("m_pCannonDefaultMesh%d"), i));
		// ルートコンポーネントにアタッチし、配列に追加
		if (pCannonDefaultMeshComponent)
		{
			pCannonDefaultMeshComponent->SetupAttachment(m_pDefaultMesh);
			m_pCannonDefaultMesh.Add(pCannonDefaultMeshComponent);
		}
	}

	// 7つの大砲の胴体メッシュコンポーネントを生成
	// 0.船の先端
	// 1.2.3船の左
	// 4.5.6船の右
	for (int32 i = 0; i < 7; ++i)
	{
		UStaticMeshComponent* pCannonBodyMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(*FString::Printf(TEXT("m_pCannonBodyMesh%d"), i));
		// ルートコンポーネントにアタッチし、配列に追加
		if (pCannonBodyMeshComponent)
		{
			pCannonBodyMeshComponent->SetupAttachment(m_pBodyMesh);
			m_pCannonBodyMesh.Add(pCannonBodyMeshComponent);
		}
	}

	// ---------------------------------------------------------------------------
	// スプリングアーム初期設定
	// ---------------------------------------------------------------------------
	// オブジェクトを生成
	m_pSpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("m_pSpringArm"));
	if (m_pSpringArm)
	{
		// ルートコンポーネントにアタッチさせる
		m_pSpringArm->SetupAttachment(RootComponent);
		// アームの長さを設定
		m_pSpringArm->TargetArmLength = m_springArmLenght;
		// カメラのコリジョンテストを行うかを設定
		m_pSpringArm->bDoCollisionTest = false;
	}

	// ---------------------------------------------------------------------------
	// カメラ初期設定
	// ---------------------------------------------------------------------------
	// 通常カメラオブジェクトを生成
	m_pDefaultCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("m_pDefaultCamera"));
	// カメラをスプリングアームにアタッチさせる
	if ((m_pDefaultCamera) && (m_pSpringArm))
	{
		m_pDefaultCamera->SetupAttachment(m_pSpringArm, USpringArmComponent::SocketName);
	}

	// サイドのカメラオブジェクトを生成
	m_pLeftCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("m_pLeftCamera"));
	m_pRightCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("m_pRightCamera"));
	// サイドのカメラをルートコンポーネントにアタッチさせる
	if (m_pLeftCamera)
	{
		m_pLeftCamera->SetupAttachment(RootComponent);
	}
	if (m_pRightCamera)
	{
		m_pRightCamera->SetupAttachment(RootComponent);
	}
	
	// 初期カメラを通常カメラに設定する
	m_pCurrentCamera = m_pDefaultCamera;
	m_pCurrentCamera->SetActive(true);

	if (UWorld* World = GetWorld())
	{
		if (UGameInstance* GameInstance = World->GetGameInstance())
		{
			LevelSaveSystem = GameInstance->GetSubsystem<UGameLevelSave>();
		}
	}
}

// ゲームスタート時、または生成時に呼ばれる
void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	// サイドカメラを非アクティブ化
	m_pLeftCamera->SetActive(false);
	m_pRightCamera->SetActive(false);

	// 現在のダッシュ使用可能時間を最大にする
	m_dashDurationTime = m_dashMaxDurationTime;

	// 初期HPを最大HPに設定する
	m_currentHP = m_maxHP;

	// ダメージUIを生成する
	if (m_damageUI)
	{
		m_damageUIInstance = CreateWidget<UUserWidget>(GetWorld(), m_damageUI);
		if (m_damageUIInstance)
		{
			m_damageUIInstance->AddToViewport();
			// 非表示にする
			m_damageUIInstance->SetVisibility(ESlateVisibility::Hidden);
		}
	}

	// 照準UIを生成する
	if (m_aimingUI)
	{
		m_aimingUIInstance = CreateWidget<UUserWidget>(GetWorld(), m_aimingUI);
		if (m_aimingUIInstance)
		{
			m_aimingUIInstance->AddToViewport();
			// 非表示にする
			m_aimingUIInstance->SetVisibility(ESlateVisibility::Hidden);
		}
	}
}

// 毎フレームの更新処理
void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//UE_LOG(LogTemp, Warning, TEXT("m_cameraCountInput: %d"), m_cameraCountInput);

	// プレイヤーの前方を取得
	m_forwardVec = GetActorForwardVector();

	// 船の揺れ処理
	UpdateSway(DeltaTime);

	// カメラ更新処理
	UpdateCamera(DeltaTime);

	// 移動処理
	UpdateMove(DeltaTime);

	// サイド回転処理
	UpdateRotate(DeltaTime);

	// ダッシュ処理
	UpdateDash(DeltaTime);
}

// 各入力関係メソッドとのバインド処理
void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// カメラの回転
	InputComponent->BindAxis("CameraPitch", this, &APlayerCharacter::Cam_RotatePitch);
	InputComponent->BindAxis("CameraYaw", this, &APlayerCharacter::Cam_RotateYaw);

	// サイドカメラの切り替え	
	// 押した時
	InputComponent->BindAction("LeftCamera", IE_Pressed, this, &APlayerCharacter::Cam_Left);
	InputComponent->BindAction("RightCamera", IE_Pressed, this, &APlayerCharacter::Cam_Right);
	// 離した時
	InputComponent->BindAction("LeftCamera", IE_Released, this, &APlayerCharacter::Cam_Default);
	InputComponent->BindAction("RightCamera", IE_Released, this, &APlayerCharacter::Cam_Default);

	// 旋回
	InputComponent->BindAxis("Turning", this, &APlayerCharacter::Chara_Rotate);

	// ダッシュ
	// 押した時
	InputComponent->BindAction("Dash", IE_Pressed, this, &APlayerCharacter::Chara_StratDash);
	// 離した時
	InputComponent->BindAction("Dash", IE_Released, this, &APlayerCharacter::Chara_StopDash);

	// 大砲発射
	InputComponent->BindAction("Firing", IE_Pressed, this, &APlayerCharacter::Chara_FiringCannon);

	// スペシャル攻撃
	InputComponent->BindAction("SpecialAttack", IE_Pressed, this, &APlayerCharacter::Chara_SpecialAttack);

	// 移動停止
	InputComponent->BindAction("Pause", IE_Pressed, this, &APlayerCharacter::Chara_Pause);
}

//HP変化を外部から呼び出せる処理
void APlayerCharacter::TakeDamage(float _damage)
{
	// ダメージを受けていない時は実行しない
	if (_damage <= 0.f) { return; }
	// HPが０以下の時は実行しない
	if (m_currentHP <= 0.f) { return; }
	// ボスを倒していたら実行しない
	if (m_bIsBossEnemyKill) { return; }

	// ダメージ分HPを減少させる
	// スペシャル攻撃使用時はダメージを半減させる
	if (m_bIsSpecialAttack)
	{
		m_currentHP -= _damage / 2.f;
	}
	else
	{
		m_currentHP -= _damage;
	}

	// HPが負の値にならないように補正する
	// 第一引数：補正する変数
	// 第二引数：最小値
	// 第三引数：最大値
	m_currentHP = FMath::Clamp(m_currentHP, 0.f, m_maxHP);

	// ダメージを受けた時の演出
	TakeDamageDirection();

	// HPが0になった場合
	if (m_currentHP <= 0.f && !bHasTransitioned)
	{
		// 現在のレベル名を保存
		FString CurrentLevelName = GetCurrentLevelName();
		if (LevelSaveSystem)
		{
			LevelSaveSystem->SaveLevelName(CurrentLevelName);
		}

		// 爆発エフェクト・サウンドを表示
		if (m_explosion)
		{
			FVector currentLocation = GetActorLocation();
			AActor* pExplosion = GetWorld()->SpawnActor<AActor>(m_explosion, currentLocation, FRotator::ZeroRotator);
		}
		
		// プレイヤーが破壊された際にGameManagerに通知
		AGameManager* pGameManager = Cast<AGameManager>(UGameplayStatics::GetActorOfClass(GetWorld(), AGameManager::StaticClass()));
		if (pGameManager)
		{
			// 3秒後にレベル遷移を開始
			pGameManager->StartLevelTransitionTimer(3.0f, "GameOver");
			bHasTransitioned = true;
		}
		// 操作停止
		m_bCanControl = false;
	}
}

// ダメージを受けた時の演出処理
void APlayerCharacter::TakeDamageDirection()
{
	// カメラを揺らす
	if (m_cameraShake)
	{
		// 第一引数：呼び出し元のクラス
		// 第二引数：カメラシェイククラス
		// 第三引数：現在の位置
		// 第四引数：揺れ範囲の最小値
		// 第五引数：揺れ範囲の最大値
		UGameplayStatics::PlayWorldCameraShake(this, m_cameraShake, GetActorLocation(), 0.f, 1000.f);
	}
	

	// ダメージUIを表示
	if (m_damageUIInstance)
	{
		m_damageUIInstance->SetVisibility(ESlateVisibility::Visible);
	}
	// 表示時間が過ぎたら非表示にする
	GetWorld()->GetTimerManager().SetTimer(m_damageUItimerHandle, [this]()
		{
			if (m_damageUIInstance && IsValid(this))
			{
				m_damageUIInstance->SetVisibility(ESlateVisibility::Hidden);
			}
		}, m_damageUIDisplayTime, false);
}

// 現在のレベルの名前を取得する関数
FString APlayerCharacter::GetCurrentLevelName()
{
	// 現在のワールドを取得
	UWorld* World = GetWorld();
	if (World)
	{
		// ワールド名を取得
		FString GetLevelName = World->GetMapName();

		// 、"_Level"を削除
		GetLevelName.RemoveFromStart(TEXT("UEDPIE_0_"));

		return GetLevelName;

	}

	return LevelName;
}

// 船の揺れ処理
void APlayerCharacter::UpdateSway(float _deltaTime)
{
	// 操作可能の場合のみ実行
	if (!m_bCanControl) { return; }
	// スペシャル攻撃使用時は実行しない
	if (m_bIsSpecialAttack) { return; }
	
	// 現在の時間を取得
	float time = GetWorld()->GetTimeSeconds();

	// 現在のFPSを測定
	float fps = 1.0f / _deltaTime;
	// 処理落ちしても、一定速度でカメラが回るように修正
	float rotateCorrection = 60.0f / fps;

	// 揺れを計算
	float sway = FMath::Sin(time * m_swaySpeed * PI) * m_swaySize * rotateCorrection;

	// 通常カメラの場合
	if (m_pCurrentCamera == m_pDefaultCamera)
	{
		// 現在の回転を取得
		FRotator currentRotationDefault = m_pDefaultMesh->GetRelativeRotation();
		// 揺れの計算をRollに格納
		currentRotationDefault.Roll += sway;

		// 揺れを更新
		m_pDefaultMesh->SetRelativeRotation(currentRotationDefault);
	}
	// サイドカメラの場合
	else
	{
		// 現在の回転を取得
		FRotator currentRotationSide = GetActorRotation();
		// 揺れの計算をPitchに格納
		currentRotationSide.Pitch += sway;

		// 揺れを更新
		SetActorRotation(currentRotationSide);
	}
}

// カメラ更新処理
void APlayerCharacter::UpdateCamera(float _deltaTime)
{	
	// 照準の表示非表示
	m_aimingUIInstance->SetVisibility(m_bIsAiming ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	
	// 現在のFPSを測定
	float fps = 1.0f / _deltaTime;
	// 処理落ちしても、一定速度でカメラが回るように修正
	float rotateCorrection = 60.0f / fps;

	// ルートオブジェクトを中心に、スプリングアームについているカメラを回転させる
	// 通常カメラの場合
	if (m_pCurrentCamera == m_pDefaultCamera)
	{
		// 表示切り替え処理
		SwitchDisplay();

		// カメラの新しい回転を求める
		// 現在の回転を取得
		FRotator newRotation = m_pSpringArm->GetRelativeRotation();

		// Yawは入力した分回す
		newRotation.Yaw += m_cameraRotateInput.X * rotateCorrection;

		// Pitchに関しては、上下の制限速度の範囲で切る
		newRotation.Pitch = FMath::Clamp(newRotation.Pitch + (m_cameraRotateInput.Y * rotateCorrection), m_dCameraPitchLimit.X, m_dCameraPitchLimit.Y);

		// 新しい回転を反映
		m_pSpringArm->SetRelativeRotation(newRotation);
	}

	// サイドカメラの場合
	else
	{
		// 表示切り替え処理
		SwitchDisplay();
		
		// カメラの新しい回転を求める
		// 現在の回転を取得
		FRotator newRotation = m_pCurrentCamera->GetRelativeRotation();

		// Pitchを上下の制限速度の範囲で切る
		newRotation.Pitch = FMath::Clamp(newRotation.Pitch + (m_cameraRotateInput.Y * rotateCorrection), m_lrCameraPitchLimit.X, m_lrCameraPitchLimit.Y);

		// 左カメラの場合
		if (m_pCurrentCamera == m_pLeftCamera)
		{
			// Yawをサイドの制限速度の範囲で切る
			newRotation.Yaw = FMath::Clamp(newRotation.Yaw + (m_cameraRotateInput.X * rotateCorrection), m_lCameraYawLimit.X, m_lCameraYawLimit.Y);
		}
		// 右カメラの場合
		if (m_pCurrentCamera == m_pRightCamera)
		{
			// Yawをサイドの制限速度の範囲で切る
			newRotation.Yaw = FMath::Clamp(newRotation.Yaw + (m_cameraRotateInput.X * rotateCorrection), m_rCameraYawLimit.X, m_rCameraYawLimit.Y);
		}
		// 新しい回転を反映
		m_pCurrentCamera->SetRelativeRotation(newRotation);
	}
}

// 表示切り替え処理
void APlayerCharacter::SwitchDisplay()
{
	// 現在のカメラを確認
	const bool bIsDefaultCamera = (m_pCurrentCamera == m_pDefaultCamera);

	// 照準の切り替え
	m_bIsAiming = !bIsDefaultCamera;

	// 船のメッシュの切り替え
	m_pDefaultMesh->SetVisibility(bIsDefaultCamera);
	m_pBodyMesh->SetVisibility(!bIsDefaultCamera);

	// 大砲のメッシュの切り替え
	for (auto* mesh : (bIsDefaultCamera ? m_pCannonDefaultMesh : m_pCannonBodyMesh))
	{
		mesh->SetVisibility(true);
	}
	for (auto* mesh : (bIsDefaultCamera ? m_pCannonBodyMesh : m_pCannonDefaultMesh))
	{
		mesh->SetVisibility(false);
	}
}

// カメラ切り替え処理
void APlayerCharacter::SwitchCamera(UCameraComponent* _newCamera, float _cameraYaw)
{
	// 操作可能の場合のみ実行
	if (!m_bCanControl) { return; }
	// スペシャル攻撃使用時は実行しない
	if (m_bIsSpecialAttack) { return; }
	
	// 現在のカメラを停止する
	if (m_pCurrentCamera)
	{
		m_pCurrentCamera->SetActive(false);
	}
	// 新しいカメラを設定する
	m_pCurrentCamera = _newCamera;
	m_pCurrentCamera->SetActive(true);

	// カメラのYawの回転を初期化
	FRotator newRotation = m_pCurrentCamera->GetRelativeRotation();
	newRotation.Yaw = _cameraYaw;
	m_pCurrentCamera->SetRelativeRotation(newRotation);

	// メッシュのRollの回転を初期化
	FRotator currentRotationDefault = m_pDefaultMesh->GetRelativeRotation();
	currentRotationDefault.Roll = 0.0f;
	m_pDefaultMesh->SetRelativeRotation(currentRotationDefault);

	// プレイヤーのPitchの回転を初期化
	FRotator currentRotationSide = GetActorRotation();
	currentRotationSide.Pitch = 0.0f;
	SetActorRotation(currentRotationSide);
}

// 移動処理
void APlayerCharacter::UpdateMove(float _deltaTime)
{
	// 操作可能の場合のみ実行
	if (!m_bCanControl) { return; }
	// スペシャル攻撃使用時は実行しない
	if (m_bIsSpecialAttack) { return; }
	// ダッシュ未使用の場合のみ実行
	if (m_bIsDashing) { return; }
	
	// プレイヤーを前進させる
	// 第一引数：移動方向
	// 第二引数：移動速度
	AddMovementInput(m_forwardVec, m_moveSpeed);
}

// 旋回処理
void APlayerCharacter::UpdateRotate(float _deltaTime)
{
	// 操作可能の場合のみ実行
	if (!m_bCanControl) { return; }

	// 現在のFPSを測定
	float fps = 1.0f / _deltaTime;
	// 処理落ちしても、一定速度で回るように修正
	float rotateCorrection = 60.0f / fps;

	// スペシャル攻撃使用時は実行しない
	if (!m_bIsSpecialAttack)
	{
		// プレイヤーのYawを回転させる
		AddControllerYawInput(m_rotateInput * rotateCorrection);
		// 通常カメラの場合
		if (m_pCurrentCamera == m_pDefaultCamera)
		{
			// スプリングアームの新しい回転を求める
			// 現在の回転を取得
			FRotator newRotation = m_pSpringArm->GetRelativeRotation();

			// スプリングアーム逆回転の値
			float reverseRotation = 2.5f;

			// 旋回と共にスプリングアームが回らないようにスプリングアームを逆回転する値
			newRotation.Yaw -= m_rotateInput * rotateCorrection * reverseRotation;
			// 新しい回転を反映
			m_pSpringArm->SetRelativeRotation(newRotation);
		}
	}
	
	// デフォルトメッシュのRoll回転（軸がずれているためPitchの値を変更する）
	// 現在の回転を取得
	FRotator currentRotationDefault = m_pDefaultMesh->GetRelativeRotation();
	// 入力中かつスペシャル攻撃未実行の場合 
	if (m_rotateInput != 0.f && !m_bIsSpecialAttack)
	{
		// デフォルトメッシュを回転させる値
		// Pitchを上下の制限速度の範囲で切る
		currentRotationDefault.Pitch = FMath::Clamp(currentRotationDefault.Pitch - (m_rotateInput * rotateCorrection / m_rotateRollSpeed), -m_rotateRollLimit, m_rotateRollLimit);
	}
	// 未入力かつスペシャル攻撃実行中の場合
	else if (m_rotateInput == 0.f || m_bIsSpecialAttack)
	{
		// デフォルトメッシュの回転を徐々に０に戻す値
		currentRotationDefault.Pitch = FMath::Lerp(currentRotationDefault.Pitch, 0.f, _deltaTime);
	}
	// デフォルトメッシュの回転を更新
	m_pDefaultMesh->SetRelativeRotation(currentRotationDefault);
}

// ダッシュ処理
void APlayerCharacter::UpdateDash(float _deltaTime)
{	
	// 現在のスプリングアームの長さを取得する
	float currentspringArmLenght = m_pSpringArm->TargetArmLength;
	
	// ダッシュ中の場合
	if (m_bIsDashing)
	{
		// ダッシュ使用可能時間を減らす
		m_dashDurationTime -= _deltaTime;

		// プレイヤーのダッシュ移動
		// 第一引数：移動方向
		// 第二引数：ダッシュ速度
		AddMovementInput(m_forwardVec, m_dashSpeed);

		// ダッシュのサウンドを一度のみ再生
		if (m_pDashSound && !m_bIsDashSound)
		{
			UGameplayStatics::PlaySoundAtLocation(this, m_pDashSound, GetActorLocation());
			// ダッシュサウンド再生フラグを上げる
			m_bIsDashSound = true;
		}

		// ダッシュ時のスプリングアームより長い場合
		if (currentspringArmLenght < m_springArmLenghtDash)
		{
			// スプリングアームを短くする
			m_pSpringArm->TargetArmLength = FMath::FInterpTo(currentspringArmLenght, m_springArmLenghtDash, _deltaTime, m_springArmChangeSpeed);
		}		
	}
	// ダッシュ中ではない場合
	else
	{
		// ダッシュ使用可能時間を増やす
		m_dashDurationTime += _deltaTime / m_dashPassesProportion;
		
		// 上限まで達したらその値に補正
		if (m_dashDurationTime >= m_dashMaxDurationTime)
		{
			m_dashDurationTime = m_dashMaxDurationTime;
		}

		// ダッシュ時のスプリングアームより短い場合
		if (currentspringArmLenght > m_springArmLenght)
		{
			// スプリングアームを長くする
			m_pSpringArm->TargetArmLength = FMath::FInterpTo(currentspringArmLenght, m_springArmLenght, _deltaTime, m_springArmChangeSpeed);
		}
	}

	// ダッシュ時間が無くなった場合
	if (m_dashDurationTime <= 0.0f)
	{
		// ダッシュ終了
		Chara_StopDash();
	}	
}

// 大砲発射処理
void APlayerCharacter::FiringCannon()
{
	// 発射位置を格納する変数
	TArray<FVector> spawnLocation;
	spawnLocation.Empty();
	// 発射向きを格納する変数
	FRotator spawnRotation = FRotator::ZeroRotator;

	// 左カメラの場合
	if (m_pCurrentCamera == m_pLeftCamera)
	{
		// 向きを設定
		spawnRotation = m_pLeftCamera->GetComponentRotation();
		// それぞれの発射位置を設定（船の先端から順に）
		spawnLocation.Add(m_pCannonBodyMesh[1]->GetComponentLocation());
		spawnLocation.Add(m_pCannonBodyMesh[2]->GetComponentLocation());
		spawnLocation.Add(m_pCannonBodyMesh[3]->GetComponentLocation());
	}
	// 右カメラの場合
	if (m_pCurrentCamera == m_pRightCamera)
	{
		// 向きを設定
		spawnRotation = m_pRightCamera->GetComponentRotation();
		// それぞれの発射位置を設定（船の先端から順に）
		spawnLocation.Add(m_pCannonBodyMesh[4]->GetComponentLocation());
		spawnLocation.Add(m_pCannonBodyMesh[5]->GetComponentLocation());
		spawnLocation.Add(m_pCannonBodyMesh[6]->GetComponentLocation());
	}

	// ３つの砲弾をスポーンさせる
	for (int32 i = 0; i < spawnLocation.Num(); ++i)
	{
		// 第一引数：スポーンするアクター
		// 第二引数：発射位置
		// 第三引数：発射向き（初期状態）
		ACannonBallNormal* pCannonBallNormal = GetWorld()->SpawnActor<ACannonBallNormal>(m_cannonBallNormal, spawnLocation[i], FRotator::ZeroRotator);
		if (pCannonBallNormal)
		{
			// 発射向きを砲弾に渡す
			pCannonBallNormal->ReceiveDirection(spawnRotation.Vector());
		}

		// 大砲発射のサウンドを再生
		UGameplayStatics::PlaySoundAtLocation(this, m_pFiringSound, GetActorLocation());
	}
}

// スペシャル攻撃処理
void APlayerCharacter::SpecialAttack()
{
	// 使用フラグを上げる
	m_bIsSpecialAttack = true;

	// 最大まで溜まったフラグを下げる
	m_bMaxCharge = false;

	// チャージ量をリセット
	m_currentSpecialCharge = 0.0f;
	
	// 発射位置を設定
	FVector spawnLocation = GetActorLocation();
	// 前方
	spawnLocation += GetActorForwardVector() * m_forwardLocation;
	// 高さ
	spawnLocation.Z += m_heightLocation;

	// 発射向きを設定
	FRotator spawnRotation = GetActorRotation();
	
	// 第一引数：スポーンするアクター
	// 第二引数：発射位置
	// 第三引数：発射向き（初期状態）
	ACannonBallSpecial* pSpecialAttack = GetWorld()->SpawnActor<ACannonBallSpecial>(m_specialAttack, spawnLocation, FRotator::ZeroRotator);
	if (pSpecialAttack)
	{
		// 発射向きを砲弾に渡す
		pSpecialAttack->ReceiveDirection(spawnRotation.Vector());
	}
}

// スペシャル攻撃終了を外部から呼び出せる処理
void APlayerCharacter::TakeFinishSpecialAttck()
{
	m_bIsSpecialAttack = false;
}

// 敵を倒した通知を外部から呼び出せる処理
void APlayerCharacter::TakeEnemyKill()
{
	// スペシャル攻撃使用時は実行しない
	if (m_bIsSpecialAttack) { return; }

	// チャージを１増やす
	m_currentSpecialCharge += 1.0f;

	// 最大までチャージしたら制限
	if (m_currentSpecialCharge >= m_maxSpecialCharge)
	{
		m_currentSpecialCharge = m_maxSpecialCharge;

		// サウンドを一度のみ再生
		if (!m_bMaxCharge)
		{
			// スペシャル攻撃が溜まったサウンドを再生
			UGameplayStatics::PlaySoundAtLocation(this, m_pSpecialAttackSound, GetActorLocation());
			// 最大まで溜まったフラグを上げる
			m_bMaxCharge = true;
		}
	}
}

// ボスを倒した通知を外部から呼び出せる処理
void APlayerCharacter::TakeBossEnemyKill()
{
	m_bIsBossEnemyKill = true;
}

// ---------------------------------------------------------------------------
// 入力処理
// ---------------------------------------------------------------------------	

// 【入力バインド】カメラ回転：Pitch（Y軸）
void APlayerCharacter::Cam_RotatePitch(float _axisValue)
{
	m_cameraRotateInput.Y = _axisValue;
}
// 【入力バインド】カメラ回転：Yaw（Z軸）
void APlayerCharacter::Cam_RotateYaw(float _axisValue)
{
	m_cameraRotateInput.X = _axisValue;
}

// 【入力バインド】カメラ切り替え：通常
void APlayerCharacter::Cam_Default()
{
	//// カメラ入力数をデクリメント
	//--m_cameraCountInput;
	//// 入力中なら実行しない
	//if (m_cameraCountInput != 0) { return; }	
	// カメラが通常の場合実行しない
	if (m_pCurrentCamera == m_pDefaultCamera) { return; }

	// 修正するカメラのYaw
	const float cameraYaw = 0.f;
	// カメラ切り替え処理
	SwitchCamera(m_pDefaultCamera, cameraYaw);
}
// 【入力バインド】カメラ切り替え：左
void APlayerCharacter::Cam_Left()
{
	//if (m_cameraCountInput < 2)
	//{
	//	// カメラ入力数をインクリメント
	//	++m_cameraCountInput;
	//}

	// カメラが通常の場合のみ実行
	if (m_pCurrentCamera != m_pDefaultCamera) { return; }

	// 修正するカメラのYaw
	const float cameraYaw = -90.f;
	// カメラ切り替え処理
	SwitchCamera(m_pLeftCamera, cameraYaw);
}
// 【入力バインド】カメラ切り替え：右
void APlayerCharacter::Cam_Right()
{
	//if (m_cameraCountInput < 2)
	//{
	//	// カメラ入力数をインクリメント
	//	++m_cameraCountInput;
	//}

	// カメラが通常の場合のみ実行
	if (m_pCurrentCamera != m_pDefaultCamera) { return; }

	// 修正するカメラのYaw
	const float cameraYaw = 90.f;
	// カメラ切り替え処理
	SwitchCamera(m_pRightCamera, cameraYaw);
}

// 【入力バインド】旋回
void APlayerCharacter::Chara_Rotate(float _axisValue)
{	
	m_rotateInput = _axisValue;
}

// 【入力バインド】ダッシュ開始
void APlayerCharacter::Chara_StratDash()
{
	// 操作可能の場合のみ実行
	if (!m_bCanControl) { return; }
	// スペシャル攻撃使用時は実行しない
	if (m_bIsSpecialAttack) { return; }

	// ダッシュフラグを上げる
	m_bIsDashing = true;
}

// 【入力バインド】ダッシュ終了
void APlayerCharacter::Chara_StopDash()
{
	// ダッシュ終了
	m_bIsDashing = false;
	// ダッシュサウンド再生フラグを下げる
	m_bIsDashSound = false;
}

// 【入力バインド】大砲発射
void APlayerCharacter::Chara_FiringCannon()
{
	// 操作可能の場合のみ実行
	if (!m_bCanControl) { return; }
	// スペシャル攻撃使用時は実行しない
	if (m_bIsSpecialAttack) { return; }
	// サイドカメラの場合のみ実行
	if (m_pCurrentCamera == m_pDefaultCamera) { return; }
	// 現在の時間をチェックして、撃てるかどうかを確認
	if (GetWorld()->GetTimeSeconds() < m_firingInterval + m_firingLastTime) { return; }
	
	// 撃った時間を更新
	m_firingLastTime = GetWorld()->GetTimeSeconds();
	// 大砲発射処理
	FiringCannon();
}

// 【入力バインド】スペシャル攻撃
void APlayerCharacter::Chara_SpecialAttack()
{
	// カメラが通常の場合のみ実行
	if (m_pCurrentCamera != m_pDefaultCamera) { return; }
	// 操作可能の場合のみ実行
	if (!m_bCanControl) { return; }
	// スペシャル攻撃使用時は実行しない
	if (m_bIsSpecialAttack) { return; }
	// ダッシュ未使用の場合のみ実行
	if (m_bIsDashing) { return; }
	// 最大までチャージされていなければ実行しない
	if (!(m_currentSpecialCharge == m_maxSpecialCharge)) { return; }

	// スペシャル攻撃処理
	SpecialAttack();
}

// 【入力バインド】移動停止（デバッグ用）
void APlayerCharacter::Chara_Pause()
{
	//m_bCanControl = !m_bCanControl;
}

bool APlayerCharacter::IsPlayerdown()
{
	return bHasTransitioned;
}