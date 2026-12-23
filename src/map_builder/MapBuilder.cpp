#include "MapBuilder.h"

#include <fstream>
#include <iostream>



std::string Plane::toString()
{
	std::string str;

	str.append(MapUtil::pointToString(m_point1)); str.append(" ");
	str.append(MapUtil::pointToString(m_point2)); str.append(" ");
	str.append(MapUtil::pointToString(m_point3)); str.append(" ");
	str.append(m_texture); str.append(" ");
	str.append(MapUtil::textureAxistoString(m_uAxis)); str.append(" ");
	str.append(MapUtil::textureAxistoString(m_vAxis)); str.append(" ");
	str.append(MapUtil::rotScaletoString(m_rotScale)); 
		
	return str;
}

std::string Brush::toString()
{
	std::string str;

	str.append("{\n");
	for (Plane p : planes)
	{
		str.append(p.toString()); str.append("\n");
	}
	str.append("}");

	return str;
}

void Brush::init()
{

}


void Brush::initWall(int x, int y, int z)
{
	float h = x / 2.0f;
	float h1 = y / 2.0f;
	float h2= z / 2.0f;

	planes.push_back(Plane(-h, h1, h2, h, h1, h2, h, -h1, h2, DEFAULT_TEXTURE, 1, 0, 0, 0, 0, -1, 0, 0, 0, 1, 1));
	planes.push_back(Plane(-h, -h1, -h2, h, -h1, -h2, h, h1, -h2, DEFAULT_TEXTURE, 1, 0, 0, 0, 0, -1, 0, 0, 0, 1, 1));
	planes.push_back(Plane(-h, h1, h2, -h, -h1, h2, -h, -h1, -h2, DEFAULT_TEXTURE, 0, 1, 0, 0, 0, 0, -1, 0, 0, 1, 1));

	planes.push_back(Plane(h, h1, -h2, h, -h1, -h2, h, -h1, h2, DEFAULT_TEXTURE, 0, 1, 0, 0, 0, 0, -1, 0, 0, 1, 1));
	planes.push_back(Plane(h, h1, h2, -h, h1, h2, -h, h1, -h2, DEFAULT_TEXTURE, 1, 0, 0, 0, 0, 0, -1, 0, 0, 1, 1));
	planes.push_back(Plane(h, -h1, -h2, -h, -h1, -h2, -h, -h1, h2, DEFAULT_TEXTURE, 1, 0, 0, 0, 0, 0, -1, 0, 0, 1, 1));
}

void Brush::init2(int px, int py, int pz, int sx, int sy, int sz)
{
	init(px, py, pz, px + sx, py + sy, pz + sz);
}

void Brush::init(int x1, int y1, int z1, int x2, int y2, int z2) 
{


	// 1. Felsõ sík (Top: z2)
	planes.push_back(Plane(x1, y2, z2, x2, y2, z2, x2, y1, z2, DEFAULT_TEXTURE, 1, 0, 0, 0, 0, -1, 0, 0, 0, 1, 1));
	// 2. Alsó sík (Bottom: z1)
	planes.push_back(Plane(x1, y1, z1, x2, y1, z1, x2, y2, z1, DEFAULT_TEXTURE, 1, 0, 0, 0, 0, -1, 0, 0, 0, 1, 1));
	// 3. Bal sík (Left: x1)
	planes.push_back(Plane(x1, y2, z2, x1, y1, z2, x1, y1, z1, DEFAULT_TEXTURE, 0, 1, 0, 0, 0, 0, -1, 0, 0, 1, 1));
	// 4. Jobb sík (Right: x2)
	planes.push_back(Plane(x2, y1, z2, x2, y2, z2, x2, y2, z1, DEFAULT_TEXTURE, 0, 1, 0, 0, 0, 0, -1, 0, 0, 1, 1));
	// 5. Hátsó sík (Back: y2)
	planes.push_back(Plane(x2, y2, z2, x1, y2, z2, x1, y2, z1, DEFAULT_TEXTURE, 1, 0, 0, 0, 0, 0, -1, 0, 0, 1, 1));
	// 6. Elsõ sík (Front: y1)
	planes.push_back(Plane(x1, y1, z2, x2, y1, z2, x2, y1, z1, DEFAULT_TEXTURE, 1, 0, 0, 0, 0, 0, -1, 0, 0, 1, 1));
}


void Brush::initCube(int size)
{
	
	float h = size / 2.0f;

	planes.push_back(Plane(-h,h,h,   h,h,h,   h,-h,h,   DEFAULT_TEXTURE,    1,0,0,0, 0,-1,0,0, 0,1,1));
	planes.push_back(Plane(-h,-h,-h, h,-h,-h, h,h,-h, DEFAULT_TEXTURE,      1,0,0,0, 0,-1,0,0, 0,1,1));
	planes.push_back(Plane(-h,h,h,   -h,-h,h,   -h,-h,-h, DEFAULT_TEXTURE, 0,1,0,0, 0,0,-1,0, 0,1,1));

	planes.push_back(Plane(h,h,-h,  h,-h,-h, h,-h,h, DEFAULT_TEXTURE,        0,1,0,0, 0,0,-1,0, 0,1,1));
	planes.push_back(Plane(h,h,h,   -h,h,h,  -h,h,-h, DEFAULT_TEXTURE,      1,0,0,0, 0,0,-1,0, 0,1,1));
	planes.push_back(Plane(h,-h,-h,  -h,-h,-h,  -h,-h,h, DEFAULT_TEXTURE,    1,0,0,0, 0,0,-1,0, 0,1,1));

}

void Brush::move(int x, int y, int z)
{
	for (Plane& p : planes)
	{
		p.move(x, y, z);
	}
}



void MapBuilder::addBlock(int x, int y, int z)
{
	Brush b;
	b.initCube(128);
	//b.initWall(10, 128, 128);
	b.move(x, y, z);
	brushs.push_back(b);
}
void MapBuilder::writeBrush(int px, int py, int pz, int sx, int sy, int sz)
{
	Brush b;
	b.init2(px, py,  pz, sx, sy, sz);
	brushs.push_back(b);
}

void MapBuilder::addEntity(int x, int y, int z, std::string name)
{
	MapEntity e;
	e.addAttrib("origin", MapUtil::posToString(x, y, z));
	e.addAttrib("classname", name);
	entities.push_back(e);
}

void MapBuilder::save(std::string fileName)
{
	
	std::string path("F:\\Users\\asdf\\Desktop\\");
	path.append(fileName);

	std::ofstream file(path);

	if (file.is_open())
	{

		file << "{\n";
		file << MapUtil::stringPairToString("classname", "worldspawn") << "\n";
		file << MapUtil::stringPairToString("mapversion", "220") << "\n";
		file << MapUtil::stringPairToString("wad", "C:\\wads\\halflife.wad") << "\n";
		
	

		for (int i = 0; i < brushs.size(); i++)
		{
			file << brushs[i].toString() << "\n";
		}

		file << "}\n";


		for (MapEntity e : entities)
		{

			file << "{\n";

			for (std::string s : e.attribs)
			{
				file << s << "\n";
			}

			file << "}\n";
		}
		
		
		file.close();
	}
}