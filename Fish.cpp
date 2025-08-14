#include "Fish.h"
Fish::Fish(FISH_TYPE fishType) :
	mLocationSpriteSheet{355, 8, 158, 158},
	mFishLocationScreen{420, 305, 105, 55},
	mFishMoveCooldown(0),
	mFishDirectionCooldown(0),
	mFishMoveAngle(0),
	mFishLocationX(mFishLocationScreen.x),
	mFishLocationY(mFishLocationScreen.y),
	mFishMoveX(0),
	mFishMoveY(0)
{}

void Fish::RenderFish(SDL_Renderer* gameRenderer, SDL_Texture* spriteSheet) const {
	SDL_RenderCopyEx(gameRenderer, spriteSheet, &mLocationSpriteSheet, &mFishLocationScreen, mFishMoveAngle, NULL, SDL_FLIP_NONE);
}

void Fish::MoveFish(Uint32 gameClock) {
	if (CheckFishMoveCooldown(gameClock)) {
		SetFishMoveCooldown(gameClock);

		if (CheckFishDirectionCooldown(gameClock)) {
			SetFishDirectionCooldown(gameClock);
			mFishMoveAngle = static_cast<double> (GetRand(mFishMoveAngle-35, mFishMoveAngle+35));
			mFishMoveAngle = mFishMoveAngle % 360;
			std::cout << mFishMoveAngle << "\n";
		}
		CheckFishPondBoundry();
		mFishMoveX = (2 * cos(mFishMoveAngle / DEGREES_TO_RADIANS));
		mFishMoveY = (2 * sin(mFishMoveAngle / DEGREES_TO_RADIANS));

		mFishLocationX = mFishLocationX - mFishMoveX;
		mFishLocationY = mFishLocationY - mFishMoveY;

		mFishLocationScreen.y = static_cast<int> (mFishLocationY);
		mFishLocationScreen.x = static_cast<int> (mFishLocationX);
	}
}

void Fish::CheckFishPondBoundry() {
	//Top parabola modeled as -0.0008485x^2+0.8149x+133.4
	//Bottom parabola modeled as 0.0009201x^2 - 0.8695x + 259.7
	if (((SCREEN_HEIGHT - mFishLocationY) < (0.0009201 * pow(mFishLocationX, 2)) - (0.8695 * (mFishLocationX)) + 309.7) ||
		(((SCREEN_HEIGHT - mFishLocationY) > (-0.0008485 * pow(mFishLocationX, 2)) + (0.8149 * (mFishLocationX)) + 133.4)) ||
		(mFishLocationX <= 168) || (mFishLocationX >= 678)) {
		mFishMoveAngle = mFishMoveAngle + 180;
	}
}


int Fish::GetRand(int min, int max) {
	return rand() % (max - min + 1) + min;
}

void Fish::SetFishMoveCooldown(Uint32 gameClock) {
	mFishMoveCooldown = gameClock + FISH_MOVE_COOLDOWN;
}

bool Fish::CheckFishMoveCooldown(Uint32 gameClock) {
	return mFishMoveCooldown <= gameClock;
}

void Fish::SetFishDirectionCooldown(Uint32 gameClock) {
	mFishDirectionCooldown = gameClock + GetRand(100, 600);
}

bool Fish::CheckFishDirectionCooldown(Uint32 gameClock) {
	return mFishDirectionCooldown <= gameClock;
}