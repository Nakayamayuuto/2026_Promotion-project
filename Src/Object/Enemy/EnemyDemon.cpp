#include "EnemyDemon.h"

EnemyDemon::EnemyDemon(void)
{
}

EnemyDemon::~EnemyDemon(void)
{
}

void EnemyDemon::SetParam(void)
{

	scales_ = { 0.7f, 0.7f, 0.7f };
	speed_ = 5.0f;
	hp_ = HP_DEMON;
	spawnRange_ = SPAWN_RANGE;
	cntAttack_ = 0;

	// è’ìÀîªíËópîºåa
	collisionRadius_ = COLLISION_RADIUS;
}
