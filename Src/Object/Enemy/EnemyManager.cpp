#include "../../Application.h"
#include "../../Object/Shot/ShotBase.h"
#include "../../Manager/SceneManager.h"
#include "EnemyManager.h"
#include "EnemyBase.h"
#include "EnemyDemon.h"
#include "EnemyWizard.h"
#include "EnemyBoss.h"

EnemyManager::EnemyManager(Player* player)
{
	player_ = player;
}

EnemyManager::~EnemyManager(void)
{
}

void EnemyManager::Init(void)
{
	// 敵の出現間隔の初期化
	cntSpawn_ = 0;

	// ウェーブ遷移の間隔初期化
	cntWave_ = 0;

	// エネミーモデルのロード
	enemyModelIds_.emplace_back(
		MV1LoadModel((Application::PATH_MODEL + "Enemy/Demon.mv1").c_str()));
	enemyModelIds_.emplace_back(
		MV1LoadModel((Application::PATH_MODEL + "Enemy/Wizard.mv1").c_str()));
	enemyModelIds_.emplace_back(
		MV1LoadModel((Application::PATH_MODEL + "Enemy/Giant.mv1").c_str()));

	// 攻撃エフェクト用のモデルのロード
	attackEffectModelIds_.emplace_back(
		MV1LoadModel(
			(Application::PATH_MODEL + "Effect/Fireball/Fireball.mv1").c_str()));
	attackEffectModelIds_.emplace_back(
		MV1LoadModel(
			(Application::PATH_MODEL + "Effect/Rockfall/Rock.mv1").c_str()));

	// 1フレームの経過時間を取得
	float deltaTime = SceneManager::GetInstance().GetDeltaTime();

	// ウェーブ01から開始
	ChangeWave(WAVE::WAVE01);
}

void EnemyManager::Update(void)
{

	switch (wave_)
	{
	case EnemyManager::WAVE::WAVE01:
		UpdateWave1();
		break;
	case EnemyManager::WAVE::WAVE02:
		UpdateWave2();
		break;
	case EnemyManager::WAVE::WAVE03:
		UpdateWave3();
		break;
	case EnemyManager::WAVE::END:
		UpdateWaveEnd();
		break;
	}

	// エネミーの更新
	for (EnemyBase* enemy : enemys_)
	{
		enemy->Update();
	}
}

void EnemyManager::Draw(void)
{
	// エネミーの描画
	for (EnemyBase* enemy : enemys_)
	{
		enemy->Draw();
	}

}

void EnemyManager::Release(void)
{
	// エネミーの解放
	for (EnemyBase* enemy : enemys_)
	{
		enemy->Release();
		delete enemy;	
	}
	enemys_.clear();

	// ベースとなるモデルのメモリ解放
	for (int id : enemyModelIds_)
	{
		MV1DeleteModel(id);
	}
	enemyModelIds_.clear();

	// 攻撃エフェクト用モデルの解放
	for (int id : attackEffectModelIds_)
	{
		MV1DeleteModel(id);
	}
	attackEffectModelIds_.clear();
}

std::vector<EnemyBase*>& EnemyManager::GetEnemys(void)
{
	return enemys_;
}

bool EnemyManager::IsWaveEnd(void)
{
	return wave_ == WAVE::END;
}

void EnemyManager::ChangeWave(WAVE wave)
{
	// ウェーブ状態の更新
	wave_ = wave;

	// 出現カウンタのリセット
	cntSpawn_ = 0;

	cntWave_ = 0;
}

void EnemyManager::UpdateWave1(void)
{
	// 出現カウンタ
	cntSpawn_++;

	// 一定間隔でデーモンエネミーを出現させる
	if (cntSpawn_ % SPAWN_INTERVAL_WEAVE01 == 0)
	{
		EnemyBase* enemy = new EnemyDemon();
		//EnemyBase* enemy = new EnemyBase();
		enemy->Init(
			EnemyBase::TYPE::DEMON,
			enemyModelIds_[static_cast<int>(EnemyBase::TYPE::DEMON)],
			-1,
			player_);

		enemys_.emplace_back(enemy);
	}

	// 次のウェーブへ進む
	cntWave_++;
	if (cntWave_ % CNT_WAVE01 == 0)
	{
		ChangeWave(WAVE::WAVE02);
	}
}

void EnemyManager::UpdateWave2(void)
{
	// 出現カウンタ
	cntSpawn_++;

	// 一定間隔でウィザードエネミーを出現させる
	if (cntSpawn_ % SPAWN_INTERVAL_WAVE02 == 0)
	{
		EnemyBase* enemy = new EnemyWizard();
		enemy->Init(
			EnemyBase::TYPE::WIZARD,
			enemyModelIds_[static_cast<int>(EnemyBase::TYPE::WIZARD)],
			attackEffectModelIds_[static_cast<int>(ShotBase::TYPE::STRAIGHT)],
			player_);

		enemys_.emplace_back(enemy);
	}

	// 次のウェーブへ進む
	cntWave_++;
	if (cntWave_ % CNT_WAVE02 == 0)
	{
		ChangeWave(WAVE::WAVE03);
	}
}

void EnemyManager::UpdateWave3(void)
{
	// 出現カウンタ
	cntSpawn_++;

	// ボスの出現
	if (cntSpawn_ == SPAWN_INTERVAL_WAVE03)
	{
		EnemyBase* enemy = new EnemyBoss();
		enemy->Init(
			EnemyBase::TYPE::GIANT,
			enemyModelIds_[static_cast<int>(EnemyBase::TYPE::GIANT)],
			attackEffectModelIds_[static_cast<int>(ShotBase::TYPE::ROCK)],
			player_);

		enemys_.emplace_back(enemy);
	}

	if (cntSpawn_ >= SPAWN_INTERVAL_WAVE03)
	{
		// エネミーの全滅判定
		bool isAllDead = true;
		for (EnemyBase* enemy : enemys_)
		{
			if (enemy->IsAlive())
			{
				isAllDead = false;
				break;
			}
		}

		if (isAllDead)
		{
			ChangeWave(WAVE::END);
		}
	}
	
}

void EnemyManager::UpdateWaveEnd(void)
{
	int a = 0;
}



