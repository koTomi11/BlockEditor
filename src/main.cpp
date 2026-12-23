
#include <iostream>
#include <Render.h>
#include <Window.h>
#include <GuiContext.h>

#include "editor/Editor.h"
#include "MapGenerator.h"


const int GRID_COUNT = 64;
const float SCREEN_SIZE = 700.0f;
const float CELL_SIZE = SCREEN_SIZE / GRID_COUNT; // 10.9375f

int main() {
	
	Window w;
	w.propWindowSize(900, 700);
	w.openWindow();


	Render render;
	render.initalize(900, 700);



	int font = render.loadFont("fonts/Montserrat-VariableFont_wght.ttf",12);
	render.setFont(font);
	
	BlockMap map;
	
	for (int i = 0; i < 40; i++)
	{
		map.addToBitmap(0, i, 0, BlockId{ 1,2 });
	}

	for (int i = 0; i < 40; i++)
	{
		map.addToBitmap(i, 0, 0, BlockId{ 1,2 });
	}

	MapGenerator generator;
	MapBuilder m =  generator.generate(&map);
	m.save("out.map");

	
	
	while (!w.isClose()) {
		
		w.poolEvents();
		


		for (int i = 0; i <= GRID_COUNT; ++i)
		{
			// Kiszámoljuk az aktuális vonal pontos helyét, és egész pixelre kerekítjük
			int pos = static_cast<int>(i * CELL_SIZE + 0.5f);

			// Függőleges vonal (X változik, Y megy 0-tól 700-ig)
			render.drawLine(pos, 0, pos, 700);

			// Vízszintes vonal (X megy 0-tól 700-ig, Y változik)
			render.drawLine(0, pos, 700, pos);
		}
		

		render.endFrame();
		w.swapBuffers();

	}

	//glfwTerminate();

	//editor.save("out.map");

	return 0;
}