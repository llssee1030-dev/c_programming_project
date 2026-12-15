#include<stdio.h>
#include "raylib.h"
#include "gui_func.h"
#include <time.h>
#include <stdlib.h>

int main(void)
{
	InitWindow(680, 710, "Minesweeper - Easy.ver");
	SetTargetFPS(60);

	int row, col;
	int sign = PLAYING;
	struct player_input input;

	//색 설정
	Color background = { 158, 158, 158, 255 };
	Color cell = { 189, 189, 189, 255 };
	Color light = { 255, 255, 255, 255 };
	Color shadow = { 122, 122, 122, 255 };
	Color mine_count = { 0,0,255,255 };
	Color text_color = { 25, 25, 30, 255 };
	Color easy_color = { 56, 138, 0, 255 };
	Color open_color = { 0, 18, 154, 255 };
	Color flag_color = { 171, 20, 26, 255 };
	Font font = LoadFontEx("PressStart2P-Regular.ttf", 24, NULL, 0);
	
	srand((unsigned int)time(NULL));

	difficulty = EASY;
	int mines_total = total_mines(difficulty);
	size = start_game(difficulty);

	int replay;

	do {
		replay = EXIT;
		sign = PLAYING;

		init_board(size);
		place_mines(size, size, mines_total);

		for (row = 0; row < size; row++)
		{
			for (col = 0; col < size; col++)
			{
				board[row][col].mine_count = count_mines(row, col);
			}
		}

		while (!WindowShouldClose())
		{
			int x = GetMouseX();
			int y = GetMouseY();

			if (sign == PLAYING && (x >= 100 && x < 580) && (y >= 140 && y < 620))
			{
				input.row = (y - 140) / 48;
				input.col = (x - 100) / 48;
				input.action = 0;

				if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && board[input.row][input.col].flagged == 0) //좌클릭: 칸 열기
				{
					input.action = 1;
				}
				else if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) //우클릭: 깃발 설치
				{
					input.action = 2;
				}

				if (input.action != 0)
				{
					if (input.action == 1)
					{
						reveal_cell(board, input.row, input.col);
					}
					else if (input.action == 2)
					{
						toggle_flag(board, input.row, input.col);
					}
					sign = check_game_status(input, board, size);
					if (sign == LOSE)
						reveal_all_mines(board, sign, size);
				}

			}

			BeginDrawing();
			ClearBackground(background);

			for (row = 0;row < 10;row++)
			{
				for (col = 0; col < 10;col++)
				{
					int x = 100 + col * 48;
					int y = 140 + row * 48;

					DrawRectangle(x, y, 48, 48, cell);

					if (board[row][col].opened == 0) //cell 색 설정
					{
						DrawRectangle(x, y, 48, 1, light);
						DrawRectangle(x + 1, y + 1, 47, 1, light);
						DrawRectangle(x + 2, y + 2, 46, 1, light);

						DrawRectangle(x, y, 1, 48, light);
						DrawRectangle(x + 1, y + 1, 1, 47, light);
						DrawRectangle(x + 2, y + 2, 1, 46, light);

						DrawRectangle(x + 2, y + 45, 46, 1, shadow);
						DrawRectangle(x + 1, y + 46, 47, 1, shadow);
						DrawRectangle(x, y + 47, 48, 1, shadow);

						DrawRectangle(x + 45, y + 2, 1, 46, shadow);
						DrawRectangle(x + 46, y + 1, 1, 47, shadow);
						DrawRectangle(x + 47, y, 1, 48, shadow);
					}
					else
					{
						DrawRectangle(x, y, 48, 1, shadow);
						DrawRectangle(x, y, 1, 48, shadow);

						if (board[row][col].mine == 1) //지뢰 설치
						{
							int i, j, mine_x, mine_y;

							static const char mine[13][14] = {
								"......B......",
								".B....B....B.",
								"..B.BBBBB.B..",
								"...BBBBBBB...",
								"..BBWWBBBBB..",
								"..BBWWBBBBB..",
								"BBBBBBBBBBBBB",
								"..BBBBBBBBB..",
								"..BBBBBBBBB..",
								"...BBBBBBB...",
								"..B.BBBBB.B..",
								".B....B....B.",
								"......B......",
							};

							for (i = 0;i < 13;i++)
							{
								for (j = 0;j < 13;j++)
								{
									mine_x = x + 5 + j * 3;
									mine_y = y + 5 + i * 3;

									if (mine[i][j] == 'B')
									{
										DrawRectangle(mine_x, mine_y, 3, 3, BLACK);
									}
									else if (mine[i][j] == 'W')
									{
										DrawRectangle(mine_x, mine_y, 3, 3, WHITE);
									}
								}
							}
						}
						else if (board[row][col].mine_count > 0) //지뢰 개수별 색
						{
							Color number;

							switch (board[row][col].mine_count)
							{
							case 0:
								number = (Color){ 77,77,77,255 };
								break;
							case 1:
								number = (Color){ 0,0,255,255 };
								break;
							case 2:
								number = (Color){ 0,123,0,255 };
								break;
							case 3:
								number = (Color){ 255,36,0,255 };
								break;
							case 4:
								number = (Color){ 161,11,126,255 };
								break;
							default:
								number = (Color){ 24,88,140,255 };
								break;
							}

							Vector2 number_coordinate; //주변 지뢰 수 표시
							number_coordinate.x = x + 12;
							number_coordinate.y = y + 12;

							DrawTextEx(font, TextFormat("%d", board[row][col].mine_count), number_coordinate, 24, 0, number);
						}
					}

					if (board[row][col].flagged == 1) //깃발 설치
					{
						static const char flag[16][16] = {
							"......RRRR.....",
							"...RRRRRRR.....",
							"...RRRRRRR.....",
							".RRRRRRRRR.....",
							".RRRRRRRRR.....",
							".RRRRRRRRR.....",
							"...RRRRRRR.....",
							"...RRRRRRR.....",
							"......RRRR.....",
							".......BBB.....",
							".......BBB.....",
							".......BBB.....",
							"...BBBBBBBBB...",
							"...BBBBBBBBB...",
							"BBBBBBBBBBBBBBB",
							"BBBBBBBBBBBBBBB"
						};
						Color flag_red = { 255,36,0,255 };

						int i, j, flag_x, flag_y;
						for (i = 0;i < 16;i++)
						{
							for (j = 0;j < 15;j++)
							{
								flag_x = x + 9 + j * 2;
								flag_y = y + 8 + i * 2;

								if (flag[i][j] == 'R')
								{
									DrawRectangle(flag_x, flag_y, 2, 2, flag_red);
								}
								else if (flag[i][j] == 'B')
								{
									DrawRectangle(flag_x, flag_y, 2, 2, BLACK);
								}
							}
						}
					}
				}
			}

			if (sign == PLAYING)
			{
				Vector2 mine_text = { 75, 47 };
				Vector2 mouse_click = { 70, 95 };

				//LEVEL: EASY  MINES: 10
				DrawTextEx(font, "LEVEL: ", mine_text, 24, 0, text_color);
				mine_text.x += MeasureTextEx(font, "LEVEL: ", 24, 0).x;

				DrawTextEx(font, "EASY", mine_text, 24, 0, easy_color);
				mine_text.x += MeasureTextEx(font, "EASY", 24, 0).x;

				DrawTextEx(font, TextFormat("  MINES: %d", mines_total), mine_text, 24, 0, text_color);

				//LEFT CLICK: OPEN   RIGHT CLICK: FLAG
				DrawTextEx(font, "LEFT CLICK: ", mouse_click, 15, 0, text_color);
				mouse_click.x += MeasureTextEx(font, "LEFT CLICK: ", 15, 0).x;

				DrawTextEx(font, "OPEN", mouse_click, 15, 0, open_color);
				mouse_click.x += MeasureTextEx(font, "OPEN", 15, 0).x;

				DrawTextEx(font, "   RIGHT CLICK: ", mouse_click, 15, 0, text_color);
				mouse_click.x += MeasureTextEx(font, "   RIGHT CLICK: ", 15, 0).x;

				DrawTextEx(font, "FLAG", mouse_click, 15, 0, flag_color);
			}
			else
			{
				if (sign == WIN)
				{
					DrawTextEx(font, "YOU WIN!", (Vector2) { 205, 60 }, 37, 0, DARKGREEN);
				}
				else
				{
					DrawTextEx(font, "GAME OVER", (Vector2) { 175, 60 }, 37, 0, RED);
				}

				Vector2 restart = { 196, 657 };
				DrawTextEx(font, "PRESS R TO RESTART", restart, 16, 0, BLACK);
			}

			EndDrawing();

			if (sign != PLAYING && IsKeyPressed(KEY_R))
			{
				replay = RESTART;
				break;
			}
		}
	} while (replay == RESTART);	
	UnloadFont(font);
	CloseWindow();
}