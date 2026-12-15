#include <stdio.h>
#include "func.h"
#include <stdlib.h>
#include <time.h>

int main(void)
{
	srand((unsigned int)time(NULL)); //RNG 시드값 설정

	debug = OFF; // ON / OFF
	int i, j;
	int sign = PLAYING;
	int replay = 0;

	if (debug == ON) {
		printf("----DEBUG MODE ENABLED----\n");
	}

	do {
		difficulty = select_difficulty();
		size = start_game(difficulty);
		sign = PLAYING;


		int mines_total = total_mines(difficulty);

		init_board(size);
		place_mines(size, size, mines_total);

		for (i = 0; i < size; i++)
		{
			for (j = 0; j < size; j++)
			{
				board[i][j].mine_count = count_mines(i, j);
				//printf("%d ", board[i][j].mine_count); //디버깅 
			}
		}
		printf("\n");
		/*
		printf("----------디버그----------\n");
		printf("난이도: %d, 맵 크기: %d\n", difficulty, size);
		printf("총 지뢰 개수: %d\n", mines_total);
		printf("--------------------------\n");
		//test_print(size, board);
		test(size, board);
		return -32767;*/

		/*printf("\n");
		sign = LOSE;
		reveal_all_mines(board, sign, size);
		sign = PLAYING;
		printf("\n"); //디버깅 */
		
		print_board(size, board); // 맵 출력
		printf("\n");


		struct player_input input;
		
		while (sign == PLAYING)
		{
			input = get_player_input(size);
			printf("\n");

			if (input.action == 1)
			{
				if (board[input.row][input.col].flagged == 1)
				{
					printf("깃발을 먼저 해제하시오.\n");
					continue;
				}
				reveal_cell(board,input.row, input.col);
			}
			else if (input.action == 2)
			{
				toggle_flag(board, input.row, input.col);
			}
			sign = check_game_status(input, board, size);
			if (sign == LOSE) {
				continue;
			}
			print_board(size, board);
			printf("\n");
		}

		
		reveal_all_mines(board, sign, size);

		replay = ask_restart();
		if (replay == EXIT)
			return 0;
	} while (replay == RESTART);


	return 0;
}




