#include "backend.h"
/**
 * Allocates a memory of matrix.
 * @param row the row to create
 * @param column the column to create
 */
int **create_matrix(int row, int column) {
  int **matrix = (int **)calloc(row, sizeof(int *));
  if (!matrix) {
    perror("Failed to allocate matrix");
    exit(EXIT_FAILURE);
  }
  for (int i = 0; i < row; i++) {
    matrix[i] = (int *)calloc(column, sizeof(int));
    if (!matrix[i]) {
      perror("Failed to allocate row");
      exit(EXIT_FAILURE);
    }
  }
  return matrix;
}

/**
 * Frees a matrix that was allocated with create_matrix.
 * @param matrix the matrix to free
 * @param row the number of rows in the matrix
 */
void remove_matrix(int **matrix, int row) {
  if (!matrix) return;
  for (int i = 0; i < row; i++) {
    free(matrix[i]);
  }
  free(matrix);
}

/**
 * Creates a block based on the given block type.
 * @param block the block to create
 * @return 0 on success
 */
int create_block(Block_t *block) {
  block->type = block->next;
  block->size = (block->type == I) ? 4 : (block->type == O) ? 2 : 3;
  block->block = create_matrix(block->size, block->size);
  block->next = rand() % 7;
  return tetramino(block);
}

/**
 * Frees the memory allocated for a block's matrix and resets its attributes.
 *
 * This function deallocates the memory for the matrix within the block and
 * resets the block's type, position, and size to their default values.
 *
 * @param block Pointer to the block whose matrix is to be freed and attributes
 * reset.
 */

void remove_block(Block_t *block) {
  remove_matrix(block->block, block->size);
  block->type = 0;
  block->place.x = 0;
  block->place.y = 0;
  block->size = 0;
}
/**
 * Initializes a block's matrix based on its type.
 * @param block the block to initialize
 * @return 0 on success
 */

/**
 * Initializes a block's matrix based on its type.
 *
 * This function sets the cells of a block's matrix to 1 or 0 based on the
 * block's type, as follows:
 * - I: a horizontal line across the middle row
 * - O: a square in the top-left 2x2 submatrix
 * - T, R, L, Z, S: the respective tetramino shapes
 *
 * If the block's type is not one of the above, this function returns -1.
 * @param block the block to initialize
 * @return 0 on success, -1 on error
 */
int tetramino(Block_t *block) {
  switch (block->type) {
    case I:
      block->block[1][0] = block->block[1][1] = block->block[1][2] =
          block->block[1][3] = 1;
      break;
    case O:
      block->block[0][0] = block->block[0][1] = block->block[1][0] =
          block->block[1][1] = 1;
      break;
    case T:
      block->block[0][0] = block->block[0][1] = block->block[0][2] =
          block->block[1][1] = 1;
      break;
    case R:
      block->block[0][0] = block->block[1][0] = block->block[1][1] =
          block->block[1][2] = 1;
      break;
    case L:
      block->block[0][2] = block->block[1][0] = block->block[1][1] =
          block->block[1][2] = 1;
      break;
    case Z:
      block->block[0][0] = block->block[0][1] = block->block[1][1] =
          block->block[1][2] = 1;
      break;
    case S:
      block->block[1][0] = block->block[1][1] = block->block[0][1] =
          block->block[0][2] = 1;
      break;
    default:
      return -1;
  }
  return 0;
}

/**
 * Spawns a new block on the game field.
 *
 * This function creates a new block using the create_block() function,
 * removes any existing block from the game field by calling
 * remove_matrix(), and then sets the block's initial position to the
 * center of the game field.
 *
 * @param block Pointer to a Block_t structure representing the block
 * to spawn.
 *
 * @return 0 on success, -1 on error.
 */
int spawn(Block_t *block) {
  if (block->block) {
    remove_matrix(block->block, block->size);
  }
  if (create_block(block) != 0) {
    return -1;
  }
  block->place.x = WIDTH / 2 - block->size / 2;
  block->place.y = 1;
  return 0;
}

/**
 * Checks if the game is over.
 *
 * The game is over if there is at least one non-zero element in the second
 * row of the game field. If the game is over, this function updates the
 * high score if the current score is greater than the high score, and
 * saves it to a file.
 *
 * @param info Pointer to a GameInfo_t structure containing the game state.
 *
 * @return true if the game is over, false otherwise.
 */
