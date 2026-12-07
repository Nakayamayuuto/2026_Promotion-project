#include <DxLib.h>
#include "EnemyBase.h"
#include "../Player.h"
#include "../../Application.h"
#include "../../Utility/AsoUtility.h"
#include "../Shot/ShotStraight.h"
#include "../Shot/ShotRock.h"
#include "../../Object/Stage/BlockManager.h"
#include "../../Object/Common/AnimationController.h"

EnemyBase::EnemyBase(void)
{
}

EnemyBase::~EnemyBase(void)
{
}

void EnemyBase::Init(TYPE type, int baseModelId, int baseAttackEffectModelId, Player* player)
{

	// エネミー種別
	type_ = type;

	// プレイヤーポインタの設定
	player_ = player;

	// エネミーモデルのロード
	modelId_ = MV1DuplicateModel(baseModelId);

	// エフェクトモデルID
	baseAttackEffectModelId_ = baseAttackEffectModelId;

	// 攻撃間隔リセット
	cntAttack_ = 0.0f;

	// 点滅用カウンタ
	cuntHitReact_ = 0;

	// 色の調整(自己発光)
	MV1SetMaterialEmiColor(modelId_, 0, COLOR_EMI_DEFAULT);

	// 初期位置
	pos_ = DEFAULT_POS;
	MV1SetPosition(modelId_, pos_);

	// エネミーの移動初期化
	//speed_ = SPEED_MOVE;

	// パラメータ設定
	SetParam();

	// 大きさ
	MV1SetScale(modelId_, scales_);

	// モデルアニメーション制御の初期化
	animationController_ = new AnimationController(modelId_);
	for (int i = 0; i < static_cast<int>(ANIM_TYPE::MAX); i++)
	{
		animationController_->AddInFbx(i, SPEED_ANIM, i);
	}

	// 初期アニメーション再生
	animationController_->Play(static_cast<int>(ANIM_TYPE::WALK));

	// ループ判定初期か
	isLoop_ = true;

	// エネミーの出現距離を初期化
	//spawnRange_ = SPAWN_RANGE;

	// ランダムな位置を設定
	SetSpawnPosition();

	// プレイヤーの方向を向く
	LookPlayer();

	// 初期状態
	ChangeState(STATE::STANDBY);


}

void EnemyBase::Update(void)
{
	switch (state_)
	{
	case EnemyBase::STATE::STANDBY:
		UpdateStandby();
		break;
	case EnemyBase::STATE::ATTACK:
		UpdateAttack();
		break;
	case EnemyBase::STATE::HIT_REACT:
		UpdateHit();
		break;
	case EnemyBase::STATE::DEAD_REACT:
		UpdateDead();
		break;
	}

	// 弾の更新
	for (ShotBase* shot : shots_)
	{
		shot->Update();
	}


	// アニメーションの更新
	animationController_->Update();
}

void EnemyBase::Draw(void)
{

	switch (state_)
	{
	case EnemyBase::STATE::STANDBY:
		DrawStandby();
		break;
	case EnemyBase::STATE::ATTACK:
		DrawAttack();
		break;
	case EnemyBase::STATE::HIT_REACT:
		DrawHit();
		break;
	case EnemyBase::STATE::DEAD_REACT:
		DrawDead();
		break;
	}
#ifdef _DEBUG
	// デバッグ用：衝突判定用球体
	//DrawSphere3D(pos_, collisionRadius_, 10, 0x0000ff, 0x0000ff, false);
	//DrawSphere3D(GetBodyPos(), collisionRadius_, 10, 0x0000ff, 0x0000ff, false);
#endif // _DEBUG

	// 弾の描画
	for (ShotBase* shot : shots_)
	{
		shot->Draw();
	}
}

void EnemyBase::Release(void)
{
	// エネミーの解放
	MV1DeleteModel(modelId_);

	// アニメーションコントローラの解放
	animationController_->Release();
	delete animationController_;

	// 弾の解放
	for (ShotBase* shot : shots_)
	{
		shot->Release();
		delete shot;
	}
	shots_.clear();

}

