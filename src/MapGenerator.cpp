#include "MapGenerator.h"


MapBuilder MapGenerator::generate(BlockMap* blocks)
{

	for (Entity e : blocks->m_entityes)
	{
		m_map.addEntity(e.m_x * SIZE, e.m_y * SIZE, e.m_layer * SIZE * 3, e.m_type);
	}

	addWalls(blocks);
	


		return m_map;
	}

bool MapGenerator::isWall(int x, int y, BlockMap* blocks)
{
	return blocks->isBlock(x,y, 0);
}

void MapGenerator::addWalls(BlockMap* blocks)
{

	int halfThick = WALL_THICKNESS / 2;
	int arm = (BLOCK_SIZE - WALL_THICKNESS) / 2; // Üres hely a mag és a cella széle között

	for (int y = 0; y < blocks->m_height; ++y) {
		for (int x = 0; x < blocks->m_width; ++x) {
			if (!isWall(x, y, blocks)) continue;

			bool up = isWall(x, y - 1, blocks);
			bool down = isWall(x, y + 1, blocks);
			bool left = isWall(x - 1, y, blocks);
			bool right = isWall(x + 1, y, blocks);

			if (up && down)
			{
				m_map.writeBrush(x * BLOCK_SIZE + arm, y * BLOCK_SIZE, 0, WALL_THICKNESS, BLOCK_SIZE, BLOCK_SIZE);
			}

			if (left && right)
			{
				m_map.writeBrush(x * BLOCK_SIZE, y * BLOCK_SIZE + arm, 0, BLOCK_SIZE, WALL_THICKNESS, BLOCK_SIZE);
			}
			
		}
	}
}