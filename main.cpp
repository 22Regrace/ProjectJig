#pragma once
#include <SDL.h>
#include <stdio.h>
#include "Game.h"

int main(int argc, char* args[]) {
	Game game = Game();
	game.Init("Wii Play Fishing", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 960, 540);

	while (game.GetIsRunning()) {
		game.Input();
		game.Update();
		game.Render();
	}
	
	return 0;
}