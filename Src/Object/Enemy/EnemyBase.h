#pragma once
#include <DxLib.h>
#include <vector>
#include "../../Object/Stage/BlockManager.h"

class Player;
class AnimationController;
class ShotBase;

class EnemyBase
{
public:
	// モデルの大きさ
	static constexpr VECTOR SCALES = { 0.5f, 0.5f, 0.5f };

	// 初期位置
	static constexpr VECTOR DEFAULT_POS = { 0.0f, 100.0f, 0.0f };

	// 標準の自己発光色
	static constexpr COLOR_F COLOR_EMI_DEFAULT = { 0.6f, 0.6f, 0.6f, 1.0f };

	// 移動スピード
	static constexpr float SPEED_MOVE = 5.0f;

	// アニメーションスピード
	static constexpr float SPEED_ANIM = 30.0f;

	// ステージの中心座標
	static constexpr VECTOR STAGE_CENTER_POS = { BlockManager::WORLD_SIZE / 2, 100.0f, BlockManager::WORLD_SIZE / 2 };

	// ランダムな角度
	static constexpr int RANDAM_ANGLES = 359;

	// 標準の拡散光色
	static constexpr COLOR_F COLOR_DIF_DEFAULT = { 0.4f, 0.4f, 0.4f, 1.0f };

	// 点滅時の拡散光色
	static constexpr COLOR_F COLOR_DIF_BLINK = { 1.0f, 0.2f, 0.2f, 1.0f };

	// 点滅間隔
	static constexpr int TERM_BLINK = 8;

	// 被ダメ時間
	static constexpr int CNT_HIT_REACT = 40;

	// 死亡時間
	static constexpr int CNT_DEAD_REACT = 80;


	// エネミー種別
	enum class TYPE
	{
		DEMON,
		WIZARD,
		GIANT,
		MAX,
	};

	// アニメーション種別
	enum class ANIM_TYPE
	{
		ATTACK,
		DEATH,
		HIT_REACT,
		IDLE,
		JUMP,
		RUN,
		WALK,
		MAX,
	};

	// 状態
	enum class STATE
	{
		NONE,
		STANDBY,
		ATTACK,
		HIT_REACT,
		DEAD_REACT,
		END
	};

	// コンストラクタ
	EnemyBase(void);

	// デストラクタ
	virtual ~EnemyBase(void);

	// 初期化
	void Init(TYPE type, int baseModelId, int baseAttackEffectModelId, Player* player);
	// 更新
	void Update(void);

	// 描画
	void Draw(void);

	// 解放
	void Release(void);

	// 状態遷移
	void ChangeState(STATE state);

	// ダメージを与える
	void Damage(int damage);

	// 衝突判定が有効な状態
	bool IsCollisionState(void);

	// ゲッター

	// 敵の衝突判定用半径
	float GetCollisionRadius(void);

	// エネミーの座標
	VECTOR GetPos(void);

	// エネミーの胴体座標
	VECTOR GetBodyPos(void);

	// 弾の可変長配列を取得するゲッター
	std::vector<ShotBase*>& GetShots(void);

	// 生存判定
	bool IsAlive(void);

protected:

	// エネミーの追従対象
	Player* player_;

	// アニメーションコントローラーのインスタンス(委譲)
	AnimationController* animationController_;

	// 弾(可変長配列)
	std::vector<ShotBase*> shots_;

	// 種別
	TYPE type_;

	// 状態
	STATE state_;

	// モデルのハンドルID
	int modelId_;

	// エネミー大きさ
	VECTOR scales_;

	// エネミー角度
	VECTOR angles_;

	// エネミー座標
	VECTOR pos_;

	// エネミーの移動方向
	VECTOR moveDir_;

	// エネミーの移動
	int speed_;

	// エネミーのHP
	int hp_;

	// エネミーの出現範囲
	float spawnRange_;

	// アニメーションループ判定
	bool isLoop_;

	// 攻撃カウンタ
	float cntAttack_;

	// エフェクト用モデルハンドルID
	int baseAttackEffectModelId_;

	// 衝突判定用半径
	float collisionRadius_;

	// 被ダメカウンタ（点滅演出に使用）
	int cuntHitReact_;

	// プレイヤーの方向を向く関数
	void LookPlayer(void);

	// エネミーの移動関数
	void Move(void);

	// ランダムな位置にスポーンする関数
	void SetSpawnPosition(void);

	// パラメータ設定(純粋仮想関数)
	virtual void SetParam(void) = 0;

	// 状態遷移
	virtual void ChangeStandby(void);
	virtual void ChangeAttack(void);
	virtual void ChangeHit(void);
	virtual void ChangeDead(void);
	virtual void ChangeEnde(void);

	// 状態別更新
	virtual void UpdateStandby(void);
	virtual void UpdateAttack(void);
	virtual void UpdateHit(void);
	virtual void UpdateDead(void);
	virtual void UpdateEnde(void);

	// 状態別描画
	virtual void DrawStandby(void);
	virtual void DrawAttack(void);
	virtual void DrawHit(void);
	virtual void DrawDead(void);
	virtual void DrawEnde(void);

	// 弾の更新
	void UpdateShot(void);

	// 弾の描画
	void DrawShot(void);

	// 有効な弾を取得
	ShotBase* GetValidShot(void);
};

