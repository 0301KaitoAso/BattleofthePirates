//----------------------------------------------------------
// ファイル名		：GameUtility.h
// 概要				：どこでも呼び出せる共通機能をまとめたユーティリティクラス
// 作成者			：23CU0138 山本緋色
//----------------------------------------------------------

// インクルードガード
#pragma once

// 前方宣言
class FString;
class UTestWidget;
class AActor;

class CGameUtility
{
	// ユーティリティクラスのため、メンバ関数はpublicに
public:
	// タグからActorを取得
	static AActor* GetActorFromTag(AActor* _pOwnerActor, const FName& _tag);

	// 処理落ち補正値を取得
	static float GetFpsCorrection(float _deltaTime);
};