bool is_over(GameInfo_t *info) {
  bool over = false;
  for (int j = 0; j < WIDTH; j++) {
    if (info->field[1][j] != 0) {
      if (info->score > info->high_score) {
        info->high_score = info->score;
      }
      FILE *fp = fopen(HIGH_SCORE_T, "w+");
      if (fp != NULL) {
        fprintf(fp, "%d", info->high_score);
        fclose(fp);
      }
      over = true;
    }
  }
  return over;
}

/**
 * Checks if the block can rotate without collision.
 *
 * This function attempts to rotate the given block by creating a temporary
 * matrix representing the rotated state of the block. It checks for potential
 * collisions with the game field boundaries or occupied cells in the field.
 * If the rotated block does not collide, the function returns true, allowing
 * the rotation to proceed. Otherwise, it returns false, indicating that
 * rotation is not possible without collision.
 *
 * @param info Pointer to the GameInfo_t structure containing the game state.
 * @param block Pointer to the Block_t structure representing the block to
 * check.
 *
 * @return true if the block can rotate without collision, false otherwise.
 */

bool can_rotate(GameInfo_t *info, Block_t *block) {
  bool rotate = true;
  int **tmp_block = create_matrix(block->size, block->size);
  for (int i = 0; i < block->size; i++) {
    for (int j = 0; j < block->size; j++) {
      tmp_block[j][block->size - 1 - i] = block->block[i][j];
    }
  }
  for (int i = 0; i < block->size; i++) {
    for (int j = 0; j < block->size; j++) {
      int new_x = block->place.x + j;
      int new_y = block->place.y - i + 1;
      if (tmp_block[i][j] && (new_x < 1 || new_x >= WIDTH)) {
        rotate = false;
      } else if (new_x > 1 && new_x <= WIDTH && new_y >= 1) {
        if (tmp_block[i][j] && info->field[new_y][new_x]) {
          rotate = false;
        } else if (tmp_block[i][j] && info->field[new_y + 1][new_x]) {
          rotate = false;
        }
      }
    }
  }
  remove_matrix(tmp_block, block->size);
  return rotate;
}

/**
 * Checks if the current block can move down without collision.
 *
 * This function iterates through the current block matrix and checks if
 * moving the block one position down would cause a collision with the
 * bottom boundary of the game field or any occupied cells in the field.
 *
 * @param info Pointer to the GameInfo_t structure containing the game state.
 * @param block Pointer to the Block_t structure representing the block to
 * check.
 *
 * @return true if the block can move down without collision, false otherwise.
 */

bool can_move_down(GameInfo_t *info, Block_t *block) {
  bool collision = true;
  for (int i = 0; i < block->size; i++) {
    for (int j = 0; j < block->size; j++) {
      if (block->block[i][j]) {
        int y = block->place.y + i + 1;
        int x = block->place.x + j;
        if (y >= HEIGHT || info->field[y][x]) collision = false;
      }
    }
  }
  return collision;
}

/**
 * Checks if the current block can move left without collision.
 *
 * This function iterates through the current block matrix and checks if
 * moving the block one position left would cause a collision with the
 * left boundary of the game field or any occupied cells in the field.
 *
 * @param info Pointer to the GameInfo_t structure containing the game state.
 * @param block Pointer to the Block_t structure representing the block to
 * check.
 *
 * @return true if the block can move left without collision, false otherwise.
 */
bool can_move_left(GameInfo_t *info, Block_t *block) {
  bool collision = true;
  for (int i = 0; i < block->size; i++) {
    for (int j = 0; j < block->size; j++) {
      if (block->block[i][j]) {
        int x = block->place.x + j - 1;
        if (x < 1 || info->field[block->place.y + i][x]) collision = false;
      }
    }
  }
  return collision;
}

/**
 * Checks if the current block can move right without collision.
 *
 * This function iterates through the current block matrix and checks if
 * moving the block one position to the right would cause a collision with
 * the right boundary of the game field or any occupied cells in the field.
 *
 * @param info Pointer to the GameInfo_t structure containing the game state.
 * @param block Pointer to the Block_t structure representing the block to
 * check.
 *
 * @return true if the block can move right without collision, false otherwise.
 */

