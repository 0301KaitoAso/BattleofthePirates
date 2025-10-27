//-----------------------------------------
// ファイル名		：PlayerCharacter.h
// 概要				：プレイヤーキャラクター制御
// 作成者			：23cu0335 矢越栄吉
//-----------------------------------------

// インクルードガード
#pragma once

// インクルード
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Blueprint/UserWidget.h"
#include "Camera/CameraShakeBase.h"
#include "GameLevelSave.h"
#include "PlayerCharacter.generated.h"

// 前方宣言
class StaticMeshComponent;
class USpringArmComponent;
class UCameraComponent;
class USoundBase;
class ACannonBallNormal;
class ACannonBallSpecial;

UCLASS()
class BATTLEOFTHEPIRATES_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// コンストラクタ
	APlayerCharacter();

protected:
	// ゲームスタート時、またｈ生成時に呼ばれる処理
	virtual void BeginPlay() override;

public:
	// 毎フレームの更新処理
	virtual void Tick(float DeltaTime) override;

	// 各入力メソッドとのバインド処理
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// HP変化を外部から呼び出せる処理
	void TakeDamage(float _damage);

	// スペシャル攻撃終了を外部から呼び出せる処理
	void TakeFinishSpecialAttck();

	// 敵を倒した通知を外部から呼び出せる処理
	void TakeEnemyKill();

	// ボスを倒した通知を外部から呼び出せる処理
	void TakeBossEnemyKill();

private:
	// ダメージを受けた時の演出処理
	void TakeDamageDirection();

	// 船の揺れ処理
	void UpdateSway(float _deltaTime);

	// カメラ更新処理
	void UpdateCamera(float _deltaTime);
	// 表示切り替え処理
	void SwitchDisplay();
	// カメラ切り替え処理
	void SwitchCamera(UCameraComponent* _newCamera, float _cameraYaw);

	// 移動処理
	void UpdateMove(float _deltaTime);

	// 旋回処理
	void UpdateRotate(float _deltaTime);

	// ダッシュ処理
	void UpdateDash(float _deltaTime);

	// 大砲発射処理
	void FiringCannon();

	// スペシャル攻撃処理
	void SpecialAttack();

private:
	// 【入力バインド】カメラ回転：Pitch（Y軸）
	void Cam_RotatePitch(float _axisValue);
	// 【入力バインド】カメラ回転：Pitch（Z軸）
	void Cam_RotateYaw(float _axisValue);

	// 【入力バインド】カメラ切り替え：左
	void Cam_Default();
	// 【入力バインド】カメラ切り替え：左
	void Cam_Left();
	// 【入力バインド】カメラ切り替え：右
	void Cam_Right();

	// 【入力バインド】旋回
	void Chara_Rotate(float _axisValue);

	// 【入力バインド】ダッシュ開始
	void Chara_StratDash();
	// 【入力バインド】ダッシュ終了
	void Chara_StopDash();

	// 【入力バインド】大砲を撃つ
	void Chara_FiringCannon();

	// 【入力バインド】スペシャル攻撃
	void Chara_SpecialAttack();

	// 【入力バインド】移動停止（デバッグ用）
	void Chara_Pause();

public:
	// ---------------------------------------------------------------------------
	// HP用
	// ---------------------------------------------------------------------------	
	UPROPERTY(EditDefaultsOnly, Category = "HP")
	float m_maxHP;									// 最大HP

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category = "HP")
	float m_currentHP;								// 現在のHP

	UPROPERTY(EditAnywhere, Category = "HP")
	TSubclassOf<UUserWidget> m_damageUI;			// ダメージUIクラスを指定

	UPROPERTY(EditAnywhere, Category = "HP")
	UUserWidget* m_damageUIInstance;				// ダメージUIクラス格納用

	UPROPERTY(EditAnywhere, Category = "HP")
	FTimerHandle m_damageUItimerHandle;				// ダメージUIタイマー

	UPROPERTY(EditAnywhere, Category = "HP")
	float m_damageUIDisplayTime;					// ダメージUIの表示時間

	UPROPERTY(EditAnywhere, Category = "HP")
	TSubclassOf<UCameraShakeBase> m_cameraShake;	// カメラの揺れ格納用

	// ---------------------------------------------------------------------------
	// ダッシュ用
	// ---------------------------------------------------------------------------
	UPROPERTY(EditAnywhere, Category = "Dash")
	float m_dashSpeed;				// ダッシュ時のスピード

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Dash")
	float m_dashMaxDurationTime;	// 最大持続時間

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Dash")
	float m_dashDurationTime;		// 使用可能時間

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category = "Dash")
	bool m_bIsDashing;				// ダッシュ中か
