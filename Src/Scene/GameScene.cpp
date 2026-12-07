#include <EffekseerForDXLib.h>
#include "../Application.h"
#include "../Object/Grid.h"
#include "../Object/Stage/BlockManager.h"
#include "../Object/Player.h"
#include "../Object/Enemy/EnemyBase.h"
#include "../Object/Enemy/EnemyManager.h"
#include "../Object/Shot/ShotBase.h"
#include "../Object/Weapon/WeaponBase.h"
#include "../UI/HpManager.h"
#include "../Utility/AsoUtility.h"
#include "../Manager/SceneManager.h"
#include "../Manager/InputManager.h"
#include "../Manager/Camera.h"
#include "../Common/Fader.h"
#include "GameScene.h"

GameScene::GameScene(void)
{
	imgGameOver_ = -1;
	imgGameClear_ = -1;
	imgbackGround_ = -1;
}

GameScene::~GameScene(void)
{
}

void GameScene::Init(void)
{
	// グリッドの初期化
	//grid_ = new Grid();
	//grid_->Init();

	// ブロックマネージャーの初期化
	blockManager_ = new BlockManager();
	blockManager_->Init();

	// カメラの座標をもとに戻す
	Camera* camera = SceneManager::GetInstance().GetCamera();
	camera->SetGameClear(false);

	// プレイヤーの初期化
	player_ = new Player();
	player_->Init();

	// エネミーの初期化
	enemyManager_ = new EnemyManager(player_);
	enemyManager_->Init();

	// ＨＰマネージャーの初期化
	hpManager_ = new HpManager(player_);
	hpManager_->Init();


	std::string path;

	// ２Ｄ画像のロード
	// ゲームオーバー画像
	path = Application::PATH_IMAGE + "Gameover.png";
	imgGameOver_ = LoadGraph(path.c_str());

	// ゲームクリア画像
	path = Application::PATH_IMAGE + "GameClear.png";
	imgGameClear_ = LoadGraph(path.c_str());

	// 背景画像
	path = Application::PATH_IMAGE + "StageBackground.png";
	imgbackGround_ = LoadGraph(path.c_str());

	// ゲームオーバー判定初期化
	isGameOver_ = false;

	// ゲームクリア判定初期化
	isGameClear_ = false;

	// エフェクトのロード
	LaserEffectResId_ = LoadEffekseerEffect("Data/Effect/Particle.efkefc");

	// 3Dモデル描画のZバッファを有効にする
	SetUseZBuffer3D(TRUE);
	SetWriteZBuffer3D(TRUE);

}

void GameScene::Update(void)
{

	InputManager& ins = InputManager::GetInstance();

	// エフェクトの生成
	if (ins.IsTrgDown(KEY_INPUT_SPACE))
	{
		LaserEffectPlayId_ = PlayEffekseer3DEffect(LaserEffectResId_);

		SetScalePlayingEffekseer3DEffect(
			LaserEffectPlayId_, 30.0f, 30.0f, 30.0f);

		VECTOR pos = player_->GetPos();
		SetPosPlayingEffekseer3DEffect(
			LaserEffectPlayId_, pos.x, pos.y, pos.z
		);

	}

	// ゲームオーバー・クリア判定
	if (isGameOver_ || isGameClear_)
	{
		// シーン遷移
		InputManager& ins = InputManager::GetInstance();
		if (ins.IsTrgDown(KEY_INPUT_SPACE))
		{
			SceneManager::GetInstance().ChangeScene(
				SceneManager::SCENE_ID::TITLE);
		}
	}

	if (!isGameClear_)
	{

		//// グリッドの更新
		//grid_->Update();

		// ブロックマネージャーの更新
		blockManager_->Update();

		// エネミーの更新
		enemyManager_->Update();

		// 衝突判定
		Collision();

		// ゲームオーバー判定
		if (player_->IsStateEnd())
		{
			isGameOver_ = true;

			// 赤フェード
			SceneManager::GetInstance().GetFader()->SetFade(Fader::STATE::FADE_OUT, GetColor(255, 0, 0), 2.0f);
		}

		// ゲームクリア判定
		if (!isGameClear_ && enemyManager_->IsWaveEnd())
		{
			isGameClear_ = true;
			player_->Victory();

			// カメラの座標変更
			SceneManager::GetInstance().GetCamera()->SetGameClear(true);
		}

		// ＨＰマネージャーの更新
		hpManager_->Update();
	}

	// プレイヤーのの更新
	player_->Update();
}

