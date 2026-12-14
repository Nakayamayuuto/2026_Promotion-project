#include "Player.h"
#include "../Application.h"
#include "../Utility/AsoUtility.h"
#include "../Manager/InputManager.h"
#include "../Manager/SceneManager.h"
#include "../Manager/Camera.h"
#include "../Object/Stage/BlockManager.h"
#include "../Object/Common/AnimationController.h"
#include "./Weapon/WeaponBase.h"
#include "./Weapon/WeaponPunch.h"
#include "./Weapon/WeaponAxe.h"
#include "./Weapon/WeaponBoomeran.h"

Player::Player(void)
{

}

Player::~Player(void)
{
}

void Player::Init(void)
{
	// プレイヤーモデルのロード
	//modelId_ = MV1LoadModel("Data/Model/Player/Player.mv1");
	modelId_ = MV1LoadModel((Application::PATH_MODEL + "Player/Player.mv1").c_str());

	// プレイヤーの大きさを設定
	scales_ = SCALES;
	MV1SetScale(modelId_, scales_);

	// モデルの角度
	angles_ = { 0.0f, AsoUtility::Deg2RadF(180.0f), 0.0f };
	MV1SetRotationXYZ(modelId_, angles_);

	// プレイヤーの座標を設定
	pos_ = DEFAULT_POS;
	MV1SetPosition(modelId_, pos_);

	// 色の調整(自己発光)
	MV1SetMaterialEmiColor(modelId_, 0, COLOR_EMI_DEFAULT);


	// モデルアニメーション制御の初期化
	animationController_ = new AnimationController(modelId_);
	for (int i = 0; i < static_cast<int>(ANIM_TYPE::MAX); i++)
	{
		animationController_->AddInFbx(i, 30.0f, i);
	}

	// 初期アニメーション再生
	animationController_->Play(static_cast<int>(ANIM_TYPE::IDLE));

	// ジャンプ力の初期化
	jumpPow_ = 0.0f;

	// ジャンプ判定の初期化
	isJump_ = false;

	// リスポーン判定の初期化
	isRespawn_ = false;

	// HPの初期化
	hp_ = MAX_HP;

	// 武器の初期化
	// パンチ
	weaponPunch_ = new WeaponPunch();
	weaponPunch_->Init(WeaponBase::TYPE::PUNCH);

	// 斧
	weapaonAxe_ = new WeaponAxe();
	weapaonAxe_->Init(WeaponBase::TYPE::AXE);

	// ブーメラン
	weapaonBoomeran_ = new WeaponBoomeran();
	weapaonBoomeran_->Init(WeaponBase::TYPE::BOOMERAN);
	weapaonBoomeran_->SetPlayer(this);


	// 初期武器はパンチ
	useWeapon_ = weaponPunch_;

	// カメラに自分自身を渡す
	SceneManager::GetInstance().GetCamera()->SetFollow(this);

	// 初期状態
	ChangeState(STATE::STANDBY);

}

void Player::Update(void)
{

	switch (state_)
	{
	case Player::STATE::STANDBY:
		UpdateStandby();
		break;
	case Player::STATE::KNOCKBACK:
		UpdateKnockback();
		break;
	case Player::STATE::ATTACK:
		UpdateAttack();
		break;
	case Player::STATE::DEAD:
		UpdateDead();
		break;
	case Player::STATE::END:
		UpdateEnd();
		break;
	case Player::STATE::VICTORY:
		UpdateVictory();
		break;
	}

	// リスポーン
	Respawn();

	// 使用武器
	useWeapon_->Update();

	// アニメーションの更新
	animationController_->Update();


}

void Player::Draw(void)
{

	switch (state_)
	{
	case Player::STATE::STANDBY:
		DrawStandby();
		break;
	case Player::STATE::KNOCKBACK:
		DrawKnockback();
		break;
	case Player::STATE::ATTACK:
		DrawAttack();
		break;
	case Player::STATE::DEAD:
		DrawDead();
		break;
	case Player::STATE::END:
		DrawEnd();
		break;
	case Player::STATE::VICTORY:
		DrawVictory();
		break;
	}

	// 使用武器の描画
	useWeapon_->Draw();


#ifdef _DEBUG
	// デバッグ用：衝突判定用球体
	//DrawSphere3D(pos_, COLLISION_RADIUS, 10, 0x0000ff, 0x0000ff, false);

	//DrawFormatString(0, 80, 0xffffff, "プレイヤー座標 : (%.2f, %.2f, %.2f)", pos_.x, pos_.y, pos_.z);
#endif // _DEBUG
}

