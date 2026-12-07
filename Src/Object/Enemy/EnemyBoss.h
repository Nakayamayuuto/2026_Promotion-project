#pragma once
#include "EnemyBase.h"

class EnemyBoss : public EnemyBase
{
public:

	// ゴーレムのHPを設定
	static constexpr int HP_GIANT = 4;

	// ゴーレムの出現範囲値
	static constexpr float SPAWN_RANGE = 1.0f;

	// ゴーレムの攻撃間隔
	static constexpr float TERM_ATTACK = 4.0f;

	// ゴーレムの当たり判定用球体半径
	static constexpr float COLLISION_RADIUS = 100.0f;

	// 弾の拡散角度
	static constexpr float SHOT_ANGLE_DEG = 30.0f;

	// コンストラクタ
	EnemyBoss(void);

	// デストラクタ
	~EnemyBoss(void);

protected:

	// パラメータ設定
	void SetParam(void) override;

	// 状態別更新
	void UpdateStandby(void) override;

	// ボス戦用の攻撃
	void ChangeAttack(void) override;

private:
};

