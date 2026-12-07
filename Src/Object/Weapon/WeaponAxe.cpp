#include "WeaponAxe.h"
#include "../../Application.h"
#include "../../Utility/AsoUtility.h"


WeaponAxe::WeaponAxe(void)
{
}

WeaponAxe::~WeaponAxe(void)
{
}

void WeaponAxe::Update(void)
{
	if (!isAlive_)
	{
		return;
	}

	// 移動処理
	Move();
}

void WeaponAxe::Draw(void)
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

void WeaponAxe::Release(void)
{
	// モデルの解放
	MV1DeleteModel(modelId_);
}

void WeaponAxe::Use(VECTOR pos, VECTOR dir)
{
	// 武器の高さ調整
	pos_ = VAdd(pos, localPos_);

	// 移動方向
	moveDir_ = dir;

	// 生存判定
	isAlive_ = true;

	// ジャンプ力
	jumpPow_ = JUMP_POW;

	// モデルの回転
	angles_.y = AsoUtility::Deg2RadF(90.0f);

	// 移動方向に回転
	angles_.x = 0.0f;
	angles_.y += atan2f(moveDir_.x, moveDir_.z);
	angles_.z = 0.0f;

	MV1SetRotationXYZ(modelId_, angles_);
}

void WeaponAxe::Load(void)
{
	// モデルのロード
	modelId_ = MV1LoadModel((Application::PATH_MODEL + "Weapon/Axe_Wood.mv1").c_str());
}

void WeaponAxe::SetParam(void)
{
	// 移動スピード
	speed_ = 15.0f;

	// 衝突判定用半径
	collisionRadius_ = 60.0f;

	// モデルの大きさ
	scales_ = { 0.5f, 0.5f, 0.5f };

	// 使用時の相対座標
	localPos_ = { 0.0f, 90.0f, 0.0f };
}

void WeaponAxe::Move(void)
{
	// 移動処理(一方方向)
	pos_ = VAdd(pos_, VScale(moveDir_, speed_));

	// 重力
	jumpPow_ -= GRAVITY;

	// ジャンプ力を反映
	pos_.y += jumpPow_;

	// 座標の設定
	MV1SetPosition(modelId_, pos_);

	// 落下したら武器の生存判定を無効にする
	if (pos_.y < 0.0f)
	{
		isAlive_ = false;
	}
}
