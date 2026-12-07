#pragma once
#include "SceneBase.h"
class SceneManager;
class Grid;
class BlockManager;
class Player;
class EnemyManager;
class HpManager;

class GameScene : public SceneBase
{
public:

	// コンストラクタ
	GameScene(void);

	// デストラクタ
	~GameScene(void);

	void Init(void) override;
	void Update(void) override;
	void Draw(void) override;
	void Release(void) override;




private:

	// グリッド線のインスタンスのポインタ
	Grid* grid_;

	// ブロックマネージャーのインスタンスのポインタ
	BlockManager* blockManager_;

	// プレイヤーのインスタンスのポインタ
	Player* player_;

	// エネミマネージャーのインスタンスのポインタ
	EnemyManager* enemyManager_;

	// ＨＰマネージャーのインスタンスのポインタ
	HpManager* hpManager_;


	// 地面との衝突用線分
	VECTOR lineTopPos_;
	VECTOR lineDownPos_;



	// ゲームオーバー画像
	int imgGameOver_;

	// ゲームオーバー判定
	bool isGameOver_;

	// ゲームクリア画像
	int imgGameClear_;

	// ゲームクリア判定
	bool isGameClear_;

	// 背景画像
	int imgbackGround_;

	// LaserエフェクトのリソースのハンドルID
	int LaserEffectResId_;

	// Laserエフェクトの再生のハンドルID
	int LaserEffectPlayId_;

	// 衝突判定
	void Collision(void);

	// ステージブロックとプレイヤーの衝突
	void CollisionStage(void);

	// 衝突判定用関数
	void CollisionEnemy(void);

	// プレイヤーの武器とエネミーの衝突関数
	void CollisionWeapon(void);
};

