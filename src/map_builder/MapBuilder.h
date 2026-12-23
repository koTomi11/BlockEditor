#pragma once

#include <string>
#include <glm/glm.hpp>
#include "MapUtil.h"
#include <vector>

#define DEFAULT_TEXTURE "C2A1_W1A"

class Plane
{

public:

	std::string m_texture;
	glm::vec3 m_point1, m_point2, m_point3;
	glm::vec4 m_uAxis, m_vAxis;
	glm::vec3 m_rotScale;

	std::string toString();

	Plane(int px0, int py0, int pz0,
		int px1, int py1, int pz1,
		int px2, int py2, int pz2,
		std::string texture = "AAATRIGGER")
	{
		m_point1 = glm::vec3(px0, py0, pz0);
		m_point2 = glm::vec3(px1, py1, pz1);
		m_point3 = glm::vec3(px2, py2, pz2);
		m_texture = texture;
		m_uAxis = glm::vec4(0, 0, 0, 0);
		m_vAxis = glm::vec4(0, 0, 0, 0);
		m_rotScale = glm::vec3(0, 0, 1);
	}

	Plane(int px0, int py0, int pz0,
		int px1, int py1, int pz1,
		int px2, int py2, int pz2,
		std::string texture,
		float ux, float uy, float uz, float us,
		float vx, float vy, float vz, float vs,
		float rx, float ry, float s
	)
	{

		m_point1 = glm::vec3(px0, py0, pz0);
		m_point2 = glm::vec3(px1, py1, pz1);
		m_point3 = glm::vec3(px2, py2, pz2);
		m_texture = texture;
		m_uAxis = glm::vec4(ux, uy, uz, us);
		m_vAxis = glm::vec4(vx, vy, vz, vs);
		m_rotScale  = glm::vec3(rx, ry, s);

	}

	void move(int x, int y, int z)
	{
		m_point1.x += x; m_point1.y += y; m_point1.z += z;
		m_point2.x += x; m_point2.y += y; m_point2.z += z;
		m_point3.x += x; m_point3.y += y; m_point3.z += z;
	}

	

};


class MapEntity
{

public:

	std::vector<std::string> attribs;

	void addAttrib(std::string key, std::string value)
	{
		attribs.push_back(MapUtil::stringPairToString(key, value));
	}

};

class Brush
{

public:

	std::vector<Plane> planes;

	void init();

	std::string toString();

	void init(int x1, int y1, int z1, int x2, int y2, int z2);
	void init2(int px, int py, int pz, int sx, int sy, int sz);

	void initCube(int size);
	void initWall(int x, int y, int z);

	void move(int x, int y, int z);
	

};

class MapBuilder
{

public:

	std::vector<Brush> brushs;
	std::vector<MapEntity> entities;

	void writeBrush(int px, int py, int pz, int sx, int sy, int sz);
	void addEntity(int x, int y, int z, std::string name);
	void addBlock(int x, int y, int z);
	void save(std::string fileName);

};