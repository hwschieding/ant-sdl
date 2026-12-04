#include "AntGrid.h"
#include "RenderContext.h"
#include "ColorConstants.h"

#include <SDL3/SDL.h>
#include <stdexcept>
#include <cstring>

namespace Grid
{
	AntGrid::AntGrid(
		const Context::RenderContext& context,
		int width,
		int height
	)
		: m_width{ width }
		, m_height{ height }
	{
		m_texture = SDL_CreateTexture(
			context.renderer(),
			SDL_PIXELFORMAT_RGBA8888,
			SDL_TEXTUREACCESS_STREAMING,
			m_width,
			m_height
		);

		if (!m_texture)
		{
			throw std::runtime_error(SDL_GetError());
		}

		SDL_SetTextureScaleMode(m_texture, SDL_SCALEMODE_NEAREST);

		size_t gridSize{ static_cast<size_t>(m_width) * m_height };

		m_pixels = static_cast<Uint32*>(
			SDL_malloc(gridSize * sizeof(Uint32))
		);

		if (!m_pixels)
		{
			SDL_DestroyTexture(m_texture);
			throw std::runtime_error("Failed to allocate pixel information");
		}

		for (size_t i = 0; i < gridSize; ++i)
		{
			m_pixels[i] = colorWhite;
		}

		updateTexture();
	}

	AntGrid::~AntGrid() noexcept
	{
		SDL_Log("Cleaning grid data...");
		if (m_texture) SDL_DestroyTexture(m_texture);
		if (m_pixels) SDL_free(m_pixels);
	}

	SDL_Texture* AntGrid::texture() const noexcept
	{
		return m_texture;
	}

	Uint32* AntGrid::pixels() const noexcept
	{
		return m_pixels;
	}

	int AntGrid::width() const noexcept
	{
		return m_width;
	}

	int AntGrid::height() const noexcept
	{
		return m_height;
	}

	void checkForOutOfBounds(bool check)
	{
		if (!check)
		{
			throw std::out_of_range("Requested pixel is out of bounds");
		}
	}

	void AntGrid::pixelBoundsCheck(int x, int y) const
	{
		checkForOutOfBounds((x < m_width && y < m_height) && (x >= 0 && y >= 0));
	}

	void AntGrid::pixelBoundsCheck(int idx) const
	{
		checkForOutOfBounds(idx < m_width * m_height && idx >= 0);
	}

	const Uint32& AntGrid::getPixel(int x, int y) const
	{
		pixelBoundsCheck(x, y);

		const int idx{ (y * m_width) + x };

		return m_pixels[idx];
	}

	const Uint32& AntGrid::getPixel(int idx) const
	{
		pixelBoundsCheck(idx);

		return m_pixels[idx];
	}

	void AntGrid::setPixel(int x, int y, Uint32 value)
	{
		pixelBoundsCheck(x, y);

		const int idx{ (y * m_width) + x };

		m_pixels[idx] = value;
	}

	void AntGrid::setPixel(int idx, Uint32 value)
	{
		pixelBoundsCheck(idx);

		m_pixels[idx] = value;
	}

	void AntGrid::flipPixel(int x, int y)
	{
		pixelBoundsCheck(x, y);

		const int idx{ (y * m_width) + x };

		if (m_pixels[idx] == colorWhite)
		{
			m_pixels[idx] = colorBlack;
		}
		else
		{
			m_pixels[idx] = colorWhite;
		}
	}

	void AntGrid::updateTexture() const
	{
		//SDL_UpdateTexture(m_texture, NULL, m_pixels, )
		void* raw_pixels{ nullptr };
		int pitch{ 0 };

		if (SDL_LockTexture(m_texture, NULL, &raw_pixels, &pitch))
		{
			auto* dst{ static_cast<Uint8*>(raw_pixels) };
			const size_t row_bytes{ static_cast<size_t>(m_width) * sizeof(Uint32) };

			if (pitch == static_cast<int>(row_bytes))
			{
				std::memcpy(dst, m_pixels, row_bytes * static_cast<size_t>(m_height));
			}
			else
			{
				for (int y{ 0 }; y < m_height; ++y)
				{
					std::memcpy(dst + (y * pitch), m_pixels + (y * m_width), row_bytes);
				}
			}

			SDL_UnlockTexture(m_texture);
		}
	}
}