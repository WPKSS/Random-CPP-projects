#define _USE_MATH_DEFINES
#include<math.h>
#include<stdio.h>
#include<string.h>
#include<stdlib.h>

extern "C" {
#include"./SDL2-2.0.10/include/SDL.h"
#include"./SDL2-2.0.10/include/SDL_main.h"
}

#define SCREEN_WIDTH	640
#define SCREEN_HEIGHT	480

struct Car {
	SDL_Surface* image;
	double speed = 0;
	int pixelEnd, pixelBegin, type, positionX, positionY, hasPowerUp = 0, lives = 1, bulletsAmount = 10000;;
};
struct Bullet {
	int positionX, positionY = ((SCREEN_HEIGHT / 19) * 12) - 40, positionBegin = ((SCREEN_HEIGHT / 19) * 12) - 50, type = 0;
	bool doesExist = false;
	SDL_Surface* image = SDL_LoadBMP("./bullet.bmp");
};
struct PowerUp {
	SDL_Surface* image;
	int positionX, positionY, type, created = 0;
};

void DrawString(SDL_Surface *screen, int x, int y, const char *text,
                SDL_Surface *charset) {
	int px, py, c;
	SDL_Rect s, d;
	s.w = 8;
	s.h = 8;
	d.w = 8;
	d.h = 8;
	while(*text) {
		c = *text & 255;
		px = (c % 16) * 8;
		py = (c / 16) * 8;
		s.x = px;
		s.y = py;
		d.x = x;
		d.y = y;
		SDL_BlitSurface(charset, &s, screen, &d);
		x += 8;
		text++;
		};
	};

void DrawSurface(SDL_Surface *screen, SDL_Surface *sprite, int x, int y) {
	SDL_Rect dest;
	dest.x = x - sprite->w / 2;
	dest.y = y - sprite->h / 2;
	dest.w = sprite->w;
	dest.h = sprite->h;
	SDL_BlitSurface(sprite, NULL, screen, &dest);
	};

void DrawPixel(SDL_Surface *surface, int x, int y, Uint32 color) {
	int bpp = surface->format->BytesPerPixel;
	Uint8 *p = (Uint8 *)surface->pixels + y * surface->pitch + x * bpp;
	*(Uint32 *)p = color;
	};

void DrawLine(SDL_Surface *screen, int x, int y, int l, int dx, int dy, Uint32 color) {
	for(int i = 0; i < l; i++) {
		DrawPixel(screen, x, y, color);
		x += dx;
		y += dy;
		};
	};

void DrawRectangle(SDL_Surface *screen, int x, int y, int l, int k,
                   Uint32 outlineColor, Uint32 fillColor) {
	int i;
	DrawLine(screen, x, y, k, 0, 1, outlineColor);
	DrawLine(screen, x + l - 1, y, k, 0, 1, outlineColor);
	DrawLine(screen, x, y, l, 1, 0, outlineColor);
	DrawLine(screen, x, y + k - 1, l, 1, 0, outlineColor);
	for(i = y + 1; i < y + k - 1; i++)
		DrawLine(screen, x + 1, i, l - 2, 1, 0, fillColor);
	};

void clearSDL(SDL_Surface* screen, SDL_Surface* charset, SDL_Texture* scrtex, SDL_Window* window, SDL_Renderer* renderer)
{
	SDL_FreeSurface(charset);
	SDL_FreeSurface(screen);
	SDL_DestroyTexture(scrtex);
	SDL_DestroyWindow(window);
	SDL_DestroyRenderer(renderer);
}

void nameAndElements(SDL_Surface* screen, SDL_Surface* charset)
{
	char text[100];
	int czerwony = SDL_MapRGB(screen->format, 0xFF, 0x00, 0x00);
	int niebieski = SDL_MapRGB(screen->format, 0x11, 0x11, 0xCC);
	sprintf(text, "Mateusz Gwiazdzinski, 189042");
	DrawRectangle(screen, 1, 1, strlen(text)*8, 8, czerwony, niebieski);
	DrawString(screen, 1, 1, text, charset);
	sprintf(text, "a,b,c,d,e,f,g1,i,k,m,n");
	DrawRectangle(screen, (screen->w) - 13 - strlen(text) * 8, screen->h-11, 5 + strlen(text) * 8, 10, czerwony, niebieski);
	DrawString(screen, (screen->w) - 10 - strlen(text) * 8, screen->h - 10, text, charset);
}