void EnemyBase::ChangeState(STATE state)
{
	state_ = state;

	switch (state_)
	{
	case EnemyBase::STATE::NONE:
		break;
	case EnemyBase::STATE::STANDBY:
		ChangeStandby();
		break;
	case EnemyBase::STATE::ATTACK:
		ChangeAttack();
		break;
	case EnemyBase::STATE::HIT_REACT:
		ChangeHit();
		break;
	case EnemyBase::STATE::DEAD_REACT:
		ChangeDead();
		break;
	}
}

void EnemyBase::Damage(int damage)
{
	hp_ -= damage;

	if (hp_ <= 0)
	{
		hp_ = 0;

		// 死亡状態に遷移
		ChangeState(STATE::DEAD_REACT);
	}
	else 
	{
		// ダメージを受けたら、ヒットリアクション状態に遷移
		ChangeState(STATE::HIT_REACT);
	}
}

bool EnemyBase::IsCollisionState(void)
{
	return state_ == STATE::STANDBY
		|| state_ == STATE::ATTACK;
}

float EnemyBase::GetCollisionRadius(void)
{
	return collisionRadius_;
}

VECTOR EnemyBase::GetPos(void)
{
	return pos_;
}

VECTOR EnemyBase::GetBodyPos(void)
{
	VECTOR bodyPos = pos_;

	// ボスとそれ以外の識別
	if (type_ == TYPE::GIANT)
	{
		bodyPos.y += 120.0f;
	}
	else
	{
		bodyPos.y += 60.0f;
	}

	return bodyPos;
}

std::vector<ShotBase*>& EnemyBase::GetShots(void)
{
	return shots_;
}

bool EnemyBase::IsAlive(void)
{
	return state_ != STATE::END;
}


void EnemyBase::LookPlayer(void)
{
	// 相手 - 自分　で相手向きのベクトルを取得
	VECTOR diff = VSub(player_->GetPos(), pos_);

	// XZ平面にする
	diff.y = 0.0f;

	// 正規化して、単位ベクトル（方向）にする
	moveDir_ = VNorm(diff);

	// 方向から角度に変換
	angles_.x = 0.0f;
	angles_.y = angles_.y = atan2(moveDir_.x, moveDir_.z) + AsoUtility::Deg2RadF(180.0f);
	angles_.z = 0.0f;

	MV1SetRotationXYZ(modelId_, angles_);
}

void EnemyBase::Move(void)
{
	// 移動量を計算する(方向×スピード)
	// xyzの方向×スピードをVScaleで短縮
	VECTOR movePow = VScale(moveDir_, speed_);

	// 移動処理(座標＋移動量)
	// xyzの座標＋移動量をVAddで短縮
	pos_ = VAdd(pos_, movePow);


	// 敵の移動制限
	if (pos_.x < 0.0f)
	{
		pos_.x = 0.0f;
	}
	if (pos_.x > BlockManager::WORLD_SIZE)
	{
		pos_.x = BlockManager::WORLD_SIZE;
	}

	if (pos_.z < 0.0f)
	{
		pos_.z = 0.0f;
	}
	if (pos_.z > BlockManager::WORLD_SIZE)
	{
		pos_.z = BlockManager::WORLD_SIZE;
	}
	// これをセットしないと３D画像は動かない
	// 座標をモデルに設定
	MV1SetPosition(modelId_, pos_);

}

void EnemyBase::SetSpawnPosition(void)
{
	// ステージの半径
	const float radius = BlockManager::WORLD_SIZE / 2;

	// ステージの中心座標
	VECTOR centerPos = STAGE_CENTER_POS;

	// ランダムな角度を取得
	float deg = static_cast<float>(GetRand(RANDAM_ANGLES));
	float radian = AsoUtility::Deg2RadF(deg);

	// 角度から方向を求める
	float dirX = sinf(radian);
	float dirZ = cosf(radian);

	// 正規化　方向
	VECTOR dir = VNorm(VGet(dirX, 0.0f, dirZ));

	// 出現位置までの長さ
	float length = radius * spawnRange_;

	// 中心座標からの相対座標（方向×長さ）
	VECTOR vec = VScale(dir, length);

	// 中心点の座標に加算して、最終的なランダムな位置を設定
	VECTOR pos = VAdd(centerPos, vec);

	// メンバー変数とモデルに座標をセット
	pos_ = pos;
	MV1SetPosition(modelId_, pos_);


}

void EnemyBase::ChangeStandby(void)
{
	// 移動時はWALKアニメーションの再生
	animationController_->Play(static_cast<int>(ANIM_TYPE::WALK));
}

