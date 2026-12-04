#ifndef ANT_GRID_H
#define ANT_GRID_H

#include "RenderContext.h"

#include <SDL3/SDL.h>

namespace Grid {
	// Streamable texture + pixel grid
	class AntGrid
	{
	public:
		explicit AntGrid() = delete;

		explicit AntGrid(const AntGrid&) = delete;
		AntGrid& operator=(const AntGrid&) = delete;

		explicit AntGrid(
			const Context::RenderContext& context,
			int width,
			int height
		);

		~AntGrid() noexcept;

		SDL_Texture* texture() const noexcept;
		Uint32* pixels() const noexcept;

		int width() const noexcept;
		int height() const noexcept;

		const Uint32& getPixel(int x, int y) const;
		const Uint32& getPixel(int idx) const;

		void setPixel(int x, int y, Uint32 value);
		void setPixel(int idx, Uint32 value);

		void flipPixel(int x, int y);
		void flipPixel(int idx);

		void updateTexture() const;

	private:
		SDL_Texture* m_texture{ nullptr };
		Uint32* m_pixels{ nullptr };
		int m_width{};
		int m_height{};
	private:
		void pixelBoundsCheck(int x, int y) const;
		void pixelBoundsCheck(int idx) const;
	};
}

#endif