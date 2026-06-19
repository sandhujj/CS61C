
#include "game.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "snake_utils.h"

/* Helper function definitions */
static void set_board_at(game_t *game, unsigned int row, unsigned int col, char ch);
static bool is_tail(char c);
static bool is_head(char c);
static bool is_snake(char c);
static char body_to_tail(char c);
static char head_to_body(char c);
static unsigned int get_next_row(unsigned int cur_row, char c);
static unsigned int get_next_col(unsigned int cur_col, char c);
static void find_head(game_t *game, unsigned int snum);
static char next_square(game_t *game, unsigned int snum);
static void update_tail(game_t *game, unsigned int snum);
static void update_head(game_t *game, unsigned int snum);

/* Task 1 */
game_t *create_default_game() {
    game_t *ggs = malloc(sizeof(game_t));
    if (ggs == NULL)
    {
        return NULL;
    }

    ggs->num_rows = 18;
    const unsigned int num_cols = 20;
    ggs->board = malloc(ggs->num_rows * sizeof(char *));
    if (ggs->board == NULL)
    {
        free(ggs);
        return NULL;
    }

    const char *r[] = {
        "####################\n",
        "#                  #\n",
        "# d>D    *         #\n",
        "#                  #\n",
        "#                  #\n",
        "#                  #\n",
        "#                  #\n",
        "#                  #\n",
        "#                  #\n",
        "#                  #\n",
        "#                  #\n",
        "#                  #\n",
        "#                  #\n",
        "#                  #\n",
        "#                  #\n",
        "#                  #\n",
        "#                  #\n",
        "####################\n",
    };

    for (unsigned int row = 0; row < ggs->num_rows; row++) {
        ggs->board[row] = malloc((num_cols + 2) * sizeof(char));
        if (ggs->board[row] == NULL) {
            for (unsigned int j = 0; j < row; j++) {
                free(ggs->board[j]);
        }
        free(ggs->board);
        free(ggs);
        return NULL;
        }
        strcpy(ggs->board[row], r[row]);
    }

    ggs->num_snakes = 1;
    ggs->snakes = malloc(sizeof(snake_t) * ggs->num_snakes);
    if (ggs->snakes == NULL) {
        for (unsigned int i = 0; i < ggs->num_rows; i++) {
            free(ggs->board[i]);
        }
        free(ggs->board);
        free(ggs);
        return NULL;
    }

    ggs->snakes[0].tail_row = 2;
    ggs->snakes[0].tail_col = 2;
    ggs->snakes[0].head_row = 2;
    ggs->snakes[0].head_col = 4;
    ggs->snakes[0].live = true;

    return ggs;


}

/* Task 2 */
void free_game(game_t *game) {

    if (game == NULL) {
        return;
    }

    if (game->board != NULL) {
        for (unsigned int row  = 0; row < game->num_rows; row++) {
            free (game->board[row]);
        }
        free(game->board);
    }
    free(game->snakes);
    free(game);

}

/* Task 3 */
void print_board(game_t *game, FILE *fp) {
    for (unsigned int row = 0; row < game->num_rows;  row++) {
        fprintf(fp, "%s", game->board[row]);
    }
}

/*
  Saves the current game into filename. Does not modify the game object.
  (already implemented for you).
*/
void save_board(game_t *game, char *filename) {
  FILE *f = fopen(filename, "w");
  print_board(game, f);
  fclose(f);
}

/* Task 4.1 */

/*
  Helper function to get a character from the board
  (already implemented for you).
*/
char get_board_at(game_t *game, unsigned int row, unsigned int col) { return game->board[row][col]; }

/*
  Helper function to set a character on the board
  (already implemented for you).
*/
static void set_board_at(game_t *game, unsigned int row, unsigned int col, char ch) {
  game->board[row][col] = ch;
}

/*
  Returns true if c is part of the snake's tail.
  The snake consists of these characters: "wasd"
  Returns false otherwise.
*/
static bool is_tail(char c) {
    return c == 'w' || c == 'a' || c == 's' || c == 'd';
}

/*
  Returns true if c is part of the snake's head.
  The snake consists of these characters: "WASDx"
  Returns false otherwise.
*/
static bool is_head(char c) {
    return c == 'W' || c == 'A' || c == 'S' || c == 'D' || c == 'x';
}