void timeScore(SDL_Surface* screen, SDL_Surface* charset, Car& yourCar, double gameTime, int score, int& lastScore)
{
	char text[100];
	int czerwony = SDL_MapRGB(screen->format, 0xFF, 0x00, 0x00);
	int niebieski = SDL_MapRGB(screen->format, 0x11, 0x11, 0xCC);
	sprintf(text, "Score: %i", score);
	DrawRectangle(screen, 1, 10, strlen(text)* 8 + 5, 10, czerwony, niebieski);
	DrawString(screen, 1, 10, text, charset);
	sprintf(text, "Time: %.1lf s", gameTime);
	DrawRectangle(screen, screen->w - strlen(text)*8 - 3, 1, strlen(text) * 8 + 5, 10, czerwony, niebieski);
	DrawString(screen, screen->w - strlen(text)*8 - 3, 1, text, charset);
	if (gameTime < 30.0)
	{
		yourCar.lives = 300;
		sprintf(text, "Lives: inf");
		DrawRectangle(screen, 1, 23, strlen(text) * 8 + 5, 10, czerwony, niebieski);
		DrawString(screen, 1, 23, text, charset);
	}
	else
	{
		if (yourCar.lives > 200)
		{
			yourCar.lives = 1;
			lastScore = score;
		}
		sprintf(text, "Lives: %i", yourCar.lives);
		DrawRectangle(screen, 1, 23, strlen(text) * 8 + 5, 10, czerwony, niebieski);
		DrawString(screen, 1, 23, text, charset);
	}
	if (yourCar.hasPowerUp == 0)
	{
		sprintf(text, "Ammo: inf");
		DrawRectangle(screen, 1, 36, strlen(text) * 8 + 5, 10, czerwony, niebieski);
		DrawString(screen, 1, 36, text, charset);
	}
	else
	{
		sprintf(text, "Ammo: %i", yourCar.bulletsAmount);
		DrawRectangle(screen, 1, 36, strlen(text) * 8 + 5, 10, czerwony, niebieski);
		DrawString(screen, 1, 36, text, charset);
	}
}

void drawBoard(SDL_Surface* screen, Car yourCar)
{
	static int add = 0;
	add += yourCar.speed;
	int green = SDL_MapRGB(screen->format, 0, 90, 0);
	int bush = SDL_MapRGB(screen->format, 0, 170, 0);
	int black = SDL_MapRGB(screen->format, 0, 0, 0);
	DrawRectangle(screen, 1, 1, screen->w / 6, screen->h - 1, green, green);
	DrawRectangle(screen, screen->w / 6, 1, (screen->w / 6)*5, screen->h - 1, black, black);
	DrawRectangle(screen, (screen->w / 6) * 5, 1, screen->w / 6, screen->h - 1, green, green);
	if (1 + add + screen->h / 2 + 10  < screen->h - 1)
	{
		DrawRectangle(screen, (screen->w / 12) * 11, 1 + add + screen->h / 2, 10, 10, bush, bush);
		DrawRectangle(screen, screen->w / 12, 1 + add + screen->h / 2, 10, 10, bush, bush);
	}
	else
	{
		add -= 2*add+ 1;
	}
	DrawSurface(screen, yourCar.image, screen->w / 2 + yourCar.positionX, (screen->h / 19)*12);
}

