#define EASY 1
#define NORMAL 2
#define HARD 3

#define PLAYING 0
#define WIN 1
#define LOSE -1

#define RESTART 1
#define EXIT 2

#define ON 1
#define OFF 0

int debug;

struct cell { 
	int mine;
	int mine_count;
	int opened;
	int flagged;
};

struct player_input { // (행, 열, 행동)
	int row;
	int col;
	int action;
};

struct cell board[17][17];
int size, difficulty;


//game.c
int select_difficulty(void);
int ask_restart(void);
int start_game(int difficulty);
int check_game_status(struct player_input input,struct cell board[17][17], int size);
void reveal_all_mines(struct cell board[17][17], int sign, int size);

//map.c
void init_board(int size);
void place_mines(int max_row, int max_col, int mines_total);
int total_mines(int difficulty);
int count_mines(int row, int col);
void print_board(int size, struct cell board[][17]);

//input.c
int validate_input(struct player_input input, int size);
struct player_input get_player_input(int size);
void toggle_flag(struct cell board[][17], int row, int col);

//algorithm.c
void reveal_cell(struct cell board[17][17], int row, int col);
void expand_reveal(struct cell board[17][17], int row, int col);




//coloring
void set_color(int text_color, int bg_color); 
/* 색상 참고: https://blog.naver.com/PostView.nhn?blogId=sharonichoya&logNo=220874370397 */

//testing
void test(int size, struct cell board[17][17]);
void test_print(int size, struct cell board[17][17]);