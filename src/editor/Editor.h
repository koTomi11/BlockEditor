#pragma once

#include "../map_builder/MapBuilder.h"

#include "../BlockMap.h"

#include <IRender.h>
#include <GuiButton.h>

enum Btns
{
	Btns_SET_LAYER_N,
	Btns_SET_LAYER_P,

	Btns_SET_SOLID,
	Btns_SET_CEILFLOOR,
	Btns_SET_PORT,

	Btns_PLAYER,
	Btns_ZOMBIE,
	Btns_HEADCRAB,
	Btns_SOLDIER,

	

};


class Editor 
{

public:

	BlockMap* m_blockMap;

	int m_currentLayer;
	int m_currentBlock;

	int m_gridSize;

	std::string m_currentEntity;

	Editor(int x, int y, int width, int height);

	void update(IRender2d* ctx);
	void save(std::string fileName);

	void onClick(int x, int y) ;
	void draw(IRender2d* ctx, int x, int y, int width, int height);

};