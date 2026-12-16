#include <stdio.h>
#include <time.h>

#define TERMINAL_IMPLEMENTATION
#include "../terminal.h"

typedef struct {
  int x[4];
  int y[4];
  int color;
} Piece;

#define GRID_WIDTH 10
#define GRID_HEIGHT 20
#define MS * 1'000'000

const Piece pieces[] = {
  { // I
    .x = {0, 0, 0, 0},
    .y = {1, 0, -1, -2},
    .color = 1,
  },
  { // O
    .x = {0, 1, 0, 1},
    .y = {0, 0, -1, -1},
    .color = 2,
  },
  { // T
    .x = {0, -1, 1, 0},
    .y = {0, 0, 0, -1},
    .color = 3,
  },
  { // S
    .x = {0, -1, 1, 0},
    .y = {0, 0, -1, -1},
    .color = 4,
  },
  { // Z
    .x = {0, 1, -1, 0},
    .y = {0, 0, -1, -1},
    .color = 5,
  },
  { // J
    .x = {0, 0, -1, 0},
    .y = {0, -1, 1, 1},
    .color = 6,
  },
  { // L
    .x = {0, 0, 1, 0},
    .y = {0, -1, 1, 1},
    .color = 7,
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

void draw_piece(ScreenBuffer buf, Piece piece, int piece_x, int piece_y) {
  for (int i = 0; i < 4; ++i) {
    int x = GRID_START_X + (piece_x + piece.x[i]) * 2;
    int y = GRID_START_Y + (piece_y + piece.y[i]);
    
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
  Piece new_p = {0};
  new_p.color = piece.color;
  
  for (int i = 0; i < 4; ++i) {
    new_p.x[i] = piece.y[i];
    new_p.y[i] = -piece.x[i];
  }
  
  return new_p;
}
Piece rotate_clockwise(Piece piece) {
  Piece new_p = {0};
  new_p.color = piece.color;
  
  for (int i = 0; i < 4; ++i) {
    new_p.x[i] = -piece.y[i];
    new_p.y[i] = piece.x[i];
  }
  
  return new_p;
}

bool in_collision(int grid_cells[GRID_WIDTH * GRID_HEIGHT], Piece piece, int piece_x, int piece_y) {
  for (int i = 0; i < 4; ++i) {
    int x = piece_x + piece.x[i];
    int y = piece_y + piece.y[i];
    
    if (x < 0 || y < 0 || x >= GRID_WIDTH || y >= GRID_HEIGHT) return true;
    
    if (grid_cells[y * GRID_WIDTH + x] != 0) return true;
  }
  
  return false;
}

void write_piece(int grid_cells[GRID_WIDTH * GRID_HEIGHT], Piece piece, int piece_x, int piece_y) {
  for (int i = 0; i < 4; ++i) {
    int x = piece_x + piece.x[i];
    int y = piece_y + piece.y[i];
    
    if (x < 0 || y < 0 || x >= GRID_WIDTH || y >= GRID_HEIGHT) continue;
    
    grid_cells[y * GRID_WIDTH + x] = piece.color;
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
  
  int curr_piece_x = 5;
  int curr_piece_y = 5;
  Piece curr_piece = pieces[0];
  
  int aux = 0;

  struct timespec last;
  clock_gettime(CLOCK_MONOTONIC, &last);
  long long time_since_last_update = 0;
  
  KeyEventBuffer kevbuf = {0};
  while (true) {
    struct timespec curr;
    clock_gettime(CLOCK_MONOTONIC, &curr);
    
    long long sec = (curr.tv_sec - last.tv_sec);
    long long nsec = (curr.tv_nsec - last.tv_nsec);
    long long delta_ns = sec * 1'000'000'000 + nsec;
    
    if (delta_ns > 0) time_since_last_update += delta_ns;
    
    last = curr;
    
    if (time_since_last_update >= 500 MS) {
      time_since_last_update -= 500 MS;
      
      curr_piece_y += 1;
      if (in_collision(grid_cells, curr_piece, curr_piece_x, curr_piece_y)) {
        curr_piece_y -= 1;
        write_piece(grid_cells, curr_piece, curr_piece_x, curr_piece_y);
        
        curr_piece_x = 5;
        curr_piece_y = 5;
        
        aux = (aux + 1) % 7;
        curr_piece = pieces[aux];
      }
    }

    draw_scene(back, grid_cells);
    draw_piece(back, curr_piece, curr_piece_x, curr_piece_y);
    
    draw_screen_buffer_diff(front, back);
    swap_screen_buffer(&front, &back);
    
    populate_key_event_buffer(&kevbuf);
    
    while (kevbuf.count > 0) {
      KeyEvent kev = pop_key_event_buffer(&kevbuf);
      
      if (kev.type != 1) continue;
      
      switch (kev.key) {
        case 'w':
          
          break;
        case 's':
          
          break;
        case 'a':
          curr_piece_x -= 1;
          break;
        case 'd':
          curr_piece_x += 1;
          break;
        case 'e':
          curr_piece = rotate_clockwise(curr_piece);
          break;
        case 'q':
          curr_piece = rotate_counterclockwise(curr_piece);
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