void Player::Release(void)
{
	// プレイヤーモデルの解放
	MV1DeleteModel(modelId_);

	// アニメーションコントローラの解放
	animationController_->Release();
	delete animationController_;

	// パンチの解放
	weaponPunch_->Release();
	delete weaponPunch_;

	// 使用武器
	useWeapon_ = nullptr;

}

VECTOR Player::GetPos(void)
{
	return pos_;
}

int Player::GetHp(void)
{
	return hp_;
}

VECTOR Player::GetDir(void)
{
	return moveDir_;
}

WeaponBase* Player::GetUseWeapon(void)
{
	return useWeapon_;
}



void Player::ProcessMove(void)
{
	InputManager& ins = InputManager::GetInstance();

	// 移動方向を決める
	VECTOR moveDir = AsoUtility::VECTOR_ZERO;


	if (ins.IsNew(KEY_INPUT_W)) { moveDir = AsoUtility::DIR_F; }
	if (ins.IsNew(KEY_INPUT_S)) { moveDir = AsoUtility::DIR_B; }
	if (ins.IsNew(KEY_INPUT_A)) { moveDir = AsoUtility::DIR_L; }
	if (ins.IsNew(KEY_INPUT_D)) { moveDir = AsoUtility::DIR_R; }

	if (!AsoUtility::EqualsVZero(moveDir))
	{
		// プレイヤーの移動方向を格納
		moveDir_ = moveDir;

		// 移動量を計算する(方向×スピード)
		// xyzの方向×スピードをVScaleで短縮
		VECTOR movePow = VScale(moveDir, SPEED_MOVE);

		// 移動処理(座標＋移動量)
		// xyzの座標＋移動量をVAddで短縮
		pos_ = VAdd(pos_, movePow);

		// これをセットしないと３D画像は動かない
		// 座標をモデルに設定
		MV1SetPosition(modelId_, pos_);

		// 4方向からなる角度に変換
		// 方向から角度(ラジアン)に変換する
		angles_.y = atan2(moveDir.x, moveDir.z);

		// モデルの初期回転がｚ軸のマイナス方向を向いているのでラジアンを度数に変換して180度回転
		angles_.y += AsoUtility::Deg2RadF(180.0f);

		// モデルに回転を設定する
		MV1SetRotationXYZ(modelId_, angles_);

	}

	if (!isJump_)
	{
		if (!AsoUtility::EqualsVZero(moveDir))
		{
			// 移動しているときはWALK
			animationController_->Play(static_cast<int>(ANIM_TYPE::WALK));
		}
		else
		{
			// 移動していないときはIDLE
			animationController_->Play(static_cast<int>(ANIM_TYPE::IDLE));
		}
	}

}

void Player::ProcessJump(void)
{
	InputManager& ins = InputManager::GetInstance();

	// 重力(加速度を速度に加算していく)
	jumpPow_ -= GRAVITY_POW;

	// ジャンプ判定
	if (ins.IsTrgDown(KEY_INPUT_SPACE) && !isJump_)
	{
		isJump_ = true;
		jumpPow_ = JUMP_POW;

		// ジャンプアニメーション再生
		animationController_->Play(static_cast<int>(ANIM_TYPE::JUMP), false);

	}

	// プレイヤーの座標に移動量(速度、ジャンプ力)を加算する
	pos_.y += jumpPow_;

	//// 衝突判定前の落下制御
	//if (pos_.y < 0.0f)
	//{
	//	pos_.y = 0.0f;
	//	jumpPow_ = 0.0f;
	//}

	// モデルに座標を設定する
	MV1SetPosition(modelId_, pos_);
}

