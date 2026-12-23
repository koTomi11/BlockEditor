# CMakeList.txt : CMake project for W3Deditor, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.14)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

project(BlockEditor)

include(FetchContent)

FetchContent_Declare(
    RenderHW2D
    GIT_REPOSITORY https://github.com/koTomi11/RenderHW2D.git
    GIT_TAG        main
   
)
FetchContent_MakeAvailable(RenderHW2D)

FetchContent_Declare(
    Gui
    GIT_REPOSITORY https://github.com/koTomi11/gui.git
    GIT_TAG        main
   
)
FetchContent_MakeAvailable(Gui)

FetchContent_Declare(
    Interfaces
    GIT_REPOSITORY https://github.com/koTomi11/Interfaces.git
    GIT_TAG        main
   
)
FetchContent_MakeAvailable(Interfaces)

add_executable(BlockEditor src/main.cpp src/map_builder/MapBuilder.h src/map_builder/MapBuilder.cpp src/map_builder/MapUtil.h
	 src/BlockMap.h src/BlockMap.cpp src/MapGenerator.h src/MapGenerator.cpp
	

	
	src/editor/Editor.h
	src/editor/Editor.cpp
	
	)
	
	source_group(editor FILES 
	src/editor/Editor.h
	src/editor/Editor.cpp)
	
	source_group(map FILES
	src/map_builder/MapBuilder.h
	src/map_builder/MapBuilder.cpp
	src/map_builder/MapUtil.h)
	

target_link_libraries(BlockEditor PUBLIC RenderHW2D Gui Interfaces)

set_target_properties(BlockEditor PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
