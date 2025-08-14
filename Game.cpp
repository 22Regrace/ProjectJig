#include "Game.h"

Game::Game() :
	mIsRunning(true),
	mBackgroundLocationSheet{0, 0, 1920, 1080},
	mBackgroundLocationScreen{0, 0, 960, 540}
{}

void Game::Init(const char* title, int xPos, int yPos, int width, int height) {
	//Initialize the SDL functions
	if (SDL_Init(SDL_INIT_EVERYTHING) == 0) {
		std::cout << "Initialization successful!" << std::endl;

		//Create the game's window and exit if that fails
		mWindow = SDL_CreateWindow(title, xPos, yPos, width, height, SDL_WINDOW_SHOWN);
		if (!mWindow) {
			std::cout << "Window creation failed." << std::endl;
			exit(1);
		}

		//Create that window's renderer and exit if that fails
		mRenderer = SDL_CreateRenderer(mWindow, -1, SDL_RENDERER_TARGETTEXTURE | SDL_RENDERER_ACCELERATED);
		if (!mRenderer) {
			std::cout << "Renderer creation failed." << std::endl;
			exit(1);
		}

		SDL_Surface* temporarySurface = IMG_Load(BACKGROUND_FILE_PATH);
		if (!temporarySurface) {
			std::cout << "Texture creation failed. Could Not Find Background Texture." << std::endl;
			exit(1);
		}
		mBackgroundTexture = SDL_CreateTextureFromSurface(mRenderer, temporarySurface);
		if (!mBackgroundTexture) {
			std::cout << "Texture creation failed. Could Create Texture From Surface." << std::endl;
			exit(1);
		}

		//Makes the sprite sheet
		temporarySurface = IMG_Load(SPRITE_SHEET_FILE_PATH);
		if (!temporarySurface) {
			std::cout << "Texture creation failed. Could Not Find Sprite Sheet Texture." << std::endl;
			exit(1);
		}
		mSpriteSheetTexture = SDL_CreateTextureFromSurface(mRenderer, temporarySurface);
		if (!mSpriteSheetTexture) {
			std::cout << "Texture creation failed. Could Create Texture From Surface." << std::endl;
			exit(1);
		}
	}
	srand(time(NULL));
	mCurrentFish = new Fish(Touchy_Fish);
	mCurrentTouchyFish = new Fish(Touchy_Fish);
	mRod = new Rod();
}

void Game::Input() {
	SDL_Event Event;
	while (SDL_PollEvent(&Event) != 0) {
		if (Event.type == SDL_MOUSEMOTION) {
			SDL_GetMouseState(&mCursorLocX, &mCursorLocY);
		}
	}
}

void Game::Update() {
	mGameClock = SDL_GetTicks();
	mCurrentFish->MoveFish(mGameClock);
	mCurrentTouchyFish->MoveFish(mGameClock);
	mRod->MoveRod(mCursorLocX, mCursorLocY);
}

void Game::Render() {
	SDL_RenderCopy(mRenderer, mBackgroundTexture, &mBackgroundLocationSheet, &mBackgroundLocationScreen);
	mCurrentFish->RenderFish(mRenderer, mSpriteSheetTexture);
	mCurrentTouchyFish->RenderFish(mRenderer, mSpriteSheetTexture);
	mRod->RenderRod(mRenderer, mSpriteSheetTexture);
	SDL_RenderPresent(mRenderer);
}

bool Game::GetIsRunning() {
	return mIsRunning;
}