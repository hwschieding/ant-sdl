#include "Ant.h"
#include "AntGrid.h"
#include "ColorConstants.h"

namespace Simulation
{
	Ant::Ant(int startX, int startY, AntDirection startDir)
		: m_x{ startX }
		, m_y{ startY }
		, m_dir{ startDir }
	{
	}

	Ant::Ant(int startX, int startY)
		: Ant{ startX, startY, EAST }
	{
	}

	Ant::Ant()
		: Ant{ 0, 0, EAST }
	{}

	void Ant::step(Grid::AntGrid& grid)
	{
		if (grid.getPixel(m_x, m_y) == colorWhite)
		{
			turnClockwise();
			grid.setPixel(m_x, m_y, colorBlack);
		}
		else
		{
			turnCCwise();
			grid.setPixel(m_x, m_y, colorWhite);
		}

		static constexpr int moveX[4]{ 1, 0, -1, 0 };
		static constexpr int moveY[4]{ 0, 1, 0, -1 };

		m_x = (m_x + moveX[m_dir] + grid.width()) % grid.width();
		m_y = (m_y + moveY[m_dir] + grid.height()) % grid.height();

		//SDL_Log("Ant is now at %i, %i", m_x, m_y);
	}

	void Ant::turnClockwise()
	{
		m_dir = (m_dir + 1) & 3;
	}

	void Ant::turnCCwise()
	{
		m_dir = (m_dir + 3) & 3;
	}
}