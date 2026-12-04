#include "RenderContext.h"
#include "AntGrid.h"
#include "Ant.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <stdexcept>
//#include <iostream>

static inline constexpr int gridWidth{ 300 };
static inline constexpr int gridHeight{ gridWidth };
static inline constexpr int scalingFactor{ 4 };

static inline constexpr int antStartX{ gridWidth / 2 };
static inline constexpr int antStartY{ gridHeight / 2 };

static inline constexpr int stepsPerFrame{ 50 };

void start()
{
	Context::ContextInit windowInit{
		"Langton's Ant",
		gridWidth,
		gridHeight,
		scalingFactor
	};

	Context::RenderContext context{ windowInit };
	Grid::AntGrid grid{ context, gridWidth, gridHeight };
	Simulation::Ant ant1{ antStartX, antStartY };
	// Simulation::Ant ant2{ 200, windowInit.height / 2 };

	bool running{ true };
	SDL_Event event;

	while (running)
	{
		while (SDL_PollEvent(&event))
		{
			if (event.type == SDL_EVENT_QUIT)
			{
				running = false;
			}
		}

		for (int steps{ 0 }; steps < stepsPerFrame; ++steps)
		{
			ant1.step(grid);
		}
		//ant2.step(grid);
		grid.updateTexture();
		
		SDL_RenderClear(context.renderer());
		SDL_RenderTexture(context.renderer(), grid.texture(), NULL, NULL);
		SDL_RenderPresent(context.renderer());
	}
}

int main(int argc, char* argv[])
{
	try
	{
		start();
	}
	catch (const std::exception& e)
	{
		SDL_Log("Error: %s", e.what());
		return 1;
	}

    return 0;
}
