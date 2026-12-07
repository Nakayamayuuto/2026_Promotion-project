#pragma once
#include <DxLib.h>
#include "ShotBase.h"

class ShotStraight : public ShotBase
{
public:
	// コンストラクタ
	ShotStraight(TYPE type, int baseModelId);
	
	// デストラクタ
	~ShotStraight(void);

protected:

	// パラメータ設定
	void SetParam(void) override;
};