/*
  Returns true if c is part of the snake.
  The snake consists of these characters: "wasd^<v>WASDx"
*/
static bool is_snake(char c) {
    return is_tail(c) || c == '^' || c == '<' || c == 'v' || c == '>' ||is_head(c);
}

/*
  Converts a character in the snake's body ("^<v>")
  to the matching character representing the snake's
  tail ("wasd").
*/
static char body_to_tail(char c) {
  if (c == '^') return 'w'; 
  if (c== '<') return 'a';
  if (c=='v') return 's';
  if (c=='>') return 'd';
  return '?';
}

/*
  Converts a character in the snake's head ("WASD")
  to the matching character representing the snake's
  body ("^<v>").
*/
static char head_to_body(char c) {
  if (c=='W') return '^';
  if (c== 'A') return '<';
  if (c == 'S') return 'v';
  if (c == 'D') return '>';
  return '?';
}

/*
  Returns cur_row + 1 if c is 'v' or 's' or 'S'.
  Returns cur_row - 1 if c is '^' or 'w' or 'W'.
  Returns cur_row otherwise.
*/
static unsigned int get_next_row(unsigned int cur_row, char c) {
    if (c == 'v' || c == 's' || c == 'S') 
        return cur_row + 1;
    if (c== '^' || c == 'w' || c == 'W') return cur_row - 1;
    return cur_row;
}

/*
  Returns cur_col + 1 if c is '>' or 'd' or 'D'.
  Returns cur_col - 1 if c is '<' or 'a' or 'A'.
  Returns cur_col otherwise.
*/
static unsigned int get_next_col(unsigned int cur_col, char c) {
  if (c == '>' || c == 'd' || c == 'D')
      return cur_col + 1; 
  if (c == '<' || c == 'a' || c == 'A')
      return cur_col - 1; 
  return cur_col;
}

/*
  Task 4.2

  Helper function for update_game. Return the character in the cell the snake is moving into.

  This function should not modify anything.
*/
static char next_square(game_t *game, unsigned int snum) {
    snake_t * sneeek = &game->snakes[snum];
    char he = get_board_at(game, sneeek->head_row, sneeek->head_col);
    unsigned int nr = get_next_row(sneeek->head_row, he);
    unsigned int nc = get_next_col(sneeek->head_col, he); 
    return get_board_at(game,nr,nc);
}

/*
  Task 4.3

  Helper function for update_game. Update the head...

  ...on the board: add a character where the snake is moving

  ...in the snake struct: update the row and col of the head

  Note that this function ignores food, walls, and snake bodies when moving the head.
*/
static void update_head(game_t *game, unsigned int snum) {
    snake_t *sneeek = &game->snakes[snum];
    unsigned int hr = sneeek->head_row;
    unsigned int hc = sneeek->head_col;
    char oh = get_board_at(game,hr,hc);
    unsigned int nh = get_next_row(hr,oh);
    unsigned int nhc = get_next_col(hc,oh);
    set_board_at(game,hr,hc,head_to_body(oh));
    set_board_at(game,nh,nhc, oh);
    sneeek->head_row = nh;
    sneeek->head_col = nhc;
}

/*
  Task 4.4

  Helper function for update_game. Update the tail...

  ...on the board: blank out the current tail, and change the new
  tail from a body character (^<v>) into a tail character (wasd)

  ...in the snake struct: update the row and col of the tail
*/
static void update_tail(game_t *game, unsigned int snum) {
    snake_t *sneeek = &game->snakes[snum];
    unsigned int tr = sneeek->tail_row;
    unsigned int tc = sneeek->tail_col;
char tail_ch = get_board_at(game, tr, tc);
unsigned int ntr = get_next_row(tr,tail_ch);
unsigned int ntc = get_next_col(tc,tail_ch);
char ntb = get_board_at(game,ntr,ntc);
set_board_at(game,tr,tc,' ');
set_board_at(game,ntr,ntc,body_to_tail(ntb));
sneeek->tail_row=ntr;
sneeek->tail_col=ntc;
}