void Player::ProcessAttack(void)
{
	InputManager& ins = InputManager::GetInstance();

	// 武器の切り替え処理
	if (ins.IsTrgDown(KEY_INPUT_J) && !useWeapon_->IsAlive())
	{
		// 現在の武器種
		WeaponBase::TYPE type = useWeapon_->GetType();
		int typeInt = static_cast<int>(type);

		// 次の武器へ
		typeInt++;
		type = static_cast<WeaponBase::TYPE>(typeInt);
		if (type == WeaponBase::TYPE::MAX)
		{
			type = WeaponBase::TYPE::PUNCH;
		}

		switch (type)
		{
		case WeaponBase::TYPE::PUNCH:
			useWeapon_ = weaponPunch_;
			break;
		case WeaponBase::TYPE::AXE:
			useWeapon_ = weapaonAxe_;
			break;
		case WeaponBase::TYPE::BOOMERAN:
			useWeapon_ = weapaonBoomeran_;
			break;
		}
	}

	// アタック判定
	if (ins.IsTrgDown(KEY_INPUT_K) && !isJump_ && !useWeapon_->IsAlive())
	{
		// 攻撃状態へ遷移
		ChangeState(STATE::ATTACK);
	}
}

void Player::CollisionStage(VECTOR pos)
{
	// 衝突判定に指定座標に押し戻す
	pos_ = pos;
	jumpPow_ = 0.0f;
	isJump_ = false;
}

void Player::CollisionWall(VECTOR pushPos)
{
	// xとyだけを押し戻す
	pos_.x = pushPos.x;
	pos_.z = pushPos.z;
	MV1SetPosition(modelId_, pos_);
}

void Player::Respawn(void)
{
	if (pos_.y < RESPAWN_JUDGMENT_POS_Y)
	{
		// リスポーン判定を更新
		isRespawn_ = true;

		// リスポーン位置を設定
		pos_ = RESPAWN_POS;

		// ジャンプ力を無効
		jumpPow_ = 0.0f;
		isJump_ = true;
	}
}

void Player::ChangeState(STATE state)
{
	state_ = state;

	switch (state_)
	{
	case Player::STATE::NONE:
		break;
	case Player::STATE::STANDBY:
		ChangeStandby();
		break;
	case Player::STATE::KNOCKBACK:
		ChangeKnockback();
		break;
	case Player::STATE::ATTACK:
		ChangeAttack();
		break;
	case Player::STATE::DEAD:
		ChangeDead();
		break;
	case Player::STATE::END:
		ChangeEnd();
		break;
	case Player::STATE::VICTORY:
		ChangeVictory();
		break;

	}
}

void Player::KnockBack(VECTOR dirXZ, float jumpPow)
{
	// 引数をメンバ変数に格納
	knockBackDir_ = dirXZ;
	jumpPow_ = jumpPow;

	// ノックバックに状態遷移
	ChangeState(STATE::KNOCKBACK);
}

void Player::Damage(int damage)
{

	hp_ -= damage;

	if (hp_ < 0)
	{
		hp_ = 0;
	}

	if (hp_ == 0)
	{
		// 死亡状態に遷移
		ChangeState(STATE::DEAD);
	}
}

bool Player::IsInvincible(void)
{
	return state_ == STATE::KNOCKBACK
		|| state_ == STATE::DEAD
		|| state_ == STATE::END;
}

bool Player::IsStateEnd(void)
{
	return state_ == STATE::END;
}

void Player::Victory(void)
{
	ChangeState(STATE::VICTORY);
}

void Player::ChangeStandby(void)
{
	// 移動やジャンプをしていなかったら、IDLEアニメーションを再生する
	animationController_->Play(static_cast<int>(ANIM_TYPE::IDLE));

	// 拡散光を標準地に戻す
	MV1SetMaterialDifColor(modelId_, 0, COLOR_DIF_DEFAULT);
}

void Player::ChangeKnockback(void)
{
	// ジャンプ判定にする
	isJump_ = true;

	// ノックバックカウンタリセット
	cntKnockBack_ = 0;

}

void Player::ChangeAttack(void)
{
	// 武器を使用する
	useWeapon_->Use(pos_, moveDir_);

	// パンチアニメーションの再生
	animationController_->Play(static_cast<int>(ANIM_TYPE::PUNCH), false);
}

void Player::ChangeDead(void)
{
	// 死亡アニメーション再生
	animationController_->Play(static_cast<int>(ANIM_TYPE::DEATH), false);
}

