#pragma once
#include <DxLib.h>
#include "ShotBase.h"

class ShotRock : public ShotBase
{

public:
	// コンストラクタ
	ShotRock(TYPE type, int baseModelId);

	// デストラクタ
	~ShotRock(void);

protected:

	// パラメータ設定
	void SetParam(void) override;
};

