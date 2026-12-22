#include <stdio.h>
#include <time.h>

#define TERMINAL_IMPLEMENTATION
#include "../terminal.h"

typedef struct {
  int x[4];
  int y[4];
  int color;
  int rot;
  int pos_x;
  int pos_y;
} Piece;

#define GRID_WIDTH 10
#define GRID_HEIGHT 20
#define MS * 1'000'000

const Piece pieces[] = {
  { // I
    .x = {-2, -1, 0, 1},
    .y = {0, 0, 0, 0},
    .color = 1,
    .rot = 0,
    .pos_x = 0,
    .pos_y = 0,
  },
  { // O
    .x = {0, 1, 0, 1},
    .y = {0, 0, -1, -1},
    .color = 2,
    .rot = 0,
    .pos_x = 0,
    .pos_y = 0,
  },
  { // T
    .x = {0, -1, 1, 0},
    .y = {0, 0, 0, -1},
    .color = 3,
    .rot = 0,
    .pos_x = 0,
    .pos_y = 0,
  },
  { // S
    .x = {0, -1, 1, 0},
    .y = {0, 0, -1, -1},
    .color = 4,
    .rot = 0,
    .pos_x = 0,
    .pos_y = 0,
  },
  { // Z
    .x = {0, 1, -1, 0},
    .y = {0, 0, -1, -1},
    .color = 5,
    .rot = 0,
    .pos_x = 0,
    .pos_y = 0,
  },
  { // J
    .x = {-1, 0, 1, -1},
    .y = {0, 0,  0, -1},
    .color = 6,
    .rot = 0,
    .pos_x = 0,
    .pos_y = 0,
  },
  { // L
    .x = {-1, 0, 1,  1},
    .y = {0, 0,  0, -1},
    .color = 7,
    .rot = 0,
    .pos_x = 0,
    .pos_y = 0,
  },
};

Color get_color(int color) {
  switch (color) {
    case 1:
      return (Color){0, 255, 255};
      break;
    case 2:
      return (Color){255, 255, 0};
      break;
    case 3:
      return (Color){255, 0, 255};
      break;
    case 4:
      return (Color){0, 255, 0};
      break;
    case 5:
      return (Color){255, 0, 0};
      break;
    case 6:
      return (Color){0, 0, 255};
      break;
    case 7:
      return (Color){255, 127, 0};
      break;
    default:
      return (Color){0, 0, 0};
      break;
  }
}

const size_t GRID_START_X = 0;
const size_t GRID_START_Y = 0;

void draw_scene(ScreenBuffer buf, int grid_cells[GRID_WIDTH * GRID_HEIGHT]) {
  
  for (size_t y = 0; y < GRID_HEIGHT; ++y) {
    for (size_t x = 0; x < GRID_WIDTH; ++x) {
      size_t final_x = GRID_START_X + x*2;
      size_t final_y = GRID_START_Y + y;
      
      Cell cell = (Cell){
        .foreground = {0, 0, 0},
        .background = get_color(grid_cells[y * GRID_WIDTH + x]),
        .c = ' '
      };
      
      set_cell(buf, final_x, final_y, cell);
      set_cell(buf, final_x + 1, final_y, cell);
    }
  }
}

void draw_piece(ScreenBuffer buf, Piece piece) {
  for (int i = 0; i < 4; ++i) {
    int x = GRID_START_X + (piece.pos_x + piece.x[i]) * 2;
    int y = GRID_START_Y + (piece.pos_y + piece.y[i]);
    
    if (x < 0 || y < 0) continue;
    
    Cell cell = (Cell){
      .foreground = {0, 0, 0},
      .background = get_color(piece.color),
      .c = ' '
    };
    
    set_cell(buf, x, y, cell);
    set_cell(buf, x + 1, y, cell);
  }
}

