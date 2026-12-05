#ifndef CANVAS_H
#define CANVAS_H

#include <SDL3/SDL.h>

#include <iostream>
#include <cstdint>
#include <array>
#include <unordered_map>

namespace Simulation
{
	static inline constexpr size_t chunkWidth{ 128 };
	static inline constexpr size_t chunkSize{ chunkWidth * chunkWidth };

	struct CanvasCoord
	{
		int32_t x;
		int32_t y;

		CanvasCoord operator%(const int32_t& other) const;
	};

	class ChunkCoord
	{
	public:
		ChunkCoord() = delete;
		explicit ChunkCoord(int32_t x, int32_t y);
		explicit ChunkCoord(const CanvasCoord& rawCoords);

		bool operator==(const ChunkCoord&) const = default;

		int64_t joinedCoords() const { return coords; };
	private:
		int64_t coords;
	};

	class Chunk
	{
	public:
		Chunk()
			: data{}
		{
			std::cout << "Chunk constructor called\n";
		}

		Uint8* getData() noexcept;
		const Uint8* getData() const noexcept;
	private:
		std::array<Uint8, chunkSize> data{};
	};

	class Canvas
	{
	public:
		Canvas() = default;
		Uint8 getPoint(const CanvasCoord& coord) const;
		Uint8* getModifiablePoint(const CanvasCoord& coord);
		void setPoint(const CanvasCoord& coord, Uint8 value);
	private:
		std::unordered_map<int64_t, Chunk> chunks{};
	};
}

#endif