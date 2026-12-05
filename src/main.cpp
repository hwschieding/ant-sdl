#include "RenderContext.h"
#include "AntGrid.h"
#include "Ant.h"
#include "Canvas.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <stdexcept>
#include <iostream>

static inline constexpr int gridWidth{ 900 };
static inline constexpr int gridHeight{ 600 };
static inline constexpr int scalingFactor{ 2 };

static inline constexpr int antStartX{ gridWidth / 2 };
static inline constexpr int antStartY{ gridHeight / 2 };

static inline constexpr int stepsPerFrame{ 500 };

//static inline constexpr Uint64 infoFrequency{ 100 };

void start()
{
	Context::ContextInit windowInit{
		.width = gridWidth,
		.height = gridHeight,
		.scaleFactor = scalingFactor,
		.title = "Langton's Ant"
	};

	Context::RenderContext context{ windowInit };
	Grid::AntGrid grid{ context, gridWidth, gridHeight };
	Simulation::Ant ant1{ antStartX, antStartY };
	// Simulation::Ant ant2{ 200, windowInit.height / 2 };

	bool running{ true };
	SDL_Event event;

	Uint64 startTime{ SDL_GetTicks() };

	Uint64 frameCount{ 0 };
	Uint64 antSteps{ 0 };
	float fps{ 0.0f };

	SDL_Log(
		"Starting ant at %i, %i on %ix%i canvas, %i steps per frame",
		antStartX,
		antStartY,
		gridWidth,
		gridHeight,
		stepsPerFrame
	);

	while (running)
	{
		while (SDL_PollEvent(&event))
		{
			if (event.type == SDL_EVENT_QUIT)
			{
				running = false;
			}
		}

		// Ant simulation
		for (int steps{ 0 }; steps < stepsPerFrame; ++steps)
		{
			ant1.step(grid);
			++antSteps;
		}
		grid.updateTexture();

		// Rendering
		SDL_RenderClear(context.renderer());
		SDL_RenderTexture(context.renderer(), grid.texture(), NULL, NULL);
		SDL_RenderPresent(context.renderer());

		// FPS and info printing
		++frameCount;

		Uint64 now{ SDL_GetTicks() };
		Uint64 elapsed{ now - startTime };

		if (elapsed > 1000)
		{
			fps = static_cast<float>(frameCount) / (static_cast<float>(elapsed) / 1000.0f);
			frameCount = 0;
			startTime = now;

			std::cout
				<< "\r\033[2K"
				<< "FPS: "
				<< fps
				<< "\tStep #"
				<< antSteps
				<< std::flush
			;
		}
	}
	std::cout << '\n';
}

int main(int argc, char* argv[])
{
	try
	{
		//start();

		// test code
		Simulation::Canvas canvas{};

		auto coord{ Simulation::CanvasCoord{ 140, 140 } };

		std::cout << static_cast<int>(canvas.getPoint(coord)) << '\n';

		Uint8* point{ canvas.getModifiablePoint(coord) };

		std::cout << "Point = " << static_cast<int>(*point) << '\n';

		*point = 1u;

		std::cout << static_cast<int>(canvas.getPoint(coord)) << '\n';

		auto coord2{ Simulation::CanvasCoord{ 141, 140 } };

		std::cout << "\nGetting new point...\n";
		Uint8 *point2{ canvas.getModifiablePoint(coord2) };
		std::cout << "Point2 = " << static_cast<int>(*point2) << '\n';

	}
	catch (const std::exception& e)
	{
		SDL_Log("Error: %s", e.what());
		return 1;
	}

    return 0;
}
