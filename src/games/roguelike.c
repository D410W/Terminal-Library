#include <stdio.h>

#define TERMINAL_IMPLEMENTATION
#include "../terminal.h"

int main(void) {
  goto_alternate_buffer();
  hide_cursor();
    
  if (!assure_read_cin())
    return -1;
  disable_autorepeat();
  
  ScreenBuffer front = alloc_screen_buffer();
  ScreenBuffer back = alloc_screen_buffer();
  
  
  KeyEventBuffer kevbuf = {0};
  while (true) {
    // draw_scene(scn, info_map, back);
    draw_screen_buffer_diff(front, back);
    swap_screen_buffer(&front, &back);
    
    populate_key_event_buffer(&kevbuf);
    
    while (kevbuf.count > 0) {
      KeyEvent kev = pop_key_event_buffer(&kevbuf);
      
      // Entity* player = &(scn.entities.items[0]);
      switch (kev.key) {
        case 'w':
          // player->y -= 1;
          break;
        case 's':
          // player->y += 1;
          break;
        case 'a':
          // player->x -= 1;
          break;
        case 'd':
          // player->x += 1;
          break;
        default:
          break;
      }
      // printf("key=%d mods=%d event=%s\n", kev.key, kev.mods - 1,
      //      kev.type == 1 ? "press" : kev.type == 2 ? "repeat" : "release");
      
      if (kev.key == 'q')
        goto break_whiles;
    }
  }
  
break_whiles:
  
  free_screen_buffer(front);
  free_screen_buffer(back);
  
  return 0;
}
