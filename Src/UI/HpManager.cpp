#include <string>
#include <DxLib.h>
#include "../Application.h"
#include "../Object/Player.h"
#include "../Object/Weapon/WeaponBase.h"
#include "HpManager.h"

HpManager::HpManager(Player* player)
{
	player_ = player;
}

HpManager::~HpManager(void)
{
}

void HpManager::Init(void)
{
	std::string path;

	// ２Ｄ画像のロード
	path = Application::PATH_IMAGE + "Heart.png";
	imgHeart_ = LoadGraph(path.c_str());

	path = Application::PATH_IMAGE + "HeartLost.png";
	imgHeartLost_ = LoadGraph(path.c_str());

	// 武器画像のロード
	// パンチ
	path = Application::PATH_IMAGE + "Punch.png";
	imgWeaponPunch_ = LoadGraph(path.c_str());

	// 斧
	path = Application::PATH_IMAGE + "Axe.png";
	imgWeaponAxe_ = LoadGraph(path.c_str());

	// ブーメラン
	path = Application::PATH_IMAGE + "Boomeran.png";
	imgWeaponBoomeran_ = LoadGraph(path.c_str());


	// ハートの構造体の初期化
	hearts_.clear();
	int maxHp = Player::MAX_HP;
	for (int i = 0; i < maxHp; i++)
	{
		Heart heart;
		heart.x = START_X + (HP_ICON_WIDTH * i);
		heart.y = START_Y;
		heart.scale = 1.0f;
		heart.state = HEART_STATE::NORMAL;
		hearts_.push_back(heart);
	}
}

void HpManager::Update(void)
{
	// プレイヤーのHP
	int playerHp = player_->GetHp();
	int maxHp = static_cast<int>(hearts_.size());

	for (int i = 0; i < maxHp; i++)
	{
		Heart& heart = hearts_[i];

		// i+1が現在のHPより大きい場合ハートロスト
		bool isLostHp = ((i + 1) > playerHp);

		switch (heart.state)
		{
		case HEART_STATE::NORMAL:
			if (isLostHp)
			{
				// ダメージを受けたらSHRINKステートへ遷移
				heart.state = HEART_STATE::SHRINK;
			}
			break;
		case HEART_STATE::SHRINK:
			// スケールを徐々に0.0fに近づける
			heart.scale -= SHRINK_SPEED;
			if (heart.scale <= 0.0f)
			{
				heart.scale = 0.0f;

				// LOSTステートへ遷移
				heart.state = HEART_STATE::LOST;
			}
			break;
		case HEART_STATE::LOST:
			// 回復アイテム等でHPが戻った場合
			if (!isLostHp)
			{
				heart.scale = 1.0f;

				// NORMALステートへ遷移
				heart.state = HEART_STATE::NORMAL;
			}
			break;
		}
	}
}

void HpManager::Draw(void)
{

	for (const Heart& heart : hearts_)
	{
		// 最初はLostハートを描画
		DrawRotaGraph(heart.x, heart.y, 1.0f, 0.0f, imgHeartLost_, TRUE);
	
		// ハートがLostしていないなら重ねて描画
		if (heart.state != HEART_STATE::LOST)
		{
			DrawRotaGraph(heart.x, heart.y, heart.scale, 0.0f, imgHeart_, TRUE);
		}

	}


	// 使用武器画像の描画
	WeaponBase::TYPE type = player_->GetUseWeapon()->GetType();

	int icon = -1;
	switch (type)
	{
	case WeaponBase::TYPE::PUNCH:
		icon = imgWeaponPunch_;
		break;
	case WeaponBase::TYPE::AXE:
		icon = imgWeaponAxe_;
		break;
	case WeaponBase::TYPE::BOOMERAN:
		icon = imgWeaponBoomeran_;
		break;
	}
	DrawRotaGraph(UI_WEAPON_POS_X, UI_WEAPON_POS_Y, 1.0f, 0.0f, icon, TRUE);

}

void HpManager::Release(void)
{
	// ２Ｄ画像のメモリ解放
	DeleteGraph(imgHeart_);
	DeleteGraph(imgHeartLost_);

	// 武器画像のメモリ解放
	DeleteGraph(imgWeaponPunch_);
	DeleteGraph(imgWeaponAxe_);
	DeleteGraph(imgWeaponBoomeran_);
}
