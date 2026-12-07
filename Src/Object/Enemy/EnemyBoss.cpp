#include <DxLib.h>
#include "EnemyBoss.h"
#include "../Shot/ShotBase.h"
#include "../../Manager/SceneManager.h"
#include "../../Object/Common/AnimationController.h"
#include "../../Utility/AsoUtility.h"

EnemyBoss::EnemyBoss(void)
{
}

EnemyBoss::~EnemyBoss(void)
{
}

void EnemyBoss::SetParam(void)
{
	scales_ = { 1.0f, 1.0f, 1.0f };
	speed_ = 5.0f;
	hp_ = HP_GIANT;
	spawnRange_ = SPAWN_RANGE;
	cntAttack_ = 0;

	// 衝突判定用半径
	collisionRadius_ = COLLISION_RADIUS;
}

void EnemyBoss::UpdateStandby(void)
{
	// プレイヤーの方向を向く
	LookPlayer();

	// プレイヤーの方向へ移動
	Move();

	// 1フレームの経過時間を取得
	float deltaTime = SceneManager::GetInstance().GetDeltaTime();

	// 攻撃カウンタにデルタタイムを加算
	cntAttack_ += deltaTime;

	// 攻撃間隔に達したら攻撃状態に遷移
	if (cntAttack_ >= TERM_ATTACK)
	{
		cntAttack_ = 0;

		// 攻撃状態に遷移
		ChangeState(STATE::ATTACK);
	}
}

void EnemyBoss::ChangeAttack(void)
{
	// 攻撃間隔用のカウンタをリセット
	cntAttack_ = 0.0f;

	// 攻撃時はATTACKアニメーションの再生
	animationController_->Play(static_cast<int>(ANIM_TYPE::ATTACK), false);

	// ---------------------------------------
	//３方向の弾の角度配列
	//----------------------------------------
	const float degAngle[3] = { -SHOT_ANGLE_DEG, 0.0f, SHOT_ANGLE_DEG };

	for (int i = 0; i < 3; i++)
	{
		// 基準の向きにY軸周りに回転させた方向ベクトルの作成
		float rad = AsoUtility::Deg2RadF(degAngle[i]);

		MATRIX rotMat = MGetRotY(rad);

		VECTOR shotDir = VTransform(moveDir_, rotMat);

		// 未使用の弾を取得
		ShotBase* shot = GetValidShot();
		if (shot != nullptr)
		{
			// 方向へ発射
			shot->CreateShot(pos_, shotDir);
		}

	}
}
