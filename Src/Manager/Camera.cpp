#include <EffekseerForDXLib.h>
#include "Camera.h"
#include "InputManager.h"
#include "../Utility/AsoUtility.h"
#include "../Object/Player.h"

Camera::Camera(void)
{
}

Camera::~Camera(void)
{
}

void Camera::Init(void)
{
	// カメラ初期位置
	pos_ = DEFAULT_POS;

	// カメラの初期角度
	angles_ = DEFAULT_ANGLES;

	// カメラの初期角度
	degles_ = DEFAULT_DEGLES;

	// ポインタの初期化
	player_ = nullptr;

	// ゲームクリア判定の初期化
	isGameClear_ = false;
}

void Camera::Update(void)
{

	if (player_ != nullptr)
	{
		VECTOR playerPos = player_->GetPos();

		// ゲームクリア時のカメラの座標
		if (isGameClear_)
		{
			VECTOR clearPos;
			clearPos.x = playerPos.x;
			clearPos.y = playerPos.y + CLEAR_OFFSET_Y;
			clearPos.z = playerPos.z - CLEAR_PLAYER_POS_Z;

			// 滑らかに近づける
			pos_ = AsoUtility::Lerp(pos_, clearPos, 0.08f);
		}
		// 通常時のカメラの座標
		else
		{
			pos_.x = playerPos.x;
			pos_.y = DEFAULT_POS.y;
			pos_.z = playerPos.z - NORMAL_PLYER_POS_Z;
		}
	}

	//InputManager& ins = InputManager::GetInstance();

	//// 移動方向を決める
	//VECTOR moveDir = AsoUtility::VECTOR_ZERO;
	//if (ins.IsNew(KEY_INPUT_I)) { moveDir = AsoUtility::DIR_F; }
	//if (ins.IsNew(KEY_INPUT_K)) { moveDir = AsoUtility::DIR_B; }
	//if (ins.IsNew(KEY_INPUT_J)) { moveDir = AsoUtility::DIR_L; }
	//if (ins.IsNew(KEY_INPUT_L)) { moveDir = AsoUtility::DIR_R; }

	//// 移動量を計算する(方向×スピード)
	//// xyzの方向×スピードをVScaleで短縮
	//VECTOR movePow = VScale(moveDir, SPEED_MOVE);

	//// 移動処理(座標＋移動量)
	//// xyzの座標＋移動量をVAddで短縮
	//pos_ = VAdd(pos_, movePow);


	//// X軸の角度調整
	//float anglePowRad = AsoUtility::Deg2RadF(SPEED_ANGLE_DEG);
	//if (ins.IsNew(KEY_INPUT_U)) { angles_.x += anglePowRad; }
	//if (ins.IsNew(KEY_INPUT_O)) { angles_.x -= anglePowRad; }

	//float deglePowRad = AsoUtility::Rad2DegF(anglePowRad);
	//if (ins.IsNew(KEY_INPUT_U)) { degles_.x += deglePowRad; }
	//if (ins.IsNew(KEY_INPUT_O)) { degles_.x -= deglePowRad; }
}

void Camera::SetBeforeDraw(void)
{
	// クリップ距離（SetDrawScreenでリセットされる）
	SetCameraNearFar(CAMERA_NEAR, CAMERA_FAR);

	// カメラの設定（位置と角度による制限）
	SetCameraPositionAndAngle(
		pos_, angles_.x, angles_.y, angles_.z);

	// DXライブラリのカメラとEffekseerのカメラを同期する
	Effekseer_Sync3DSetting();
}

void Camera::DrawDebug(void)
{
#ifdef _DEBUG
	//DrawFormatString(0, 40, 0xffffff, "カメラ座標 : (%.2f, %.2f, %.2f)", pos_.x, pos_.y, pos_.z);

	//DrawFormatString(
		//0, 60, 0xffffff,
		//"カメラ角度：(% .2f, % .2f, % .2f)", degles_.x, degles_.y, degles_.z);
#endif // DEBUG
}

void Camera::Release(void)
{
}

void Camera::SetFollow(Player* player)
{
	player_ = player;
}

void Camera::Reset(void)
{
	// カメラ初期位置
	pos_ = DEFAULT_POS;

	// カメラの初期角度
	angles_ = DEFAULT_ANGLES;

	// カメラの初期角度
	degles_ = DEFAULT_DEGLES;
}

void Camera::SetGameClear(bool isClear)
{
	isGameClear_ = isClear;

	// ゲームクリア判定が戻されたら
	if (!isGameClear_)
	{
		Reset();
	}
}