void GameScene::Draw(void)
{
	ClearDrawScreen();

	// 背景画像の描画
	DrawExtendGraph(
		0, 0, Application::SCREEN_SIZE_X, Application::SCREEN_SIZE_Y,
		imgbackGround_, FALSE);

	// ブロックマネージャーの描画
	blockManager_->Draw();

	//// グリッドの描画
	//grid_->Draw();

	// プレイヤーの描画
	player_->Draw();

	// エネミーの描画
	enemyManager_->Draw();

	// ＨＰマネージャーの描画
	hpManager_->Draw();

	// ゲームクリアになったら
	if (isGameClear_)
	{
		DrawRotaGraph(
			Application::SCREEN_SIZE_X / 2, 
			Application::SCREEN_SIZE_Y / 4, 
			1.0f, 0.0f, 
			imgGameClear_, TRUE);

	}

	// ゲームオーバーになったら画像を描画
	else if (isGameOver_)
	{
		DrawRotaGraph(
			Application::SCREEN_SIZE_X / 2,
			Application::SCREEN_SIZE_Y / 2,
			1.0f, 0.0f,
			imgGameOver_, TRUE);
	}




#ifdef _DEBUG
	//DrawFormatString(0, 20, 0xffffff, "GameScene");
	// 地面との衝突用線分
	//DrawSphere3D(lineTopPos_, 20.0f, 10, 0x00ff00, 0x00ff00, true);
	//DrawSphere3D(lineDownPos_, 20.0f, 10, 0x00ff00, 0x00ff00, true);
	//DrawLine3D(lineTopPos_, lineDownPos_, 0xff0000);
#endif // _DEBUG
}

void GameScene::Release(void)
{
	// グリッドの解放
	grid_->Release();
	delete grid_;

	// ブロックマネージャーの解放
	blockManager_->Release();
	delete blockManager_;

	// プレイヤーの解放
	player_->Release();
	delete player_;

	// エネミーの解放
	enemyManager_->Release();
	delete enemyManager_;

	// ＨＰマネージャーの解放
	hpManager_->Release();
	delete hpManager_;

	// ゲームオーバー画像の解放
	DeleteGraph(imgGameOver_);

	// ゲームクリア画像の解放
	DeleteGraph(imgGameClear_);

	// 背景画像の解放
	DeleteGraph(imgbackGround_);

	// エフェクトを解放
	DeleteEffekseerEffect(LaserEffectResId_);

}

void GameScene::Collision(void)
{

	// ステージブロックとプレイヤーの衝突
	CollisionStage();

	// エネミーとプレイヤーの衝突
	CollisionEnemy();

	// プレイヤーの攻撃とエネミーの衝突
	CollisionWeapon();

}

void GameScene::CollisionStage(void)
{
	//-------------------------------------
	// 地面との衝突判定
	//-------------------------------------

	// ステージブロックとプレイヤーの衝突
	VECTOR playerPos = player_->GetPos();

	// 線分の上座標
	VECTOR topPos = playerPos;
	topPos.y = playerPos.y + (Player::COLLISION_LEN * 2.0f);
	lineTopPos_ = topPos;

	// 線分の下座標
	VECTOR downPos = playerPos;
	downPos.y = playerPos.y - Player::COLLISION_LEN;
	lineDownPos_ = downPos;

	// 線分とブロックモデルの衝突判定
	MV1_COLL_RESULT_POLY result;
	if (blockManager_->IsCollisionLine(topPos, downPos, &result))
	{
		// プレイヤーに衝突座標を渡す
		player_->CollisionStage(result.HitPosition);
	}

	//-------------------------------------
	// 壁（ブロックの側面）との当たり判定
	//-------------------------------------
	
	VECTOR wallCheckPos = player_->GetPos();
	wallCheckPos.y += 50.0f;

	// 押し戻し後の座標
	VECTOR pushPos;
	// 壁にぶつかっているのかの判定
	if (blockManager_->IsCollisionWall(wallCheckPos, Player::COLLISION_RADIUS, &pushPos))
	{
		player_->CollisionWall(pushPos);
	}
}