bool can_move_right(GameInfo_t *info, Block_t *block) {
  bool collision = true;
  for (int i = 0; i < block->size; i++) {
    for (int j = 0; j < block->size; j++) {
      if (block->block[i][j]) {
        int x = block->place.x + j + 1;
        if (x > WIDTH - 1 || info->field[block->place.y + i][x])
          collision = false;
      }
    }
  }
  return collision;
}

/**
 * Adds the current block to the game field and updates the game state.
 *
 * This function modifies the game field by adding the current block to it,
 * and then updates the game state by calculating the new level and speed.
 * It also checks and removes any fully filled rows in the field.
 *
 * @param block Pointer to the Block_t structure representing the block to add.
 * @param info Pointer to the GameInfo_t structure containing the game state.
 */
void add_block_to_field(Block_t *block, GameInfo_t *info) {
  info->level = (int)(info->score / 600);
  if (info->level > 10) {
    info->level = 10;
  }
  info->speed -= info->level * 2;
  for (int i = 0; i < block->size; i++) {
    for (int j = 0; j < block->size; j++) {
      int x = j;
      int y = i;
      if (block->block[y][x] && x < WIDTH && y < HEIGHT) {
        info->field[block->place.y + y][block->place.x + x] = 1;
      }
    }
  }
  delete_row_count_combo(info);
}

/**
 * Deletes any fully filled rows in the game field and updates the game score.
 *
 * This function iterates through the game field row by row and checks if each
 * row is fully filled. If a row is fully filled, it is deleted and all the
 * rows above it are shifted down. The score is then updated based on the
 * number of fully filled rows that were deleted.
 *
 * @param info Pointer to the GameInfo_t structure containing the game state.
 */
void delete_row_count_combo(GameInfo_t *info) {
  int combo = 0;
  for (int i = 0; i < HEIGHT; i++) {
    int full = 1;
    for (int j = 1; j < WIDTH; j++) {
      if (!info->field[i][j]) {
        full = 0;
        break;
      }
    }
    if (full) {
      for (int k = i; k > 0; k--) {
        for (int j = 1; j < WIDTH; j++) {
          info->field[k][j] = info->field[k - 1][j];
        }
      }
      for (int j = 0; j < WIDTH; j++) {
        info->field[1][j] = 0;
      }
      combo++;
      switch (combo) {
        case 1:
          info->score += 100;
          break;
        case 2:
          info->score += 300 - 100;
          break;
        case 3:
          info->score += 700 - 300;
          break;
        case 4:
          info->score += 1500 - 700;
          break;
      }
    }
  }
}

/**
 * Moves the block down by one unit.
 *
 * This function checks if the block can move down without collision by
 * calling the can_move_down() function. If the block can move down,
 * it increments the block's y position by one. If the block cannot move
 * down, it adds the block to the game field and spawns a new block.
 *
 * @param block Pointer to the Block_t structure representing the block to move.
 * @param info Pointer to the GameInfo_t structure containing the game state.
 */
void move_down(Block_t *block, GameInfo_t *info) {
  if (can_move_down(info, block)) {
    block->place.y += 1;
  } else {
    add_block_to_field(block, info);
    spawn(block);
  }
}

/**
 * Moves the block left by one unit.
 *
 * This function checks if the block can move left without collision by
 * calling the can_move_left() function. If the block can move left,
 * it decrements the block's x position by one.
 *
 * @param block Pointer to the Block_t structure representing the block to move.
 * @param info Pointer to the GameInfo_t structure containing the game state.
 */
void move_left(Block_t *block, GameInfo_t *info) {
  if (can_move_left(info, block)) {
    block->place.x -= 1;
  }
}

/**
 * Moves the block right by one unit.
 *
 * This function checks if the block can move right without collision by
 * calling the can_move_right() function. If the block can move right,
 * it increments the block's x position by one.
 *
 * @param block Pointer to the Block_t structure representing the block to move.
 * @param info Pointer to the GameInfo_t structure containing the game state.
 */
void move_right(Block_t *block, GameInfo_t *info) {
  if (can_move_right(info, block)) {
    block->place.x += 1;
  }
}

