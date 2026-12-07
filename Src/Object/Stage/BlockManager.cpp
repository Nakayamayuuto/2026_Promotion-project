#include <string>
#include <fstream>
#include "../../Application.h"
#include "../../Utility/AsoUtility.h"
#include "Block.h"
#include "BlockManager.h"

BlockManager::BlockManager(void)
{
}
BlockManager::~BlockManager(void)
{
}
void BlockManager::Init(void)
{
	// 各種ブロックモデルのロード
	std::string PATH = Application::PATH_MODEL + "Blocks/";
	baseBlockModelIds_[0] = MV1LoadModel((PATH + "Block_Grass.mv1").c_str());
	baseBlockModelIds_[1] = MV1LoadModel((PATH + "Block_Metal.mv1").c_str());
	baseBlockModelIds_[2] = MV1LoadModel((PATH + "Block_Cheese.mv1").c_str());
	baseBlockModelIds_[3] = MV1LoadModel((PATH + "Block_Coal.mv1").c_str());
	baseBlockModelIds_[4] = MV1LoadModel((PATH + "Block_Crate.mv1").c_str());
	baseBlockModelIds_[5] = MV1LoadModel((PATH + "Block_Stone.mv1").c_str());

	// 外部ファイルからマップデータを読み込む
	LoadMapCsvData();
}
void BlockManager::Update(void)
{
}
void BlockManager::Draw(void)
{
	// マップの描画
	for (int y = 0; y < NUM_BLOCK_Y; y++)
	{
		for (int z = 0; z < NUM_BLOCK_Z; z++)
		{
			for (int x = 0; x < NUM_BLOCK_X; x++)
			{
				// ブロックが存在しないマスは描画をしない
				if (blocks_[y][z][x] != nullptr)
				{
					blocks_[y][z][x]->Draw();
				}
			}
		}
	}
}

void BlockManager::Release(void)
{
	// モデルのメモリ解放
	for (int y = 0; y < NUM_BLOCK_Y; y++)
	{
		for (int z = 0; z < NUM_BLOCK_Z; z++)
		{
			for (int x = 0; x < NUM_BLOCK_X; x++)
			{
				// ブロックが存在しなければ解放をしない
				if (blocks_[y][z][x] != nullptr)
				{
					blocks_[y][z][x]->Release();
					delete blocks_[y][z][x];
					blocks_[y][z][x] = nullptr;
				}
			}
		}
	}
}

bool BlockManager::IsCollisionLine(VECTOR topPos, VECTOR downPos, MV1_COLL_RESULT_POLY* result)
{
	bool isHit = false;

	// ヒットしたY座標の最大値
	//float maxHitY = -999999.0f;

	for (int y = 0; y < NUM_BLOCK_Y; y++)
	{
		for (int z = 0; z < NUM_BLOCK_Z; z++)
		{
			for (int x = 0; x < NUM_BLOCK_X; x++)
			{
				// 3次元配列からBlock情報を取り出す
				Block* block = blocks_[y][z][x];

				// ブロックが存在しないときは判定をスキップ
				if (block == nullptr || block->GetModelId() == -1)
				{
					continue;
				}

				// 線分とモデルの衝突判定
				MV1_COLL_RESULT_POLY res =
					MV1CollCheck_Line(block->GetModelId(), -1, topPos, downPos);
				if (res.HitFlag)
				{
					// 今までヒットした位置より高い場所なら結果を更新
					//if (!isHit || res.HitPosition.y > maxHitY)
					//{
						// ヒットした最大値を更新
						//maxHitY = res.HitPosition.y;

						// 結果を返す
						*result = res;
						return true;
					//}
				}
			}
		}
	}
	return isHit;
}

