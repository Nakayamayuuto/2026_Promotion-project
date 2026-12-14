#pragma once
#include <vector>

class Player;

class HpManager
{

public:

	// 縮小アニメーションにかかる時間
	static constexpr float SHRINK_SPEED = 0.03f;

	// ハートの状態
	enum class HEART_STATE
	{
		NORMAL, // 通常（HPあり）
		SHRINK, // ダメージを受けて縮小中
		LOST    // HPなし
	};

	// ハート1個分の構造体
	struct Heart
	{
		int x = 0;
		int y = 0;
		float scale = 1.0f;
		HEART_STATE state = HEART_STATE::NORMAL;
	};


	// ＨＰ描画の開始座標(X)
	static constexpr int START_X = 60;

	// ＨＰ描画の開始座標(Y)
	static constexpr int START_Y = 50;

	// ＨＰアイコンの描画幅
	static constexpr int HP_ICON_WIDTH = 100;

	// コンストラクタ
	HpManager(Player* player);

	// デストラクタ
	~HpManager(void);

	void Init(void);
	void Update(void);
	void Draw(void);
	void Release(void);

private:

	// 武器種アイコン
	static constexpr int UI_WEAPON_POS_X = 61;
	static constexpr int UI_WEAPON_POS_Y = 150;

	// プレイヤー情報
	Player* player_;

	// ＨＰアイコン画像ハンドル
	int imgHeart_;

	// 失ったＨＰアイコン画像ハンドル
	int imgHeartLost_;

	// 武器画像パンチ
	int imgWeaponPunch_;

	// 武器画像斧
	int imgWeaponAxe_;

	// 武器画像ブーメラン
	int imgWeaponBoomeran_;

	// ハート配列
	std::vector<Heart> hearts_;
};

