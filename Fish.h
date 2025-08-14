#pragma once
#include <stdio.h>
#include <iostream>
#include "SDL.h"
#include "SDL_image.h"
#include "SDL_render.h"
#include "math.h"

#define FISH_MOVE_COOLDOWN 10
#define FISH_DIRECTION_COOLDOWN 200
#define POND_TOP_BOUNDRY 175
#define POND_BOTTOM_BOUNDRY 400 //430
#define POND_LEFT_BOUNDRY 135
#define POND_RIGHT_BOUNDRY 725
#define DEGREES_TO_RADIANS 57.2957795
#define SCREEN_HEIGHT 540
#define SCREEN_WIDTH 960

enum FISH_TYPE {
	Touchy_Fish
};

enum FISH_DIRECTION {
	UP,
	DOWN,
	LEFT,
	RIGHT,
	NONE
};

class Fish {
public:
	Fish(FISH_TYPE fishType);

	void RenderFish(SDL_Renderer* gameRenderer, SDL_Texture* spriteSheet) const;

	void MoveFish(Uint32 gameClock);

	int GetRand(int min, int max);

	void CheckFishPondBoundry();

	void SetFishMoveCooldown(Uint32 gameClock);
	bool CheckFishMoveCooldown(Uint32 gameClock);

	void SetFishDirectionCooldown(Uint32 gameClock);
	bool CheckFishDirectionCooldown(Uint32 gameClock);

private:
SDL_Rect	mLocationSpriteSheet;
SDL_Rect	mFishLocationScreen;
int		mFishMoveAngle;
double		mFishMoveX;
double		mFishMoveY;
//The position of the fish as a double to keep track of partial pixels
double		mFishLocationX;
double		mFishLocationY;

Uint32 mFishMoveCooldown;
Uint32 mFishDirectionCooldown;
};