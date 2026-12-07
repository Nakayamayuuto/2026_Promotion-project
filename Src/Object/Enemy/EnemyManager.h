#pragma once
#include <vector>
#include <map>
class EnemyBase;
class Player;

class EnemyManager
{

public:
	// 敵の出現間隔(デーモン)
	static constexpr int SPAWN_INTERVAL_WEAVE01 = 180;

	// 敵の出現間隔(ウィザード)
	static constexpr int SPAWN_INTERVAL_WAVE02 = 240;

	// ボスの出現カウント
	static constexpr int SPAWN_INTERVAL_WAVE03 = 200;

	// ウェーブ遷移間隔
	static constexpr int CNT_WAVE01 = 500;
	static constexpr int CNT_WAVE02 = 500;

	// 敵の生成ウェーブ
	enum class WAVE
	{
		WAVE01,
		WAVE02,
		WAVE03,
		END
	};

	// コンストラクタ
	EnemyManager(Player* player);

	// デストラクタ
	~EnemyManager(void);

	void Init(void);
	void Update(void);
	void Draw(void);
	void Release(void);

	// ゲッター

	// エネミーの可変長配列を取得するゲッター
	std::vector<EnemyBase*>& GetEnemys(void);

	// ウェーブ状態がENDかどうかの判定
	bool IsWaveEnd(void);

private:

	// エネミー用のモデルハンドルID
	std::vector<int> enemyModelIds_;

	// 攻撃エフェクト用のモデルハンドルID
	std::vector<int> attackEffectModelIds_;

	// エネミー
	std::vector<EnemyBase*> enemys_;

	// プレイヤーのポインタ
	Player* player_;

	// 出現間隔
	int cntSpawn_;

	// ウェーブ遷移間隔
	int cntWave_;

	// ウェーブ状態
	WAVE wave_;

	// 状態遷移
	void ChangeWave(WAVE wave);

	// 状態別更新
	void UpdateWave1(void);
	void UpdateWave2(void);
	void UpdateWave3(void);

	// 状態別描画
	void UpdateWaveEnd(void);
};