private:
	
	UPROPERTY(EditAnywhere, Category = "Dash")
	float m_dashPassesProportion;	// 使用時間回復の割合

	UPROPERTY(EditAnywhere, Category = "Dash")
	USoundBase* m_pDashSound;		// ダッシュサウンド格納用

	bool m_bIsDashSound;			// ダッシュサウンド再生したか

private:
	// ---------------------------------------------------------------------------
	// メッシュ用
	// ---------------------------------------------------------------------------
	UPROPERTY(EditAnywhere, Category = "StaticMesh")
	UStaticMeshComponent* m_pDefaultMesh;				// 通常のメッシュ

	UPROPERTY(EditAnywhere, Category = "StaticMesh")
	UStaticMeshComponent* m_pBodyMesh;					// 胴体のメッシュ

	UPROPERTY(EditAnywhere, Category = "StaticMesh")
	TArray<UStaticMeshComponent*> m_pCannonDefaultMesh;	// 大砲の通常メッシュの配列

	UPROPERTY(EditAnywhere, Category = "StaticMesh")
	TArray<UStaticMeshComponent*> m_pCannonBodyMesh;	// 大砲の胴体メッシュの配列

	// ---------------------------------------------------------------------------
	// スプリングアーム用
	// ---------------------------------------------------------------------------	
	UPROPERTY(EditAnywhere, Category = "SpringArm")
	USpringArmComponent* m_pSpringArm;	// スプリングアーム

	UPROPERTY(EditAnywhere, Category = "SpringArm")
	float m_springArmLenght;			// スプリングアームの長さ

	UPROPERTY(EditAnywhere, Category = "SpringArm")
	float m_springArmLenghtDash;		// ダッシュ中のスプリングアームの長さ

	UPROPERTY(EditAnywhere, Category = "SpringArm")
	float m_springArmChangeSpeed;		// スプリングアームの長さが変わるスピード

	// ---------------------------------------------------------------------------
	// カメラ用
	// ---------------------------------------------------------------------------	
	// カメラコンポーネント格納
	UPROPERTY(EditAnywhere, Category = "Camera")
	UCameraComponent* m_pDefaultCamera;		// 通常
	UPROPERTY(EditAnywhere, Category = "Camera")
	UCameraComponent* m_pLeftCamera;		// 左向き
	UPROPERTY(EditAnywhere, Category = "Camera")
	UCameraComponent* m_pRightCamera;		// 右向き
	UPROPERTY(EditAnywhere, Category = "Camera")
	UCameraComponent* m_pCurrentCamera;		// 現在のカメラを格納

	// 入力量格納
	FVector2D m_cameraRotateInput;			// 回転入力量
	int32 m_cameraCountInput;				// 入力中のカメラ数をカウント

	// 視点移動範囲
	UPROPERTY(EditAnywhere, Category = "Camera")
	FVector2D m_dCameraPitchLimit;			// 通常カメラのピッチ範囲
	UPROPERTY(EditAnywhere, Category = "Camera")
	FVector2D m_lrCameraPitchLimit;			// サイドカメラのピッチ範囲
	UPROPERTY(EditAnywhere, Category = "Camera")
	FVector2D m_lCameraYawLimit;			// 左カメラのヨウ範囲
	UPROPERTY(EditAnywhere, Category = "Camera")
	FVector2D m_rCameraYawLimit;			// 右カメラのヨウ範囲

	// ---------------------------------------------------------------------------
	// 大砲発射用
	// ---------------------------------------------------------------------------	
	UPROPERTY(EditAnywhere, Category = "Firing")
	TSubclassOf<ACannonBallNormal> m_cannonBallNormal;	// 砲弾BPのクラスを指定

	UPROPERTY(EditAnywhere, Category = "Firing")
	TSubclassOf<UUserWidget> m_aimingUI;				// 照準クラスを指定

	UPROPERTY(EditAnywhere, Category = "Firing")
	UUserWidget* m_aimingUIInstance;					// 照準クラス格納用

	bool m_bIsAiming;									// 照準を表示するか

	UPROPERTY(EditAnywhere, Category = "Firing")
	USoundBase* m_pFiringSound;							// 発射サウンド格納用

	UPROPERTY(EditAnywhere, Category = "Firing")
	float m_firingInterval;								// 次に大砲発射できる間隔

	float m_firingLastTime;								// 最後に大砲を発射した時間を格納	

	// ---------------------------------------------------------------------------
	// スペシャル攻撃用
	// ---------------------------------------------------------------------------
	UPROPERTY(EditAnywhere, Category = "Special")
	TSubclassOf<ACannonBallSpecial> m_specialAttack;	// SP攻撃BPのクラスを指定

	UPROPERTY(EditAnywhere, Category = "Special")
	USoundBase* m_pSpecialAttackSound;					// スペシャル攻撃が溜まったサウンド

	UPROPERTY(EditAnywhere, Category = "Special")
	float m_forwardLocation;							// 前方の発射位置調整
	UPROPERTY(EditAnywhere, Category = "Special")
	float m_heightLocation;								// 上下の発射位置調整

	bool m_bIsSpecialAttack;							// 使用中か

	bool m_bMaxCharge;									// 最大まで溜まったか
