#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "gui_func.h"



int validate_input(struct player_input input, int size) { // 1 - 문제가 있는 입력값

	if (input.row < 0 || input.row >= size || input.col < 0 || input.col >= size) {   //행과 열 좌표 검사
		return 0;
	}
	else
	{
		
		return 1;
	}
}


 struct player_input get_player_input(int size) {   //int size <- start_game()에서 난이도에 따라 정한 맵 크기를 전달받음
	struct player_input input;
	int val_result = 0;
	int scan_result = 0;
	int ch = 0;

	do {
		printf("선택할 칸의 행과 열을 입력하시오(0부터 시작 / ↓,→): ");
		scan_result = scanf_s(" %d %d", &input.row, &input.col); // scan_result: 2 - 입력값 모두 정상 / 1 - 하나만 정상 / 0 - 숫자가 아님 / EOF - 입력 종료 및 실패
				if (scan_result == EOF)
				{
					printf("입력이 종료되었습니다.\n");
					return get_player_input(size);
				}

		if (scan_result != 2) // 입력값이 숫자인지 확인
		{
			printf("숫자를 입력해주세요.\n\n");

			while ((ch = getchar()) != '\n' && ch != EOF);

			continue;
		}

		val_result = validate_input(input, size);

		if (val_result == 0) {
			printf("좌표를 다시 입력해주세요.\n\n");

			while ((ch = getchar()) != '\n' && ch != EOF);
		}
	} while (val_result == 0);

	do {
		printf("행동을 선택하시오(1. 칸 공개, 2. 깃발 설치/제거): ");
		scan_result = scanf_s("%d", &input.action); // scan_result: 1 - 입력값 모두 정상/ 0 - 숫자가 아님 / EOF - 입력 종료 및 실패
				if (scan_result == EOF)
				{
					printf("입력이 종료되었습니다.\n");
					return get_player_input(size);
				}

		if (scan_result != 1)
		{
			printf("숫자를 입력해주세요.\n\n");

			while ((ch = getchar()) != '\n' && ch != EOF);

			continue;
		}

		if (input.action != 1 && input.action != 2) {   //행동 검사
			printf("1 혹은 2를 입력해주세요.\n\n");

			while ((ch = getchar()) != '\n' && ch != EOF);
		}
	} while (input.action != 1 && input.action != 2);

	return input;
} 

void toggle_flag(struct cell board[][17], int row, int col) {
	if (board[row][col].opened == 1) {
		return;
	}
	else if (board[row][col].flagged == 0) {
		board[row][col].flagged = 1;
	}
	else
		board[row][col].flagged = 0;
}

