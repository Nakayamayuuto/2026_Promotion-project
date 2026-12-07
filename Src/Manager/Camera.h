#pragma once
#include <DxLib.h>
class Player;

class Camera
{
public:
	// カメラの初期位置
	static constexpr VECTOR DEFAULT_POS =
	{ 0.0f, 1000.0f, -1000.0f };

	// カメラの初期角度(度数(デグリー)->ラジアン)
	// 度数 × π ÷ １８０度 = 弧度
	static constexpr VECTOR DEFAULT_ANGLES =
	{ 30.0f * DX_PI_F / 180.0f, 0.0f, 0.0f };

	// カメラの初期角度(ラジアン->度数)
	// 弧度 × １８０度 ÷ π = 度数
	static constexpr VECTOR DEFAULT_DEGLES =
	{ 0.5235988f * 180.0f / DX_PI_F, 0.0f, 0.0f };

	// カメラクリップ：NEAR
	static constexpr float CAMERA_NEAR = 3.0f;

	// カメラクリップ：FAR
	static constexpr float CAMERA_FAR = 5000.0f;

	// カメラスピード(移動)
	static constexpr float SPEED_MOVE = 10.0f;

	// カメラスピード(度)
	static constexpr float SPEED_ANGLE_DEG = 1.0f;

	// 通常時のプレイヤ追従カメラZ座標
	static constexpr float NORMAL_PLYER_POS_Z = 1000.0f;

	// クリア時のプレイヤー追従カメラZ座標
	static constexpr float CLEAR_PLAYER_POS_Z = 100.0f;

	// クリア時Y方向に上げる
	static constexpr float CLEAR_OFFSET_Y = 150.0f;


	Camera(void);

	~Camera(void);

	// 初期化
	void Init(void);

	// 更新
	void Update(void);

	// 描画前のカメラ設定
	void SetBeforeDraw(void);

	// デバッグ用描画
	void DrawDebug(void);

	// 解放
	void Release(void);

	// 追従対象の設定
	void SetFollow(Player* player);

	// カメラをリセットする関数
	void Reset(void);


	// ゲッター


	// セッター

	// ゲームクリア状態を設定する
	void SetGameClear(bool isClear);

private:

	// カメラの追従対象
	Player* player_;

	// カメラの位置
	VECTOR pos_ = VGet(0.0f, 0.0f, 0.0f);

	// カメラ角度(rad)
	VECTOR angles_ = VGet(0.0f, 0.0f, 0.0f);

	// カメラ角度(度数)
	VECTOR degles_ = VGet(0.0f, 0.0f, 0.0f);

	// クリアしたかどうかの判定
	bool isGameClear_ = false;

};