void drawBullets(Bullet bullets[], SDL_Surface* screen)
{
	for (int i = 0; i < 10; i++)
	{
		if (bullets[i].doesExist == true)
		{
			if (bullets[i].type == 0 || bullets[i].type == 1)
			{
				if (bullets[i].positionBegin - 5 < (screen->h / 19) * 8)
				{
					bullets[i].doesExist = false;
					bullets[i].positionY = ((screen->h / 19) * 12) - 40;
					bullets[i].positionBegin = ((screen->h / 19) * 12) - 50;
					continue;
				}
				else
				{
					bullets[i].positionY -= 5;
					bullets[i].positionBegin -= 5;
				}
			}
			else if (bullets[i].type == 2)
			{
				if (bullets[i].positionBegin - 5 < (screen->h / 19) * 3)
				{
					bullets[i].doesExist = false;
					bullets[i].positionY = ((screen->h / 19) * 12) - 40;
					bullets[i].positionBegin = ((screen->h / 19) * 12) - 50;
					continue;
				}
				else
				{
					bullets[i].positionY -= 5;
					bullets[i].positionBegin -= 5;
				}
			}
			DrawSurface(screen, bullets[i].image, bullets[i].positionX, bullets[i].positionY);
		}
	}
}

void drawPowerUp(SDL_Surface* screen, PowerUp& powerUp, Car& yourCar)
{
	if (powerUp.created == 1)
	{
		DrawSurface(screen, powerUp.image, powerUp.positionX, powerUp.positionY);
		if ((yourCar.positionX + screen->w/2 > powerUp.positionX - 30 && yourCar.positionX+screen->w/2 < powerUp.positionX + 30) && (yourCar.positionY < powerUp.positionY + 30 && yourCar.positionY > powerUp.positionY - 30))
		{
			yourCar.hasPowerUp = powerUp.type;
			if (powerUp.type == 1)
			{
				yourCar.bulletsAmount = 20;
			}
			else if (powerUp.type == 2)
			{
				yourCar.bulletsAmount = 10;
			}
			powerUp.created = 0;
		}
		else if (powerUp.positionY > screen->h - 20)
		{
			powerUp.created = 0;
		}
		powerUp.positionY += yourCar.speed;
	}
}