/* Task 4.5 */
void update_game(game_t *game, int (*add_food)(game_t *game)) {
    for (unsigned int ss = 0; ss <game->num_snakes; ss++) {
        snake_t * sneeek = &game->snakes[ss];
        if (!sneeek->live)
            continue;
        char nn = next_square(game,ss);
        if (nn == '#' || is_snake(nn)) {
            set_board_at(game,sneeek->head_row,sneeek->head_col,'x');
            sneeek->live = false;
            continue;
        }
        if (nn == '*') {
            update_head(game, ss);
            add_food(game);
            continue; 
        }
        update_head(game,ss);
        update_tail(game,ss);
    }

}

/* Task 5.1 */
char *read_line(FILE *fp) {
    char bb[128];
    if (fgets(bb, sizeof(bb),fp)==NULL){
        return NULL;
    }
    size_t len = 0;
    size_t cap = 0; 
    char *oo = NULL;

    while(1) {
        size_t cc = strlen(bb); 
        if (len + cc + 1 > cap) {
            size_t nc = (cap == 0) ? (len + cc + 1) : cap;
            while (nc < len + cc + 1) {
                nc *= 2;
            }
            char *tempp = realloc(oo,nc);
            if (tempp == NULL) {
                free(oo);
                return NULL;
            }
            oo = tempp; 
            cap = nc;
        }
        memcpy(oo + len, bb, cc);
        len += cc;
        oo[len] = '\0';
        if (len > 0 && oo[len-1] == '\n')
            break;
        if (fgets(bb,sizeof(bb),fp)==NULL)
            break;
    }
    char *sss = realloc(oo,len+1);
    return (sss==NULL) ? oo : sss;
}

/* Task 5.2 */
game_t *load_board(FILE *fp) {
    game_t *ggs = malloc(sizeof(game_t));
    ggs->num_rows=0;
    ggs->board=NULL;

    ggs->snakes=0;
    ggs->snakes = NULL;

    char *ll = NULL;
    while ((ll = read_line(fp)) != NULL) {
    char **nb = realloc(ggs->board,(ggs->num_rows+1)*sizeof(char*));
    if (nb == NULL) {
        free(ll);
        for (unsigned int row = 0; row < ggs->num_rows; row++) 
            free(ggs->board[row]);
        free(ggs->board);
        free(ggs);
        return NULL;
    }

    ggs->board=nb;
    ggs->board[ggs->num_rows] = ll;
    ggs->num_rows++;
    }
    if(ggs->num_rows==0){
        free(ggs);
        return NULL;
    }
    return ggs;

}

/*
  Task 6.1

  Helper function for initialize_snakes.
  Given a snake struct with the tail row and col filled in,
  trace through the board to find the head row and col, and
  fill in the head row and col in the struct.
*/
static void find_head(game_t *game, unsigned int snum) {
    snake_t *sneeek = &game->snakes[snum];
    unsigned int r = sneeek->tail_row;
    unsigned int c = sneeek->tail_col;
    char cc = get_board_at(game,r,c);

    while(!is_head(cc)){
        unsigned int nr = get_next_row(r,cc);
        unsigned int nc = get_next_col(c,cc);
        r=nr;
        c=nc;
        cc=get_board_at(game,r,c);
        sneeek->head_row=r;
        sneeek->head_col=c;
    }
}

/* Task 6.2 */
game_t *initialize_snakes(game_t *game) {
    unsigned int ct = 0;
    for (unsigned int row = 0; row < game->num_rows; row++) {
        for (unsigned int colum = 0; game->board[row][colum] != '\0' && game->board[row][colum]!= '\n'; colum++){
            if (is_tail(game->board[row][colum])) {
                ct++;
            }
        }
    }
    game->num_snakes = ct;
    if (ct==0) {
        game->snakes = NULL;
        return game;
    }

    game->snakes = malloc(ct * sizeof(snake_t));
    if (game->snakes == NULL) {
        return NULL;
    }

    unsigned int indexx = 0;
    for (unsigned int row = 0; row < game->num_rows; row++) {
        for (unsigned int colum = 0; game->board[row][colum] != '\0' && game->board[row][colum] != '\n'; colum++) {
        if (is_tail(game->board[row][colum])) {
            game->snakes[indexx].tail_row = row;
            game->snakes[indexx].tail_col = colum;
            game->snakes[indexx].live = true;
            indexx++;
        }
        }
    }
    for (unsigned int se = 0; se < game->num_snakes; se++)
        find_head(game,se);
    return game;
}