Piece rotate_counterclockwise(Piece piece) {
  if (piece.color == 2)
    return piece; // O
  
  Piece new_p = piece;
  
  for (int i = 0; i < 4; ++i) {
    new_p.x[i] = piece.y[i];
    new_p.y[i] = -piece.x[i];
  }
  
  new_p.rot = (new_p.rot + 3) % 4;
  return new_p;
}
Piece rotate_clockwise(Piece piece) {
  if (piece.color == 2)
    return piece; // O
  
  if (piece.color == 1) {
    for (int i = 0; i < 4; ++i) {
      piece.x[i] = piece.x[i]*2 + 1;
      piece.y[i] = piece.y[i]*2 - 1;
    }
  }
  
  Piece new_p = piece;
  
  for (int i = 0; i < 4; ++i) {
    new_p.x[i] = -piece.y[i];
    new_p.y[i] = piece.x[i];
  }
  
  if (new_p.color == 1) {
    for (int i = 0; i < 4; ++i) {
      new_p.x[i] = (new_p.x[i]-1)/2;
      new_p.y[i] = (new_p.y[i]+1)/2;
    }
  }
  
  new_p.rot = (new_p.rot + 1) % 4;
  return new_p;
}

bool in_collision(int grid_cells[GRID_WIDTH * GRID_HEIGHT], Piece piece) {
  for (int i = 0; i < 4; ++i) {
    int x = piece.pos_x + piece.x[i];
    int y = piece.pos_y + piece.y[i];
    
    if (x < 0 || y < 0 || x >= GRID_WIDTH || y >= GRID_HEIGHT) return true;
    
    if (grid_cells[y * GRID_WIDTH + x] != 0) return true;
  }
  
  return false;
}

int wall_kick[8][4][2] = {
  { {-1, 0}, {-1,+1}, { 0,-2}, {-1,-2} }, // 0->R
  { {+1, 0}, {+1,-1}, { 0,+2}, {+1,+2} }, // R->0
  { {+1, 0}, {+1,-1}, { 0,+2}, {+1,+2} }, // R->2
  { {-1, 0}, {-1,+1}, { 0,-2}, {-1,-2} }, // 2->R
  { {+1, 0}, {+1,+1}, { 0,-2}, {+1,-2} }, // 2->L
  { {-1, 0}, {-1,-1}, { 0,+2}, {-1,+2} }, // L->2
  { {-1, 0}, {-1,-1}, { 0,+2}, {-1,+2} }, // L->0
  { {+1, 0}, {+1,+1}, { 0,-2}, {+1,-2} }, // 0->L
};

int i_wall_kick[8][4][2] = {
  { {-2, 0}, {+1, 0}, {-2,-1}, {+1,+2} }, // 0->R
  { {+2, 0}, {-1, 0}, {+2,+1}, {-1,-2} }, // R->0
  { {-1, 0}, {+2, 0}, {-1,+2}, {+2,-1} }, // R->2
  { {+1, 0}, {-2, 0}, {+1,-2}, {-2,+1} }, // 2->R
  { {+2, 0}, {-1, 0}, {+2,+1}, {-1,-2} }, // 2->L
  { {-2, 0}, {+1, 0}, {-2,-1}, {+1,+2} }, // L->2
  { {+1, 0}, {-2, 0}, {+1,-2}, {-2,+1} }, // L->0
  { {-1, 0}, {+2, 0}, {-1,+2}, {+2,-1} }, // 0->L
};

Piece rotate(int grid_cells[GRID_WIDTH * GRID_HEIGHT], Piece orig_piece, bool clockwise) {
  Piece piece = clockwise ? rotate_clockwise(orig_piece) : rotate_counterclockwise(orig_piece);
  
  if (!in_collision(grid_cells, piece))
    return piece;
  
  int rot_case = clockwise ? orig_piece.rot * 2 : (orig_piece.rot * 2 + 7) % 8;
  
  for (int i = 0; i < 4; ++i) {
    const int *ori = piece.color == 1 ? i_wall_kick[rot_case][i] : wall_kick[rot_case][i];
    
    Piece test = piece;
    test.pos_x += ori[0];
    test.pos_y -= ori[1];
    
    if (!in_collision(grid_cells, test))
      return test;
  }
  
  return orig_piece;
}

void write_piece(int grid_cells[GRID_WIDTH * GRID_HEIGHT], Piece piece) {
  for (int i = 0; i < 4; ++i) {
    int x = piece.pos_x + piece.x[i];
    int y = piece.pos_y + piece.y[i];
    
    if (x < 0 || y < 0 || x >= GRID_WIDTH || y >= GRID_HEIGHT) continue;
    
    grid_cells[y * GRID_WIDTH + x] = piece.color;
  }
}

