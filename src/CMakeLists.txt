find_package(SDL3 REQUIRED CONFIG)

file(GLOB_RECURSE PROJECT_HEADERS CONFIGURE_DEPENDS "include/*.h")

add_executable(ant-sdl)
target_sources(ant-sdl
	PRIVATE
		"main.cpp"
		"RenderContext.cpp"
		"AntGrid.cpp"
		"Ant.cpp"
		"Canvas.cpp"
	PRIVATE FILE_SET HEADERS
		BASE_DIRS "include"
		FILES
			${PROJECT_HEADERS}
)

target_link_libraries(ant-sdl PRIVATE
	SDL3::SDL3
)
