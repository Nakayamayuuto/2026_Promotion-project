#pragma once
#include "EnemyBase.h"

class EnemyDemon : public EnemyBase
{
public:

	// デーモンのHPを設定
	static constexpr int HP_DEMON = 2;

	// ウィザードの出現範囲値
	static constexpr float SPAWN_RANGE = 1.0f;

	// デーモンの当たり判定用球体半径
	static constexpr float COLLISION_RADIUS = 50.0f;


	// コンストラクタ
	EnemyDemon(void);

	// デストラクタ
	~EnemyDemon(void);

protected:

	// パラメータ設定
	void SetParam(void) override;

private:

};