static int aux = 6;

Piece get_new_piece() {
  aux = (aux + 1) % 7;
  Piece piece = pieces[aux];
  piece.pos_x = 5;
  piece.pos_y = 5;
  
  return piece;
}

static int score = 0;

void attempt_clear(int grid_cells[GRID_WIDTH * GRID_HEIGHT]) {
  for (int row = 0; row < GRID_HEIGHT; ++row) {
    bool filled = true;
    for (int i = 0; i < GRID_WIDTH; ++i) {
      if (grid_cells[row * GRID_WIDTH + i] != 0)
        continue;
      
      filled = false;
      break;
    }
    
    if (!filled)
      continue;
    
    int num_elements_before = row * GRID_WIDTH;
    
    memmove(grid_cells + GRID_WIDTH, grid_cells, num_elements_before * sizeof(int));
  }
}

int main(void) {
  goto_alternate_buffer();
  hide_cursor();
    
  if (!assure_read_cin())
    return -1;
  disable_autorepeat();
  
  int grid_cells[GRID_WIDTH * GRID_HEIGHT] = {0};
  
  ScreenBuffer front = alloc_screen_buffer();
  ScreenBuffer back = alloc_screen_buffer();
  
  Piece curr_piece = get_new_piece();

  struct timespec last;
  clock_gettime(CLOCK_MONOTONIC, &last);
  long long time_since_last_update = 0;
  long long fall_delay = 2000 MS;
  
  KeyEventBuffer kevbuf = {0};
  while (true) {
    struct timespec curr;
    clock_gettime(CLOCK_MONOTONIC, &curr);
    
    long long sec = (curr.tv_sec - last.tv_sec);
    long long nsec = (curr.tv_nsec - last.tv_nsec);
    long long delta_ns = sec * 1'000'000'000 + nsec;
    
    if (delta_ns > 0) time_since_last_update += delta_ns;
    
    last = curr;
    
    if (time_since_last_update >= fall_delay) {
      time_since_last_update -= fall_delay;
      
      curr_piece.pos_y += 1;
      if (in_collision(grid_cells, curr_piece)) {
        curr_piece.pos_y -= 1;
        write_piece(grid_cells, curr_piece);
        attempt_clear(grid_cells);
        
        curr_piece = get_new_piece();
      }
    }

    draw_scene(back, grid_cells);
    draw_piece(back, curr_piece);
    
    draw_screen_buffer_diff(front, back);
    swap_screen_buffer(&front, &back);
    
    populate_key_event_buffer(&kevbuf);
    
    while (kevbuf.count > 0) {
      KeyEvent kev = pop_key_event_buffer(&kevbuf);
      
      if (kev.type != 1) continue;
      
      switch (kev.key) {
        case 'w':
          while (true) {
            curr_piece.pos_y += 1;
            if (in_collision(grid_cells, curr_piece)) {
              curr_piece.pos_y -= 1;
              write_piece(grid_cells, curr_piece);
              attempt_clear(grid_cells);
              curr_piece = get_new_piece();
              break;
            }
          }
          break;
        case 's':
          curr_piece.pos_y += 1;
          if (in_collision(grid_cells, curr_piece)) {
            curr_piece.pos_y -= 1;
            write_piece(grid_cells, curr_piece);
            attempt_clear(grid_cells);
            curr_piece = get_new_piece();
          }
          break;
        case 'a':
          curr_piece.pos_x -= 1;
          if (in_collision(grid_cells, curr_piece))
            curr_piece.pos_x += 1;
          break;
        case 'd':
          curr_piece.pos_x += 1;
          if (in_collision(grid_cells, curr_piece))
            curr_piece.pos_x -= 1;
          break;
        case 'e':
          curr_piece = rotate(grid_cells, curr_piece, true);
          break;
        case 'q':
          curr_piece = rotate(grid_cells, curr_piece, false);
          break;
        default:
          break;
      }
      
      if (kev.key == 27)
        goto break_whiles;
    }
  }
  
break_whiles:
  
  free_screen_buffer(front);
  free_screen_buffer(back);
  
  return 0;
}
