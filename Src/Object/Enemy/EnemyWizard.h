#pragma once
#include "EnemyBase.h"

class EnemyWizard : public EnemyBase
{
public:

	// ウィザードのHPを設定
	static constexpr int HP_WIZARD = 1;

	// ウィザードの出現範囲値
	static constexpr float SPAWN_RANGE = 0.8f;

	// ウィザードの攻撃間隔
	static constexpr float TERM_ATTACK = 3.0f;

	// ウィザードの当たり判定用半径
	static constexpr float COLLISION_RADIUS = 40.0f;


	// コンストラクタ
	EnemyWizard(void);

	// デストラクタ
	~EnemyWizard(void);

protected:


	// パラメータ設定
	void SetParam(void) override;

	// 状態別更新
	void UpdateStandby(void) override;

private:
};