void Player::ChangeEnd(void)
{
	
}

void Player::ChangeVictory(void)
{
	// プレイヤーをZマイナス方向に向かせる
	angles_.y = AsoUtility::Deg2RadF(0.0f);

	// モデルに回転を設定する
	MV1SetRotationXYZ(modelId_, angles_);

	// 勝利(WAVE)アニメーションを再生
	animationController_->Play(static_cast<int>(ANIM_TYPE::WAVE), true);
}

void Player::UpdateStandby(void)
{
	// 移動操作
	ProcessMove();

	// ジャンプ
	ProcessJump();

	// 攻撃
	ProcessAttack();
}

void Player::UpdateKnockback(void)
{

	// 着地したら通常状態に戻す
	if (!isJump_)
	{
		ChangeState(STATE::STANDBY);
		return;
	}

	cntKnockBack_++;
	// ノックバック中は点滅させる
	if (cntKnockBack_ % TERM_BLINK == 0)
	{
		MV1SetMaterialDifColor(modelId_, 0, COLOR_DIF_DEFAULT);
	}
	else
	{
		// エネミーに当たったら点滅させる
		MV1SetMaterialDifColor(modelId_, 0, COLOR_DIF_BLINK);
	}


	// ジャンプする
	jumpPow_ -= GRAVITY_POW;
	pos_.y += jumpPow_;

	// ノックバック方向に移動させる
	VECTOR movePow = VScale(knockBackDir_, SPEED_KNOCKBACK);
	pos_ = VAdd(pos_, movePow);
	MV1SetPosition(modelId_, pos_);

	// リスポーン判定
	Respawn();
}

void Player::UpdateAttack(void)
{
	if (animationController_->IsEnd())
	{
		// アタックアニメーションが終了したら、スタンバイ状態に遷移する
		ChangeState(STATE::STANDBY);
	}
}

void Player::UpdateDead(void)
{
	if (animationController_->IsEnd())
	{
		// 死亡アニメーションが終了したら、エンド状態に遷移する
		ChangeState(STATE::END);
	}
}

void Player::UpdateEnd(void)
{
}

void Player::UpdateVictory(void)
{
}

void Player::DrawStandby(void)
{
	// プレイヤーの描画
	MV1DrawModel(modelId_);
}

void Player::DrawKnockback(void)
{
	// プレイヤーの描画
	MV1DrawModel(modelId_);
}

void Player::DrawAttack(void)
{
	// プレイヤーの描画
	MV1DrawModel(modelId_);
}

void Player::DrawDead(void)
{
	// プレイヤーの描画
	MV1DrawModel(modelId_);
}

void Player::DrawEnd(void)
{
	// プレイヤーの描画
	MV1DrawModel(modelId_);
}

void Player::DrawVictory(void)
{
	// プレイヤーの描画
	MV1DrawModel(modelId_);
}

//// アニメーションの更新
//void Player::UpdateAnimation(void)
//{
//	// アニメーションの切替
//	auto& ins = InputManager::GetInstance();
//	if (ins.IsTrgDown(KEY_INPUT_Z))
//	{
//		// アニメーションのデタッチ
//		MV1DetachAnim(modelId_, attachNo_);
//
//		switch (animType_)
//		{
//		case Player::ANIM_TYPE::DEATH:
//			animType_ = ANIM_TYPE::WALK;
//			break;
//		case Player::ANIM_TYPE::WALK:
//			animType_ = ANIM_TYPE::DEATH;
//			break;
//		}
//
//		// 切り替えたら最初から再生
//		step_ = 0.0f;
//
//		// モデルと同じファイルからアニメーションをアタッチする
//		switch (animType_)
//		{
//		case Player::ANIM_TYPE::DEATH:
//			attachNo_ = MV1AttachAnim(modelId_, static_cast<int>(ANIM_TYPE::DEATH));
//			break;
//		case Player::ANIM_TYPE::WALK:
//			attachNo_ = MV1AttachAnim(modelId_, static_cast<int>(ANIM_TYPE::WALK));
//			break;
//		}
//
//		// アニメーション総時間の取得
//		totalTime_ = MV1GetAnimTotalTime(modelId_, attachNo_);
//			
//	}
//	// その他諸々の処理
//	
//}