bool BlockManager::IsCollisionWall(VECTOR centerPos, float radius, VECTOR* outPushPos)
{
	bool isHit = false;
	VECTOR currentCenter = centerPos;

	for (int y = 0; y < NUM_BLOCK_Y; y++)
	{
		for (int z = 0; z < NUM_BLOCK_Z; z++)
		{
			for (int x = 0; x < NUM_BLOCK_X; x++)
			{
				// 3次元配列からBlock情報を取り出す
				Block* block = blocks_[y][z][x];

				// ブロックが存在しないときは判定をスキップ
				if (block == nullptr || block->GetModelId() == -1)
				{
					continue;
				}

				// 球体とブロックモデルの衝突判定
				MV1_COLL_RESULT_POLY_DIM hitDim =
					MV1CollCheck_Sphere(block->GetModelId(), -1, currentCenter, radius);

				if (hitDim.HitNum > 0)
				{
					for (int i = 0; i < hitDim.HitNum; i++)
					{
						const MV1_COLL_RESULT_POLY& poly = hitDim.Dim[i];

						// 床などの（法線が上下を向いている面）は壁判定から除外
						if (fabs(poly.Normal.y) > 0.5f)
						{
							continue;
						}

						// 弾の中心からポリゴンの最新の接点までのベクトル
						VECTOR diff = VSub(currentCenter, poly.HitPosition);
						diff.y = 0.0f;
						float dist = VSize(diff);

						// 半径よりも内側にめり込んでいる場合、外へ押し出す
						if (dist < radius)
						{
							isHit = true;

							// 押し戻す方向
							VECTOR pushDir = poly.Normal;
							pushDir.y = 0.0f;
							if (VSize(pushDir) > 0.0001f)
							{
								pushDir = VNorm(pushDir);
							}

							// めり込んだ部分だけ外側にずらす
							float pushLen = radius - dist;
							currentCenter = VAdd(currentCenter, VScale(pushDir, pushLen));
						}
					}
				}

				// メモリの解放(MV1CollCheck_Sphere は必ず終了処理が必要)
				MV1CollResultPolyDimTerminate(hitDim);


			}
		}
	}

	if (isHit)
	{
		*outPushPos = currentCenter;
	}

	return isHit;
}



void BlockManager::LoadMapCsvData(void)
{
	// 配列を初期化
	for (int y = 0; y < NUM_BLOCK_Y; y++)
	{
		for (int z = 0; z < NUM_BLOCK_Z; z++)
		{
			for (int x = 0; x < NUM_BLOCK_X; x++)
			{
				blocks_[y][z][x] = nullptr;
			}
		}
	}

	// 階層ごとのCSVファイル名リスト
	const std::string fileNames[NUM_BLOCK_Y] = {
		Application::PATH_MAP_DATA + "MapData3.csv",
		Application::PATH_MAP_DATA + "MapData3_layer2.csv",
		Application::PATH_MAP_DATA + "MapData3_layer3.csv"
	};

	// 階層ごとにCSVを読み込む
	for (int y = 0; y < NUM_BLOCK_Y; y++)
	{
		LoadLayerCsv(y, fileNames[y]);
	}


}

void BlockManager::LoadLayerCsv(int y, const std::string& fileName)
{
	// ファイルの読込
	std::ifstream ifs(fileName);
	if (!ifs)
	{
		// エラーが発生
		return;
	}

	// ファイルを１行ずつ読み込む
	std::string line;
	std::vector<std::string> strSplit;
	int chipNo = 0;
	int z = 0;

	while (getline(ifs, line))
	{
		// １行をカンマ区切りで分割
		// 1行の文字情報
		// 1行を1文字の動的配列に分割
		strSplit = AsoUtility::Split(line, ',');
		for (int x = 0; x < strSplit.size(); x++) {

			// stringからintに変換
			chipNo = stoi(strSplit[x]);

			// －1の場合ブロックを生成せずnullのままにする
			if (chipNo < 0)
			{
				continue;
			}

			// int型をキャストして enum classに変換
			Block::TYPE type = static_cast<Block::TYPE>(chipNo);

			// 先に読み込んでいたモデルのハンドルIDを取得する
			int baseModelId = baseBlockModelIds_[chipNo];

			// ブロックを生成
			Block* block = new Block();
			block->Create(type, baseModelId, x, y, z);

			// ２次元配列にブロッククラスのポインタを格納
			blocks_[y][z][x] = block;
		}

		z++;
	}

	ifs.close();
}
