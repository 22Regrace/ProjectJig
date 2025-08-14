#pragma once
#include <stdio.h>
#include <iostream>
#include "SDL.h"
#include "SDL_image.h"
#include "SDL_render.h"

#define CURSOR_OFFSET_X 100
#define CURSOR_OFFSET_Y 210

class Rod {
public:
	Rod();

	void RenderRod(SDL_Renderer* gameRenderer, SDL_Texture* spriteSheet) const;

	void MoveRod(int mCursorLocX, int mCursorLocY);

private:
	SDL_Rect mRodLocationSpriteSheet;
	SDL_Rect mRodLocationScreen;
};