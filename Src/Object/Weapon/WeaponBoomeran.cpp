#include "WeaponBoomeran.h"
#include "../../Application.h"
#include "../../Utility/AsoUtility.h"
#include "../Player.h"


WeaponBoomeran::WeaponBoomeran(void)
{
}

WeaponBoomeran::~WeaponBoomeran(void)
{
}

void WeaponBoomeran::Update(void)
{
	if (!isAlive_)
	{
		return;
	}

	// 移動処理
	Move();
}

void WeaponBoomeran::Draw(void)
{
	if (!isAlive_)
	{
		return;
	}

	// モデルの描画
	MV1DrawModel(modelId_);

#ifdef _DEBUG
	// デバッグ用衝突判定
	//DrawSphere3D(pos_, collisionRadius_, 10, 0x0000ff, 0x0000ff, false);
#endif // _DEBUG
}

void WeaponBoomeran::Release(void)
{
	// モデルの解放
	MV1DeleteModel(modelId_);
}

void WeaponBoomeran::Use(VECTOR pos, VECTOR dir)
{
	// 武器の高さ調整
	pos_ = VAdd(pos, localPos_);

	// 移動方向
	moveDir_ = VNorm(dir);

	// 生存判定
	isAlive_ = true;

	// 初期状態
	state_ = STATE::FORWARD;

	// 経過時間の初期化
	cntMove_ = 0;

	cntAlive_ = 100;

	// モデルの回転
	//angles_.y = AsoUtility::Deg2RadF(180.0f);

	// 移動方向に回転
	angles_.x = 0.0f;
	angles_.y = AsoUtility::Deg2RadF(180.0f) + atan2f(moveDir_.x, moveDir_.z);
	angles_.z = 0.0f;

	// モデルに回転を設定
	MV1SetRotationXYZ(modelId_, angles_);
}

void WeaponBoomeran::Load(void)
{
	// モデルのロード
	modelId_ = MV1LoadModel((Application::PATH_MODEL + "Weapon/Boomeran_Wood.mv1").c_str());

}

void WeaponBoomeran::SetParam(void)
{
	// 移動スピード
	speed_ = 15.0f;

	// 衝突判定用半径
	collisionRadius_ = 60.0f;

	// モデルの大きさ
	scales_ = { 2.0f, 2.0f, 2.0f };

	// 使用時の相対座標
	localPos_ = { 0.0f, 90.0f, 0.0f };
}

void WeaponBoomeran::Move(void)
{

	// モデルの回転移動
	angles_.y += AsoUtility::Deg2RadF(ROT_SPPED);
	MV1SetRotationXYZ(modelId_, angles_);

	// 前方移動と戻り移動の処理
	if (state_ == STATE::FORWARD)
	{
		// 移動処理(一方方向)
		pos_ = VAdd(pos_, VScale(moveDir_, speed_));

		// 時間を進める
		cntMove_++;
		if (cntMove_ >= TURN_INTERVAL)
		{
			// 一定時間飛んだら戻り状態へ切り替える
			state_ = STATE::RETRUN;
		}
	}
	else if (state_ == STATE::RETRUN)
	{
		if (player_ != nullptr)
		{
			// プレイヤー座標の戻り地点
			VECTOR targetPos = VAdd(player_->GetPos(), localPos_);

			// ブーメランからプレイヤーへのベクトル
			VECTOR toPlayer = VSub(targetPos, pos_);
			// ベクトルサイズ
			float dist = VSize(toPlayer);

			// プレイヤーのキャッチ範囲に到達したら回収
			if (dist <= CATCH_DIST)
			{
				isAlive_ = false;
				return;
			}

			// プレイヤーの方向へ向かって移動
			VECTOR rerurnDir = VNorm(toPlayer);
			pos_ = VAdd(pos_, VScale(rerurnDir, speed_));
		}
		else
		{
			// プレイヤーがリスポーンなどで存在しないと判断されたら発射方向と逆に戻る　
			pos_ = VSub(pos_, VScale(moveDir_, speed_));
		}
	}

	MV1SetPosition(modelId_, pos_);

	//cntAlive_--;
	//if (cntAlive_ < 0)
	//{
		//isAlive_ = false;
	//}


}
