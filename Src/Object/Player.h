#pragma once
#include <DxLib.h>
#include <vector>
#include "../Object/Stage/BlockManager.h"

class AnimationController;
class BlockManager;
class WeaponBase;
class WeaponPunch;
class WeaponAxe;
class WeaponBoomeran;
class EnemyManager;

class Player
{
public:
	// モデルの大きさ
	static constexpr VECTOR SCALES = { 0.5f, 0.5f, 0.5f };

	// 初期位置
	static constexpr VECTOR DEFAULT_POS = { 300.0f, 110.0f, 300.0f };

	// 標準の自己発光色
	static constexpr COLOR_F COLOR_EMI_DEFAULT = { 0.5f, 0.5f, 0.5f, 0.5f };

	// 移動スピード
	static constexpr float SPEED_MOVE = 10.0f;

	// アニメーション種別
	enum class ANIM_TYPE
	{
		DEATH,
		DUCK,
		HIT_REACT,
		IDLE,
		IDLE_ATTACK,
		IDLE_HOLD,
		JUMP,
		JUMP_IDLE,
		JUMP_LAND,
		NO,
		PUNCH,
		RUN,
		RUN_ATTACK,
		RUN_HOLD,
		WALK,
		WALK_HOLD,
		WAVE,
		YES,
		MAX,
	};

	// 状態
	enum class STATE
	{
		NONE,
		STANDBY,
		KNOCKBACK,
		ATTACK,
		DEAD,
		END,
		VICTORY,
	};


	// 重力
	static constexpr float GRAVITY_POW = 0.8f;

	// ジャンプ力
	static constexpr float JUMP_POW = 20.0f;

	// 地面衝突用線分の長さ
	static constexpr float COLLISION_LEN = 10.0f;

	// リスポーン判定距離Y座標
	static constexpr float RESPAWN_JUDGMENT_POS_Y = -1500.0f;

	// リスポーン位置
	static constexpr VECTOR RESPAWN_POS = { BlockManager::WORLD_SIZE / 2, 700.0f, BlockManager::WORLD_SIZE / 2 };

	// プレイヤーの当たり判定用球体半径
	static constexpr float COLLISION_RADIUS = 30.0f;

	// ノックバックスピード
	static constexpr float SPEED_KNOCKBACK = 10.0f;

	// 標準の拡散光色
	static constexpr COLOR_F COLOR_DIF_DEFAULT = { 1.0f, 1.0f, 1.0f, 1.0f };

	// 点滅時の拡散光色
	static constexpr COLOR_F COLOR_DIF_BLINK = { 1.0f, 0.5f, 0.5f, 1.0f };

	// 点滅間隔
	static constexpr int TERM_BLINK = 8;

	// 最大HP
	static constexpr int MAX_HP = 5;

	// コンストラクタ
	Player(void);

	// デストラクタ
	~Player(void);

	void Init(void);
	void Update(void);
	void Draw(void);
	void Release(void);

	// ステージとの衝突判定
	void CollisionStage(VECTOR pos);

	// 壁との衝突判定
	void CollisionWall(VECTOR pushPos);

	// リスポーン処理
	void Respawn(void);

	// 状態遷移
	void ChangeState(STATE state);

	// 指定方向にノックバックさせる
	void KnockBack(VECTOR dirXZ, float jumpPow);

	// ダメージを与える
	void Damage(int damage);

	// 無敵中(ダメージ、ノックバックを受けない)
	bool IsInvincible(void);

	// ステートがEND状態かどうかの判定
	bool IsStateEnd(void);

	// 勝利状態に遷移
	void Victory(void);

	// ゲッター

	// プレイヤーの座標
	VECTOR GetPos(void);

	// HPの取得
	int GetHp(void);

	// プレイヤーの移動方向をゲット
	VECTOR GetDir(void);

	// ウェポンクラスをゲット
	WeaponBase* GetUseWeapon(void);

private:

	// モデルのハンドルID
	int modelId_;

	// プレイヤーの大きさ
	VECTOR scales_;

	// プレイヤーの角度
	VECTOR angles_;

	// プレイヤーの座標
	VECTOR pos_;

	// 移動方向
	VECTOR moveDir_;

	// ジャンプ力
	float jumpPow_;

	// ジャンプ判定
	bool isJump_;

	// リスポーン判定
	bool isRespawn_;

	// 

	// HP
	int hp_;

	// 状態
	STATE state_;

	// ノックバック方向
	VECTOR knockBackDir_;

	// ノックバックカウンタ(点滅用)
	int cntKnockBack_;

	// アニメーションコントローラーのインスタンス(移譲)
	AnimationController* animationController_;

	// 武器
	WeaponBase* useWeapon_;
	WeaponPunch* weaponPunch_;
	WeaponAxe* weapaonAxe_;
	WeaponBoomeran* weapaonBoomeran_;


	// ブロックマネージャーのインスタンス
	BlockManager* blocManager_;

	// 行動制限
	void ProcessMove(void);
	void ProcessJump(void);
	void ProcessAttack(void);

	// 状態遷移
	void ChangeStandby(void);
	void ChangeKnockback(void);
	void ChangeAttack(void);
	void ChangeDead(void);
	void ChangeEnd(void);
	void ChangeVictory(void);

	// 状態別更新
	void UpdateStandby(void);
	void UpdateKnockback(void);
	void UpdateAttack(void);
	void UpdateDead(void);
	void UpdateEnd(void);
	void UpdateVictory(void);

	// 状態別描画
	void DrawStandby(void);
	void DrawKnockback(void);
	void DrawAttack(void);
	void DrawDead(void);
	void DrawEnd(void);
	void DrawVictory(void);


};