/**
 * Rotates the block clockwise by one unit.
 *
 * This function checks if the block can rotate without collision by
 * calling the can_rotate() function. If the block can rotate, it creates
 * a temporary matrix and fills it with the rotated values of the block.
 * Then it replaces the block's matrix with the temporary matrix.
 *
 * @param block Pointer to the Block_t structure representing the block to
 * rotate.
 * @param info Pointer to the GameInfo_t structure containing the game state.
 */
void rotate_block(Block_t *block, GameInfo_t *info) {
  if (can_rotate(info, block)) {
    int **tmp_block = create_matrix(block->size, block->size);
    if (block->size == 4) {
      if (block->block[1][0]) {
        tmp_block[0][1] = 1;
        tmp_block[2][1] = 1;
        tmp_block[3][1] = 1;
        tmp_block[1][1] = 1;
      } else {
        tmp_block[1][1] = 1;
        tmp_block[1][0] = 1;
        tmp_block[1][2] = 1;
        tmp_block[1][3] = 1;
      }
    }
    if (block->size == 3) {
      for (int i = 0; i < block->size; i++) {
        for (int j = 0; j < block->size; j++) {
          tmp_block[j][block->size - 1 - i] = block->block[i][j];
        }
      }
    }
    if (block->size == 2) {
      remove_matrix(tmp_block, block->size);
    } else {
      remove_matrix(block->block, block->size);
      block->block = tmp_block;
    }
  }
}

/**
 * @brief Changes the state of the game according to the given user action.
 *
 * This function takes a pointer to a Block_t, a pointer to a GameInfo_t, and
 * a pointer to a UserAction_t as input. It changes the state of the game
 * according to the given user action. The possible actions are Start, Pause,
 * Terminate, Up, Down, Left, Right, and Action. If the given action is not
 * one of the above, the function does nothing.
 *
 * @param block Pointer to the Block_t structure representing the block to
 * update.
 * @param info Pointer to the GameInfo_t structure containing the game state.
 * @param action Pointer to the UserAction_t representing the action to take.
 *
 * @return true if the game is still running after the action was taken,
 * false otherwise.
 */
bool change_state(Block_t *block, GameInfo_t *info, UserAction_t *action) {
  bool is_running = true;
  switch (*action) {
    case Start:
      break;
    case Terminate:
      is_running = false;
      break;
    case Pause:
      info->pause = !info->pause;
      break;
    case Up:
      break;
    case Down:
      if (!info->pause) move_down(block, info);
      break;
    case Left:
      if (!info->pause) move_left(block, info);
      break;
    case Right:
      if (!info->pause) move_right(block, info);
      break;
    case Action:
      if (!info->pause) rotate_block(block, info);
      break;
  }
  return is_running;
}

/**
 * Initializes the game state and block.
 *
 * This function sets the game state to a new state, by setting the next block
 * to a random value and creating a new game field. It then spawns the block in
 * the new game field.
 *
 * @param info Pointer to the GameInfo_t structure containing the game state.
 * @param block Pointer to the Block_t structure representing the block to
 * spawn.
 *
 * @return void
 */
void start(GameInfo_t *info, Block_t *block) {
  block->next = rand() % 7;
  info->field = create_matrix(HEIGHT, WIDTH);
  spawn(block);
}

/**
 * Reads the high score from a file and updates the game information.
 *
 * This function attempts to open a file specified by the HIGH_SCORE_T macro
 * to read the high score. If the file does not exist, it creates the file
 * and initializes it with a score of 0. If successful, it reads the high score
 * from the file and updates the `high_score` field in the `GameInfo_t`
 * structure.
 *
 * @param info Pointer to the GameInfo_t structure where the high score will
 * be stored.
 */

void read_from_file(GameInfo_t *info) {
  int high_score = 0;
  FILE *file = fopen(HIGH_SCORE_T, "r+");
  if (file == NULL) {
    file = fopen(HIGH_SCORE_T, "w+");
    fprintf(file, "0");
    fclose(file);
    file = fopen(HIGH_SCORE_T, "r+");
  }
  if (fscanf(file, "%d", &high_score) != 1) {
    perror("Failed to read");
    fclose(file);
    exit(EXIT_FAILURE);
  }
  info->high_score = high_score;
}
