#include "RenderContext.h"

#include <SDL3/SDL.h>
#include <stdexcept>

namespace Context {
	void initSDLOrThrow()
	{
		if (!SDL_Init(SDL_INIT_VIDEO))
		{
			throw std::runtime_error("Failed to init SDL");
		}
	}

	RenderContext::RenderContext(
		const char* title,
		int width,
		int height,
		int scaleFactor,
		SDL_WindowFlags flags
	)
		: m_windowWidth{width * scaleFactor}
		, m_windowHeight{height * scaleFactor}
	{
		SDL_Log("Initializing window...");
		initSDLOrThrow();

		if (!SDL_CreateWindowAndRenderer(
			title,
			m_windowWidth,
			m_windowHeight,
			flags,
			&m_window,
			&m_renderer
		))
		{
			SDL_Quit();
			throw std::runtime_error("Failed to init window or renderer");
		}
		SDL_Log("Initialization successful");
	}

	RenderContext::RenderContext(const ContextInit& init)
		: RenderContext::RenderContext(init.title, init.width, init.height, init.scaleFactor, init.flags)
	{}

	RenderContext::~RenderContext() noexcept
	{
		SDL_Log("Cleaning window...");

		if (m_renderer) SDL_DestroyRenderer(m_renderer);
		if (m_window) SDL_DestroyWindow(m_window);

		SDL_Quit();
	}

	int RenderContext::width() const noexcept
	{
		return m_windowWidth;
	}

	int RenderContext::height() const noexcept
	{
		return m_windowHeight;
	}

	SDL_Window* RenderContext::window() const noexcept
	{
		return m_window;
	}

	SDL_Renderer* RenderContext::renderer() const noexcept
	{
		return m_renderer;
	}
}