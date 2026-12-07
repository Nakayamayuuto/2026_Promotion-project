#include "ShotRock.h"

ShotRock::ShotRock(TYPE type, int baseModelId) : ShotBase(type, baseModelId)
{
}

ShotRock::~ShotRock(void)
{
}

void ShotRock::SetParam(void)
{
	// ’e‚Ì‘å‚«‚³
	scales_ = { 1.0f, 1.0f, 1.0f };

	// ’e‚ÌˆÚ“®‘¬“x
	speed_ = 8.0f;

	// ’e‚Ì¶‘¶”»’è
	isAlive_ = true;

	// ’e‚Ì¶‘¶ŠúŠÔ
	cntAlive_ = 300;

	// ’e‚ÌÕ“Ë”»’è—p”¼Œa
	collisionRadius_ = 80;
}