#ifdef __cplusplus
extern "C"
#endif
int main(int argc, char **argv) {
	int t1, t2, quit, frames, rc, lastNewGame, count, lastScore;
	double delta, deltaMs, worldTime, fpsTimer, fps, distance, etiSpeed, gameTime, score, pauseTime1, pauseTime2, deltaPause, bulletTime1, bulletTime2, powerUpTime1, powerUpTime2;
	const int fpsMax = 60;
	const int frameDelay = 1000 / fpsMax;
	SDL_Event event;
	SDL_Surface *screen, *charset;
	SDL_Surface *eti;
	SDL_Texture *scrtex;
	SDL_Window *window;
	SDL_Renderer *renderer;
	Car yourCar;
	Bullet bullets[10];
	PowerUp powerUp;
	yourCar.image = SDL_LoadBMP("./etiyellow.bmp"); yourCar.type = 0;
	if(SDL_Init(SDL_INIT_EVERYTHING) != 0) {
		printf("SDL_Init error: %s\n", SDL_GetError());
		return 1;
		}
	rc = SDL_CreateWindowAndRenderer(SCREEN_WIDTH, SCREEN_HEIGHT, 0,
	                                 &window, &renderer);
	if(rc != 0) {
		SDL_Quit();
		printf("SDL_CreateWindowAndRenderer error: %s\n", SDL_GetError());
		return 1;
		};
	
	SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
	SDL_RenderSetLogicalSize(renderer, SCREEN_WIDTH, SCREEN_HEIGHT);
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

	SDL_SetWindowTitle(window, "Projekt spy hunter");


	screen = SDL_CreateRGBSurface(0, SCREEN_WIDTH, SCREEN_HEIGHT, 32,
	                              0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);

	yourCar.positionX = 0; yourCar.positionY = (screen->h / 19) * 12;

	scrtex = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888,
	                           SDL_TEXTUREACCESS_STREAMING,
	                           SCREEN_WIDTH, SCREEN_HEIGHT);
	SDL_ShowCursor(SDL_DISABLE);

	charset = SDL_LoadBMP("./cs8x8.bmp");
	if(charset == NULL) {
		printf("SDL_LoadBMP(cs8x8.bmp) error: %s\n", SDL_GetError());
		clearSDL(screen, charset, scrtex, window, renderer);
		SDL_Quit();
		return 1;
		};
	SDL_SetColorKey(charset, true, 0x000000);

	eti = SDL_LoadBMP("./etiyellow.bmp");
	if(eti == NULL) {
		printf("SDL_LoadBMP(eti.bmp) error: %s\n", SDL_GetError());
		clearSDL(screen, charset, scrtex, window, renderer);
		SDL_Quit();
		return 1;
		};

	char text[128];
	int czarny = SDL_MapRGB(screen->format, 0x00, 0x00, 0x00);
	int zielony = SDL_MapRGB(screen->format, 0x00, 0xFF, 0x00);
	int czerwony = SDL_MapRGB(screen->format, 0xFF, 0x00, 0x00);
	int niebieski = SDL_MapRGB(screen->format, 0x11, 0x11, 0xCC);

	t1 = SDL_GetTicks();

	frames = 0;
	fpsTimer = 0;
	fps = 0;
	quit = 0;
	worldTime = 0;
	distance = 0;
	etiSpeed = 1;
	gameTime = 0;
	score = 0;
	lastNewGame = 0;
	pauseTime1 = 0;
	pauseTime2 = 0;
	deltaPause = 0;
	count = 0;
	bulletTime1 = 0;
	bulletTime2 = 0;
	lastScore = 0;
	powerUpTime1 = 0;
	powerUpTime2 = 0;
	int t1Score, t2Score;
	t1Score = SDL_GetTicks();
	while(!quit) {
		srand(SDL_GetTicks());
		drawBoard(screen, yourCar);
		t2 = SDL_GetTicks();
		t2Score = SDL_GetTicks();
		powerUpTime2 = SDL_GetTicks() - lastNewGame - deltaPause;
		int scoreMs = t2Score - t1Score;
		deltaMs = t2 - t1;
		t1 = t2;
		if (frameDelay > deltaMs)
		{
			SDL_Delay(deltaMs);
		}
		if (yourCar.lives == 0)
		{
			sprintf(text, "Game has concluded. q to quit, n for new game, k for scoreboard");
			DrawRectangle(screen, 1, screen->h / 3, screen->w-10, screen->h / 3, czerwony, niebieski);
			DrawString(screen, screen->w / 6, screen->h / 2, text, charset);
			SDL_UpdateTexture(scrtex, NULL, screen->pixels, screen->pitch);
			SDL_RenderCopy(renderer, scrtex, NULL, NULL);
			SDL_RenderPresent(renderer);
			do {
				if (SDL_PollEvent(&event))
				{
					if (event.type == SDL_KEYDOWN)
					{
						if (event.key.keysym.sym == SDLK_n)
						{
							score = 0;
							yourCar.positionX = 0; yourCar.speed = 0;
							lastNewGame = SDL_GetTicks();
							break;
						}
						else if (event.key.keysym.sym == SDLK_q)
						{
							quit = 1;
							break;
						}
					}
				}
			} while (1);
		}
		drawBullets(bullets, screen);
		nameAndElements(screen, charset);
		timeScore(screen, charset, yourCar, (SDL_GetTicks() - lastNewGame - deltaPause) / 1000.0, score, lastScore);
		if (powerUpTime2 - powerUpTime1 > 15000)
		{
			if (powerUp.created == 0)
			{
				int roll = rand() % 2 + 1;
				if (roll == 1)
				{
					powerUp.image = SDL_LoadBMP("./powerup1.bmp");
					powerUp.type = 1;
				}
				else
				{
					powerUp.image = SDL_LoadBMP("./powerup2.bmp");
					powerUp.type = 2;
				}
				powerUp.positionX = rand() % ((screen->w / 6) * 4) + screen->w / 6; powerUp.positionY = 2; powerUp.created = 1;
				powerUpTime1 = powerUpTime2;
			}
		}
		if (powerUp.created == 1)
		{
			drawPowerUp(screen, powerUp, yourCar);
		}
		SDL_UpdateTexture(scrtex, NULL, screen->pixels, screen->pitch);
		SDL_RenderCopy(renderer, scrtex, NULL, NULL);
		SDL_RenderPresent(renderer);
		if (scoreMs > (1500 / (yourCar.speed / 5)) && (yourCar.positionX + screen->w / 2 < (screen->w / 6) * 5 && screen->w / 2 + yourCar.positionX > (screen->w / 6)) && yourCar.speed > 0)
		{
			score += 50;
			t1Score = t2Score;
			if (score - lastScore >= 5000)
			{
				yourCar.lives++;
				lastScore = score;
			}
		}
		while(SDL_PollEvent(&event)) {
			switch(event.type) {
				case SDL_KEYDOWN:
					if(event.key.keysym.sym == SDLK_ESCAPE) quit = 1;
					else if (event.key.keysym.sym == SDLK_UP)
					{
						if (yourCar.speed < 30)
						{
							yourCar.speed += 5;
						}
					}
					else if (event.key.keysym.sym == SDLK_DOWN)
					{
						if (yourCar.speed > 0)
						{
							yourCar.speed -= 5;
						}
					}
					else if (event.key.keysym.sym == SDLK_LEFT)
					{
						if (yourCar.positionX - 35 + screen->w/2 > 0)
						{
							yourCar.positionX -= 15;
						}
					}
					else if (event.key.keysym.sym == SDLK_RIGHT)
					{
						if (yourCar.positionX + 35 + screen->w / 2 < screen->w)
						{
							yourCar.positionX += 15;
						}
					}
					else if (event.key.keysym.sym == SDLK_n)
					{
						score = 0; 
						yourCar.positionX = 0; yourCar.speed = 0;
						lastNewGame = SDL_GetTicks();
					}
					else if (event.key.keysym.sym == SDLK_p)
					{
						pauseTime1 = SDL_GetTicks();
						do {
							if (SDL_PollEvent(&event))
							{
								if (event.type == SDL_KEYDOWN)
								{
									if (event.key.keysym.sym == SDLK_p)
									{
										break;
									}
								}
							}
						} while (1);
						pauseTime2 = SDL_GetTicks();
						deltaPause += pauseTime2 - pauseTime1;
					}
   					else if (event.key.keysym.sym == SDLK_SPACE)
					{
						bulletTime2 = SDL_GetTicks();
						if (yourCar.hasPowerUp == 0)
						{
							if (bulletTime2 - bulletTime1 > 700)
							{
								if (bullets[count].doesExist == false)
								{
									bullets[count].doesExist = true; bullets[count].positionX = screen->w / 2 + yourCar.positionX; bullets[count].type = 0;
								}
								bulletTime1 = bulletTime2;
							}
						}
						else if (yourCar.hasPowerUp == 1)
						{
							if (bulletTime2 - bulletTime1 > 200)
							{
								if (bullets[count].doesExist == false)
								{
									bullets[count].doesExist = true; bullets[count].positionX = screen->w / 2 + yourCar.positionX; bullets[count].type = 1;
								}
								bulletTime1 = bulletTime2;
								yourCar.bulletsAmount--;
								if (yourCar.bulletsAmount == 0)
								{
									yourCar.hasPowerUp = 0;
									yourCar.bulletsAmount = 10000;
								}
							}
						}
						else if (yourCar.hasPowerUp == 2)
						{
							if (bulletTime2 - bulletTime1 > 700)
							{
								if (bullets[count].doesExist == false)
								{
									bullets[count].doesExist = true; bullets[count].positionX = screen->w / 2 + yourCar.positionX; bullets[count].type = 2;
								}
								bulletTime1 = bulletTime2;
								yourCar.bulletsAmount--;
								if (yourCar.bulletsAmount == 0)
								{
									yourCar.hasPowerUp = 0;
									yourCar.bulletsAmount = 10000;
								}
							}
						}
						if (count == 9)
						{
							count = 0;
						}
						else
						{
							count++;
						}
					}
					break;
				case SDL_KEYUP:
					break;
				case SDL_QUIT:
					quit = 1;
					break;
				};
			};
		};
	clearSDL(screen, charset, scrtex, window, renderer);
	SDL_Quit();
	return 0;
	};
