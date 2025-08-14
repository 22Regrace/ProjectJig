#include "Rod.h"

Rod::Rod():
	mRodLocationSpriteSheet{1272, 24, 272, 520},
	mRodLocationScreen{500, 300, 136, 260}
{}

void Rod::MoveRod(int mCursorLocX, int mCursorLocY) {
	mRodLocationScreen.x = mCursorLocX - CURSOR_OFFSET_X;
	mRodLocationScreen.y = mCursorLocY - CURSOR_OFFSET_Y;
}

void Rod::RenderRod(SDL_Renderer* gameRenderer, SDL_Texture* spriteSheet) const {
	SDL_RenderCopy(gameRenderer, spriteSheet, &mRodLocationSpriteSheet, &mRodLocationScreen);
}