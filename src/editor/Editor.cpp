#include "Editor.h"

#include <memory>

#include <iostream>
#include "../MapGenerator.h"


Editor::Editor(int x, int y, int width, int height) 
{

	m_blockMap = new BlockMap();

	m_gridSize = 20;

	m_currentLayer = 0;
	m_currentBlock = 1;
	
	
	

}

void Editor::update(IRender2d* ctx)
{
	
	
	
}

void Editor::save(std::string fileName)
{
	MapGenerator g;
	g.generate(m_blockMap).save(fileName);
}

void Editor::onClick(int x, int y)
{



	if (m_currentBlock == 100)
	{
		bool v = true;
		for (Entity e : m_blockMap->m_entityes)
		{
			if (e.m_x == x && e.m_y == y)
			{
				v = false;
			}
		}

		if (v)
		{
			Entity e(x, y, m_currentLayer);
			e.m_type = m_currentEntity;
			m_blockMap->m_entityes.push_back(e);

		}
	}


	if (!m_blockMap->isBlock(x, y, m_currentLayer))
	{

			Port p, p2;

			switch (m_currentBlock)
			{
			case Solid::ID: m_blockMap->newBlock(x, y, m_currentLayer, Solid()); break;
			case CeilFloor::ID: m_blockMap->newBlock(x, y, m_currentLayer, CeilFloor()); break;
			case Port::ID: 
				m_blockMap->newBlock(x, y, m_currentLayer, p2);
				p.m_up = false;
				p2.m_up = true;
				m_blockMap->newBlock(x, y, m_currentLayer + 1, p);
			
				break;

		
					
			}
		}
	}
		
void Editor::draw(IRender2d* ctx, int x, int y, int width, int height)
{
	
	ctx->setColor(100, 100, 200);

	for (int i = 0; i < 64; i++)
	{
		for (int j = 0; j < 64; j++)
		{

		//	BlockId id = m_blockMap->getBlockId(j, i, m_currentLayer);

			
			/*
			switch (id.objType)
			{

			case Solid::ID: ctx->setColor(50, 50, 50);
				//ctx->fillRect(j * m_gridSize, i * m_gridSize, m_gridSize, m_gridSize);
				break;
			case CeilFloor::ID: ctx->setColor(200, 200, 200);
				//ctx->fillRect(j * m_gridSize, i * m_gridSize, m_gridSize, m_gridSize);
				break;
			case Port::ID: ctx->setColor(50, 50, 200);
				//ctx->fillRect(j * m_gridSize, i * m_gridSize, m_gridSize, m_gridSize);
				break;

			}
			*/
		}
	}

	/*
	for (Entity e : m_blockMap->m_entityes)
	{
		if (m_currentLayer == e.m_layer)
		{
			if (e.m_type.compare("info_player_start") == 0)
			{
				ctx->setColor(10, 10, 200);
			}
			else if (e.m_type.compare("monster_human_grunt") == 0)
			{
				ctx->setColor(200, 10, 10);
			}
			else if (e.m_type.compare("monster_zombie") == 0)
			{
				ctx->setColor(200, 100, 10);
			}
			else if (e.m_type.compare("monster_headcrab") == 0)
			{
				ctx->setColor(100, 100, 10);
			}

			ctx->fillCircle(m_gridSize * e.m_x + 10, m_gridSize * e.m_y + 10, 10);
		}
	}
	*/

}
