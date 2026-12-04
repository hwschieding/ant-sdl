#ifndef RENDER_CONTEXT_H
#define RENDER_CONTEXT_H

#include <SDL3/SDL.h>

namespace Context {
	struct ContextInit {
		int width{};
		int height{};
		int scaleFactor{ 1 };
		const char* title{};
		SDL_WindowFlags flags{ NULL };
	};

	class RenderContext {
	public:
		explicit RenderContext() = delete;
		explicit RenderContext(const RenderContext&) = delete;
		RenderContext& operator=(const RenderContext&) = delete;

		explicit RenderContext(
			const char* title,
			int width,
			int height,
			int scaleFactor,
			SDL_WindowFlags flags
		);

		explicit RenderContext(const ContextInit& init);

		~RenderContext() noexcept;

		int width() const noexcept;
		int height() const noexcept;

		SDL_Window* window() const noexcept;
		SDL_Renderer* renderer() const noexcept;
	private:
		int m_windowWidth{};
		int m_windowHeight{};
		SDL_Window* m_window{ nullptr };
		SDL_Renderer* m_renderer{ nullptr };
	};
}

#endif