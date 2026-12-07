#include <DxLib.h>
#include "Grid.h"

Grid::Grid(void)
{
}

Grid::~Grid(void)
{
}

void Grid::Init(void)
{
}

void Grid::Update(void)
{
}

void Grid::Draw(void)
{
	// xŽ²
	for (int z = -HNUM; z < HNUM; z++)
	{
		VECTOR sPos = { -HLEN, 0.0f, static_cast<float>(z * TERM) };
		VECTOR ePos = { HLEN, 0.0f, static_cast<float>(z * TERM) };
		DrawLine3D(sPos, ePos, 0xff0000);

		// ‹…‘Ì‚Ì•`‰æ
		DrawSphere3D(ePos, 30.0f, 30, 0xff0000, 0xff0000, true);
	}

	// ZŽ²
	for (int x = -HNUM; x < HNUM; x++)
	{
		VECTOR sPos = { static_cast<float>(x * TERM), 0.0f, -HLEN };
		VECTOR ePos = { static_cast<float>(x * TERM), 0.0f, HLEN };
		DrawLine3D(sPos, ePos, 0x0000ff);

		// ‹…‘Ì‚Ì•`‰æ
		DrawSphere3D(ePos, 30.0f, 30, 0x0000ff, 0x0000ff, true);
	}

	// YŽ²
	VECTOR sPos = { 0.0f, -HLEN, 0.0f };
	VECTOR ePos = { 0.0f, HLEN, 0.0f };
	DrawLine3D(sPos, ePos, 0x00ff00);

	// ‹…‘Ì‚Ì•`‰æ
	DrawSphere3D(ePos, 50.0f, 30, 0x00ff00, 0x00ff00, true);


}

void Grid::Release(void)
{
}
