#include <stdio.h>
#include "gui_func.h"

extern struct cell board[][17];
extern int size;
extern int difficulty;


void init_board(int size)
{
	int i, j;
	for (i = 0; i < size; i++)
	{
		for (j = 0; j < size; j++)
		{
			board[i][j].mine = 0;
			board[i][j].mine_count = 0;
			board[i][j].opened = 0;
			board[i][j].flagged = 0;
		}
	}
}

void place_mines(int max_row, int max_col, int mines_total)
{
	int x, y;
	int count = 0;

	while (count < mines_total)
	{
		x = rand() % max_row;
		y = rand() % max_col;

		if (board[x][y].mine == 0)
		{
			board[x][y].mine = 1;
			count++;
			
			if (debug == ON) {
				printf("지뢰 배치: [%d][%d], mine = %d\n", x, y, board[x][y].mine); // 디버깅 (답지)
			}
		}
	}
	if (debug == ON) {
		printf("지뢰 개수 확인: %d\n", count); // 디버깅
	}
}


int total_mines(int difficulty) // 난이도에 따라 맵의 지뢰 개수 반환
{
	if (difficulty == EASY)
	{
		return 10;
	}
	else if (difficulty == NORMAL)
	{
		return 36;
	}
	else if (difficulty == HARD)
	{
		return 47;
	}
	else
		return 0;
}

int count_mines(int row, int col) // 주변 8개 칸 탐색
{
	int i, j;
	int count = 0;

	for (i = row - 1; i <= row + 1; i++)
	{
		for (j = col - 1; j <= col + 1; j++)
		{
			if (i < 0 || i >= size || j < 0 || j >= size) // 맵 이탈 스킵
				continue;
			if (i == row && j == col) // 자기자신 스킵
				continue;
			if (board[i][j].mine == 1)
				count++;
		}
	}
	return count;
}


void print_board(int size, struct cell board[17][17]) {   //10/16/17 size 전달받아 출력, 실제 배열은 17x17 사용
	int i, j;

	printf("     ");
	for (j = 0; j < size; j++) { // 열 번호 출력
		printf("%-3d", j);
	}
	printf("\n");

	printf("     ");
	if (difficulty == EASY) {
		printf("----------------------------\n"); // 28
	}
	else if (difficulty == NORMAL) {
		printf("----------------------------------------------\n"); // 46
	}
	else if (difficulty == HARD) {
		printf("-------------------------------------------------\n"); // 49
	}

	for (i = 0; i < size; i++) {
		printf("%2d | ", i); // 행 번호 출력

		for (j = 0; j < size; j++) {
			if (board[i][j].flagged == 1) { // 깃발 O: F, 빨간색(Dark)
				set_color(4, 0);
				printf("F  ");
				set_color(7, 0);
			}
			else if (board[i][j].opened == 0) { // 미공개: #
				printf("#  ");
			}
			else if (board[i][j].mine == 1) { // 지뢰 O: X, 빨간색(Light)
				set_color(12, 0);
				printf("X  ");
				set_color(7, 0);
			}
			else {
				switch (board[i][j].mine_count) {
				case 0: // 0: 회색
					set_color(8, 0);
					break;
				case 1: // 1: 하늘색(Dark)
					set_color(3, 0);
					break;
				case 2: // 2: 연두(Dark)
					set_color(2, 0);
					break;
				case 3: // 3: 빨강(Dark)
					set_color(4, 0);
					break;
				case 4: // 4: 분홍(Dark)
					set_color(5, 0);
					break;
				default: // 5이상: 파랑(Light)
					set_color(9, 0);
				}
				printf("%d  ", board[i][j].mine_count);
				set_color(7, 0);
			}
		}
		printf("\n");
	}

	printf("     ");
	if (difficulty == EASY) {
		printf("----------------------------\n"); // 28
	}
	else if (difficulty == NORMAL) {
		printf("----------------------------------------------\n"); // 46
	}
	else if (difficulty == HARD) {
		printf("-------------------------------------------------\n"); // 49
	}
}





void test(int size, struct cell board[17][17])
{
	int i, j;
	for (i = 0; i < size; i++) {
		for (j = 0; j < size; j++) {
			board[i][j].opened = 1;
		}
	}
	print_board(size, board);
}

void test_print(int size, struct cell board[17][17])
{
	int i, j;
	printf("------지뢰 위치 확인------\n");
	for (i = 0; i < size; i++) {
		for (j = 0; j < size; j++) {
			printf("%d  ", board[i][j].mine);
		}
		printf("\n");
	}
	printf("--------------------------\n");
}