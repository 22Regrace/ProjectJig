#pragma once
#include <stdio.h>
#include <iostream>
#include <unordered_map> 
#include "SDL.h"
#include "SDL_image.h"
#include "Fish.h"
#include "Rod.h"

#define BACKGROUND_FILE_PATH "Sprites/pond_background.png"
#define SPRITE_SHEET_FILE_PATH "Sprites/sprite_sheet.png"

class Game {
public:
	Game();

void Init(const char* title, int xPos, int yPos, int width, int height);
void Input();
void Update();
void Render();

bool GetIsRunning();

private:

bool mIsRunning;
SDL_Window* mWindow;
SDL_Renderer* mRenderer;
SDL_Texture* mBackgroundTexture;
SDL_Texture* mSpriteSheetTexture;
SDL_Rect mBackgroundLocationSheet;
SDL_Rect mBackgroundLocationScreen;
Fish* mCurrentFish;
Fish* mCurrentTouchyFish;
Rod* mRod;
Uint32 mGameClock;

std::vector<class Fish*> mAllFish;

int mCursorLocX;
int mCursorLocY;
};