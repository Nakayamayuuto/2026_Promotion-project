#pragma once
#include <DxLib.h>
#include "WeaponBase.h"

class Player;

class WeaponBoomeran : public WeaponBase
{

public:

	// 折り返し間隔
	static constexpr int TURN_INTERVAL = 50;

	// 回転速度
	static constexpr float ROT_SPPED = 25.0f;

	// プレイヤーのキャッチ距離
	static constexpr float CATCH_DIST = 50.0f;

	// ブーメランの状態
	enum class STATE
	{
		FORWARD,  // 前方へ移動
		RETRUN    // プレイヤーのもとへ帰ってくる
	};

	// コンストラクタ
	WeaponBoomeran(void);

	// デストラクタ
	~WeaponBoomeran(void);

	// 更新
	void Update(void) override;

	// 描画
	void Draw(void) override;

	// 解放
	void Release(void) override;

	// 武器を使用する
	void Use(VECTOR pos, VECTOR dir) override;

	
	// セッター
	// プレイヤーをセット
	void SetPlayer(Player* player){player_ = player;}


protected:

	// 画像やモデルなどのロード
	void Load(void) override;

	// パラメータ設定
	void SetParam(void) override;

	// 武器の移動処理
	void Move(void) override;


private:

	// プレイヤーのインスタンス
	Player* player_;

	// 弾の生存期間
	int cntAlive_ = 100;

	// 発射してからの経過時間
	int cntMove_ = 0;

	// 状態
	STATE state_;


};

