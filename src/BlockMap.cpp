#include "BlockMap.h"

BlockMap::BlockMap(int width, int height)
{

	m_width = width;
	m_height = height;

	m_bitmap = new BlockId[m_width * m_height];
	memset(m_bitmap, 0, m_width * m_height * sizeof(BlockId));
}

bool BlockMap::isBlock(int x, int y, int layer)
{
	return getBlockId(x,y,layer).objType != 0;
}

BlockId BlockMap::getBlockId(int x, int y, int layer)
{
	BlockId id = m_bitmap[y * m_width + x];

	

	return id;
}

Block& BlockMap::getBaseObject(BlockId id)
{

	switch (id.objType)
	{
		case Solid::ID:  return m_solids[id.objIndex]; break;
		case CeilFloor::ID:  return m_cf[id.objIndex]; break;
		case Port::ID:  return m_ports[id.objIndex]; break;
		case Empty::ID:  return m_emptys[id.objIndex]; break;
	}

	return Block();
}

void BlockMap::addToBitmap(int x, int y, int layer, BlockId id)
{
	m_bitmap[y * m_width + x] = id;

}