void GameScene::CollisionEnemy(void)
{
	if (player_->IsInvincible())
	{
		// プレイヤーが無敵だったら衝突しない
		return;
	}

	// プレイヤーの座標を取得
	VECTOR playerPos = player_->GetPos();

	// プレイヤーの半径を取得
	float playerRadius = Player::COLLISION_RADIUS;

	// ノックバックのパワー
	float knockBackPow = 20.0f;


	// エネミーの情報を取得
	std::vector<EnemyBase*> enemys = enemyManager_->GetEnemys();
	for (EnemyBase* enemy : enemys)
	{
		// エネミーとプレイヤーの衝突判定
		if (enemy == nullptr)
		{
			continue;
		}

		// エネミーの座標を取得
		VECTOR enemyPos = enemy->GetPos();

		// エネミーの胴体座標
		VECTOR enemyBodyPos = enemy->GetBodyPos();

		// エネミーの半径を取得
		float enemyRadius = enemy->GetCollisionRadius();

		// 足元のスフィアと胴体のスフィアにプレイヤーが当たっているかの判定
		bool isHitFoot = AsoUtility::IsHitSpheres(playerPos, playerRadius, enemyPos, enemyRadius);
		bool isHItBody = AsoUtility::IsHitSpheres(playerPos, playerRadius, enemyBodyPos, enemyRadius);

		// 球体と球体の衝突判定
		if (isHitFoot || isHItBody)
		{
			// エネミーがDead状態だったら衝突しない
			if (!enemy->IsAlive())
			{
				// 生存していない
				continue;
			}

			// 敵や弾と当たった時の反対方向の取得
			VECTOR diff = VSub(playerPos, enemyPos);
			diff.y = 0.0f;

			// 方向
			VECTOR dir = VNorm(diff);

			// エネミーとプレイヤーの衝突
			// プレイヤーをノックバック
			player_->KnockBack(dir, knockBackPow);

			// プレイヤーにダメージを与える
			player_->Damage(1);

			if (player_->IsInvincible())
			{
				// プレイヤーが無敵だったら衝突しない
				return;
			}
			

		}

		//// 2つの座標間の距離をピタゴラスの定理で算出
		//VECTOR distance;
		//distance.x = enemyPos.x - playerPos.x;
		//distance.z = enemyPos.z - playerPos.z;

		//// 三平方の定理で2乗距離を算出																																																																																																																																																																																																																																
		//float dis = distance.x * distance.x
		//	+ distance.z * distance.z;

		//// 衝突判定用の半径を算出
		//float radius = playerRadius + enemyRadius;

		//if (dis < radius * radius)
		//{
		//	int a = 0;
		//}


		// エネミーの弾とプレイヤーの衝突判定
		std::vector<ShotBase*> shots = enemy->GetShots();
		// 複数の弾から一つの弾を取り出す（中の機能は使っていない）
		for (ShotBase* shot : shots)
		{
			if (shot == nullptr)
			{
				continue;
			}

			// 弾の座標を取得
			VECTOR shotPos = shot->GetPos();

			// 弾の半径を取得
			float shotRadius = shot->GetCollisionRadius();

			// 球体と球体の衝突判定
			if (AsoUtility::IsHitSpheres(playerPos, playerRadius, shotPos, shotRadius))
			{
				// 敵や弾と当たった時の反対方向の取得
				VECTOR diff = VSub(playerPos, shotPos);
				diff.y = 0.0f;

				// 方向
				VECTOR dir = VNorm(diff);

				// エネミーの弾とプレイヤーの衝突
				// プレイヤーをノックバック
				player_->KnockBack(dir, knockBackPow);

				// プレイヤーにダメージを与える
				player_->Damage(1);

				if (player_->IsInvincible())
				{
					// プレイヤーが無敵だったら衝突しない
					return;
				}

			}

			//// 2つの座標間の距離をピタゴラスの定理で算出
			//VECTOR distance;
			//distance.x = shotPos.x - playerPos.x;
			//distance.z = shotPos.z - playerPos.z;

			//// 三平方の定理で2乗距離を算出																																																																																																																																																																																																																																
			//float dis = distance.x * distance.x
			//	+ distance.z * distance.z;

			//float radius = playerRadius + shotRadius;

			//if (dis < radius * radius)
			//{
			//	int b = 0;
			//}
		}
	}
}

void GameScene::CollisionWeapon(void)
{
	WeaponBase* weapon = player_->GetUseWeapon();

	// プレイヤーの武器が生きていなかったら衝突判定しない
	if (!weapon->IsAlive())
	{
		return;
	}

	// ウェポンの座標を取得
	VECTOR weaponPos = weapon->GetPos();

	// ウェポンの半径を取得
	float weaponRadius = weapon->GetCollisionRadius();



	// エネミーの情報を取得
	std::vector<EnemyBase*> enemys = enemyManager_->GetEnemys();
	for (EnemyBase* enemy : enemys)
	{
		// エネミーの衝突判定が有効な状態でなければ衝突判定しない
		if (!enemy->IsCollisionState())
		{
			continue;
		}

		// エネミーとプレイヤーの衝突判定
		if (enemy == nullptr)
		{
			continue;
		}

		// エネミーの座標を取得
		VECTOR enemyPos = enemy->GetPos();

		// エネミーの胴体座標
		VECTOR enemyBodyPos = enemy->GetBodyPos();

		// エネミーの半径を取得
		float enemyRadius = enemy->GetCollisionRadius();

		// 足元のスフィアと胴体のスフィアに武器が当たっているかの判定
		bool isHitFoot = AsoUtility::IsHitSpheres(weaponPos, weaponRadius, enemyPos, enemyRadius);
		bool isHitBody = AsoUtility::IsHitSpheres(weaponPos, weaponRadius, enemyBodyPos, enemyRadius);

		// 球体と球体の衝突判定
		if (isHitFoot || isHitBody)
		{
			// エネミーにダメージを与える
			enemy->Damage(1);
		}
	}

}
