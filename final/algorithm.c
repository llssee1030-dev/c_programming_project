#include <stdio.h>
#include "func.h"

//extern struct cell board[17][17];
extern int difficulty;
extern int size;

void reveal_cell(struct cell board[][17], int row, int col)
{
	if (row < 0 || row >= size || col < 0 || col >= size) //∏  ¿Ã≈ª Ω∫≈µ
	{
		return;
	}
	if (board[row][col].opened == 1 || board[row][col].flagged == 1)
		return;

	if (board[row][col].mine == 1)
		return;

	board[row][col].mine_count = count_mines(row, col);
	board[row][col].opened = 1;

	if (board[row][col].mine_count == 0)
	{
		expand_reveal(board, row, col);
	}
}

void expand_reveal(struct cell board[17][17], int row, int col)
{
	int i, j;

	if (difficulty == EASY || difficulty == NORMAL)
	{
		for (i = row - 1; i <= row + 1; i++)
		{
			for (j = col - 1; j <= col + 1; j++)
			{
				if (i == row && j == col) // º±≈√«— ƒ≠ Ω∫≈µ
				{
					continue;
				}

				reveal_cell(board, i, j);
			}
		}
	}
	else if (difficulty == HARD)
	{
		reveal_cell(board, row - 1, col);
		reveal_cell(board, row + 1, col);
		reveal_cell(board, row, col - 1);
		reveal_cell(board, row, col + 1);

	}
}