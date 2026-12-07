#include "EnemyWizard.h"
#include "../../Manager/SceneManager.h"

EnemyWizard::EnemyWizard(void)
{
}

EnemyWizard::~EnemyWizard(void)
{
}

void EnemyWizard::SetParam(void)
{
	scales_ = { 0.5f, 0.5f, 0.5f };
	speed_ = 0.0f;
	hp_ = HP_WIZARD;
	spawnRange_ = SPAWN_RANGE;
	cntAttack_ = 0;

	// 衝突判定用半径
	collisionRadius_ = COLLISION_RADIUS;
	
}

void EnemyWizard::UpdateStandby(void)
{
	// プレイヤーの方向を向く
	LookPlayer();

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
