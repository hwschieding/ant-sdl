#ifndef ANT_H
#define ANT_H

#include "AntGrid.h"

namespace Simulation
{
	enum AntDirection {
		EAST,
		SOUTH,
		WEST,
		NORTH,
	};

	class Ant
	{
	public:
		explicit Ant(int startX, int startY);
		explicit Ant(int startX, int startY, AntDirection startDir);
		explicit Ant();

		void step(Grid::AntGrid& grid);
	private:
		int m_x;
		int m_y;
		int m_dir; // 0: east, 1: south, 2: west, 3: north
	private:
		void turnClockwise();
		void turnCCwise();
	};
}

#endif