public:
	UPROPERTY(BlueprintReadWrite,EditAnywhere, Category = "Special")
	float m_currentSpecialCharge;						// 現在のチャージ量							
	UPROPERTY(BlueprintReadWrite,EditAnywhere, Category = "Special")
	float m_maxSpecialCharge;							// 最大チャージ量

	//----------------------------------------------------------------------------
	// レベル遷移用
	//----------------------------------------------------------------------------

public:
	// レベルの名前を取得する関数
	UFUNCTION(BlueprintCallable, Category = "Level")
	FString GetCurrentLevelName();

	FString LevelName;

	UFUNCTION(BlueprintCallable, Category = "Level")
	bool IsPlayerdown();

private:
	// レベル遷移済みかどうかを示すフラグ
	bool bHasTransitioned;	

	UGameLevelSave* LevelSaveSystem;
	
private:
	// ---------------------------------------------------------------------------
	// その他
	// ---------------------------------------------------------------------------	
	UPROPERTY(EditAnywhere, Category = "Explosion")
	TSubclassOf<AActor> m_explosion;// 爆発エフェクト・サウンド

	UPROPERTY(EditAnywhere, Category = "Sway")
	float m_swaySize;				// 揺れの大きさ
	UPROPERTY(EditAnywhere, Category = "Sway")
	float m_swaySpeed;				// 揺れの周期

	UPROPERTY(EditAnywhere, Category = "Move")
	float m_moveSpeed;				// 移動スピード

	UPROPERTY(EditAnywhere, Category = "Rotate")
	float m_rotateRollLimit;		// Rollの回転制限
	UPROPERTY(EditAnywhere, Category = "Rotate")
	float m_rotateRollSpeed;		// Rollの回転スピード	
	float m_rotateInput;			// キャラ回転入力量

	FVector m_forwardVec;			// プレイヤーの前方を取得

	bool m_bIsBossEnemyKill;		// ボス敵を倒したか

	bool m_bCanControl;				// 操作可能な状態か

};