void EnemyBase::ChangeAttack(void)
{
	// 攻撃間隔用のカウンタをリセット
	cntAttack_ = 0.0f;

	// 攻撃時はATTACKアニメーションの再生
	animationController_->Play(static_cast<int>(ANIM_TYPE::ATTACK), false);

	// 有効な弾を取得する
	ShotBase* shot = GetValidShot();

	// 弾を生成
	shot->CreateShot(pos_, moveDir_);
}

void EnemyBase::ChangeHit(void)
{
	// 点滅用カウンタをリセット
	cuntHitReact_ = 0;

	// 被ダメアニメーション
	animationController_->Play(static_cast<int>(ANIM_TYPE::HIT_REACT), true);
}

void EnemyBase::ChangeDead(void)
{
	// 点滅用カウンタをリセット
	cuntHitReact_ = 0;

	// 死亡アニメーション
	animationController_->Play(static_cast<int>(ANIM_TYPE::DEATH), false);
}

void EnemyBase::ChangeEnde(void)
{
}



void EnemyBase::UpdateStandby(void)
{
	// プレイヤーの方向を向く
	LookPlayer();

	// 移動する
	Move();

}

void EnemyBase::UpdateAttack(void)
{


	if (animationController_->IsEnd())
	{
		// 攻撃アニメーションが終了したら、待機状態に戻す
		ChangeState(STATE::STANDBY);
	}

}

void EnemyBase::UpdateHit(void)
{
	// 被ダメカウンタ
	cuntHitReact_++;

	if (cuntHitReact_ > CNT_HIT_REACT)
	{
		// 元の状態に戻る
		ChangeState(STATE::STANDBY);
	}

}

void EnemyBase::UpdateDead(void)
{
	// 被ダメカウンタ
	cuntHitReact_++;

	// アニメーションが終了したら
	if (animationController_->IsEnd())
	{
		// エンド状態へ遷移
		ChangeState(STATE::END);
	}
}

void EnemyBase::UpdateEnde(void)
{
}


void EnemyBase::DrawStandby(void)
{
	// エネミーの描画
	MV1DrawModel(modelId_);
}

void EnemyBase::DrawAttack(void)
{
	// エネミーの描画
	MV1DrawModel(modelId_);
}

void EnemyBase::DrawHit(void)
{
	 // 点滅
	if (cuntHitReact_ % TERM_BLINK == 0)
	{
		MV1SetMaterialDifColor(modelId_, 0, COLOR_DIF_DEFAULT);
	}
	else
	{
		// エネミーに当たったら点滅させる
		MV1SetMaterialDifColor(modelId_, 0, COLOR_DIF_BLINK);
	}

	// エネミーの描画
	MV1DrawModel(modelId_);
}

void EnemyBase::DrawDead(void)
{
	// 点滅
	if (cuntHitReact_ % TERM_BLINK == 0)
	{
		MV1SetMaterialDifColor(modelId_, 0, COLOR_DIF_DEFAULT);
	}
	else
	{
		// エネミーに当たったら点滅させる
		MV1SetMaterialDifColor(modelId_, 0, COLOR_DIF_BLINK);
	}

	// エネミーの描画
	MV1DrawModel(modelId_);
}

void EnemyBase::DrawEnde(void)
{
}



void EnemyBase::UpdateShot(void)
{

}

void EnemyBase::DrawShot(void)
{

}

ShotBase* EnemyBase::GetValidShot(void)
{
	size_t size = shots_.size();
	for (int i = 0; i < size; i++)
	{
		// 未使用(生存していない)
		if (!shots_[i]->IsAlive())
		{
			return shots_[i];
		}
	}

	// 空いている弾がなければ新規で生成
	ShotBase* shot = nullptr;

	switch (type_)
	{
	case EnemyBase::TYPE::WIZARD:
		// ウィザードの弾
		shot = new ShotStraight(
			ShotBase::TYPE::STRAIGHT, baseAttackEffectModelId_);
		break;

	case EnemyBase::TYPE::GIANT:
		// ゴーレムの弾
		shot = new ShotRock(
			ShotBase::TYPE::ROCK, baseAttackEffectModelId_);
		break;
	}

	if (shot != nullptr)
	{
		// 可変長配列に追加
		shots_.push_back(shot);
	}

	return shot;
}
