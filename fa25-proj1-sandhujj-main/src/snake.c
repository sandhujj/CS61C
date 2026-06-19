#include <stdio.h>
#include <string.h>

#include "snake_utils.h"
#include "game.h"

int main(int argc, char *argv[]) {
  bool io_stdin = false;
  char *in_filename = NULL;
  char *out_filename = NULL;
  game_t *game = NULL;

  // Parse arguments
  for (int i = 1; i < argc; i++) {
    if (strcmp(argv[i], "-i") == 0 && i < argc - 1) {
      if (io_stdin) {
        fprintf(stderr, "Usage: %s [-i filename | --stdin] [-o filename]\n", argv[0]);
        return 1;
      }
      in_filename = argv[i + 1];
      i++;
      continue;
    } else if (strcmp(argv[i], "--stdin") == 0) {
      if (in_filename != NULL) {
        fprintf(stderr, "Usage: %s [-i filename | --stdin] [-o filename]\n", argv[0]);
        return 1;
      }
      io_stdin = true;
      continue;
    }
    if (strcmp(argv[i], "-o") == 0 && i < argc - 1) {
      out_filename = argv[i + 1];
      i++;
      continue;
    }
    fprintf(stderr, "Usage: %s [-i filename | --stdin] [-o filename]\n", argv[0]);
    return 1;
  }

  // Do not modify anything above this line.

  /* Task 7 */

  // Read board from file, or create default board
  if (in_filename != NULL) {
      FILE *in_fp = fopen(in_filename, "r");
      if (in_fp == NULL) 
          return -1;
      game = load_board(in_fp);
      fclose(in_fp);
      if (game == NULL)
          return 1;
      game = initialize_snakes(game);
      if (game == NULL)
          return 1;
  } else if (io_stdin) {
      game = load_board(stdin);
      if (game == NULL)
          return 1;
      game = initialize_snakes(game);
      if (game == NULL)
          return 1;
  } else {
      game = create_default_game();
      if (game == NULL)
          return 1;
  }
    
  update_game(game, deterministic_food);
  if (out_filename != NULL) {
      FILE *out_fp = fopen(out_filename, "w");
      if (out_fp == NULL) {
          free_game(game);
          return 1;
      }
      print_board(game, out_fp);
      fclose(out_fp);
  } else {
      print_board(game, stdout);
  }
  free_game(game);
  return 0;
         

}
