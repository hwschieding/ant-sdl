#include "Canvas.h"

#include <SDL3/SDL.h>

#include <iostream>
#include <cstdint>
#include <unordered_map>

namespace Simulation
{
	ChunkCoord::ChunkCoord(int32_t x, int32_t y)
	{
		coords = (static_cast<int64_t>(x) << 32) | y;
	}

	ChunkCoord::ChunkCoord(const CanvasCoord& rawCoords)
		: ChunkCoord{
			rawCoords.x / static_cast<int32_t>(chunkWidth),
			rawCoords.y / static_cast<int32_t>(chunkWidth)
		}
	{}

	void mapTest()
	{
		std::unordered_map<int64_t, Chunk> test{};

		ChunkCoord testCoord{40, 32};

		test.try_emplace(testCoord.joinedCoords());
	}

	CanvasCoord CanvasCoord::operator%(const int32_t& other) const
	{
		auto xMod = x % other;
		auto yMod = y % other;

		return { CanvasCoord{
			.x = (xMod < 0) ? xMod + other : xMod,
			.y = (yMod < 0) ? yMod + other : yMod
		} };
	}

	Uint8* Chunk::getData() noexcept
	{
		return { data.data() };
	}

	const Uint8* Chunk::getData() const noexcept
	{
		return { data.data() };
	}

	Uint8 Canvas::getPoint(const CanvasCoord& coord) const
	{
		if (
			auto it{ chunks.find(ChunkCoord{ coord }.joinedCoords()) };
			it != chunks.end()
		)
		{
			auto relativeCoord{ coord % static_cast<int32_t>(chunkWidth) };
			auto idx{ (relativeCoord.y * chunkWidth) + relativeCoord.x };
			
			std::cout << "Chunk exists, returning value\n";

			return { it->second.getData()[idx] };
		}

		std::cout << "Chunk does not exist, returning 0\n";
		return { 0u };
	}

	Uint8* Canvas::getModifiablePoint(const CanvasCoord& coord)
	{
		auto relativeCoord{ coord % static_cast<int32_t>(chunkWidth) };
		auto idx{ (relativeCoord.y * chunkWidth) + relativeCoord.x };

		const auto chunkCoord{ ChunkCoord{ coord }.joinedCoords() };
		std::cout << coord.x << ',' << coord.y << '\n';
		std::cout << std::hex << chunkCoord << '\n';

		auto& chnk{ *(chunks.try_emplace(chunkCoord).first) };

		std::cout
			<< "Chunk "
			<< (chnk.first >> 32)
			<< ','
			<< (chnk.first & 0xFFFFFFFF)
			<< " (" << std::hex << chnk.first
			;
		std::cout << ") retrieved\n";

		return { &(chnk.second.getData()[idx]) };
	}

	void Canvas::setPoint(const CanvasCoord& coord, Uint8 value)
	{
		const auto chunkCoord{ ChunkCoord{ coord }.joinedCoords() };

		if (
			auto it{ chunks.find(chunkCoord) };
			it != chunks.end()
		)
		{
			auto relativeCoord{ coord % static_cast<int32_t>(chunkWidth) };
			auto idx{ (relativeCoord.y * chunkWidth) + relativeCoord.x };

			it->second.getData()[idx] = value;
		}

		// Generate chunk if doesn't exist
		chunks.try_emplace(chunkCoord);
	}
}