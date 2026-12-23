#pragma once

#include "BlockMap.h"
#include "map_builder/MapBuilder.h"

#define SIZE 128

const int BLOCK_SIZE = 64;        // Egy cella mérete (pl. 64x64 egység)
const int WALL_THICKNESS = 16;    // A középre igazított fal vastagsága (páros szám legyen!)
const int WALL_HEIGHT = 128;

class MapGenerator
{

public:

	MapBuilder m_map;

	MapBuilder generate(BlockMap* blocks);

	void addWalls(BlockMap* blocks);
	bool isWall(int x, int y, BlockMap* blocks);

};