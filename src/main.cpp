#include "RenderContext.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <iostream>

void start()
{
	Context::ContextInit windowInit{
		"Langton's Ant",
		800,
		800
	};

	Context::RenderContext context{ windowInit };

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
	}
}

int main(int argc, char* argv[])
{
	try
	{
		start();
	}
	catch (const std::runtime_error& e)
	{
		SDL_Log("Error: %s", e.what());
		return 1;
	}

    return 0;
}
