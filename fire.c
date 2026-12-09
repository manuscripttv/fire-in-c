#include <ncurses.h>
#include <stdlib.h>

enum { MAX_HEAT = 24 };          // heat at bottom row
enum { RED = 1, YELLOW, WHITE }; // color pairs

int width, height;   // screen size in cells
unsigned char *heat; // width X height heats, one row after another
int burning = 1;

// the heat at (x,y). macro so it works on both sides of an =
#define HEAT(x, y) heat[(y) * width + (x)]

void step(void) {
  for (int x = 0; x < width; x++) // bottom row feeds fire
    HEAT(x, height - 1) = burning ? MAX_HEAT : 0;
  for (int y = 0; y < height - 1; y++) { // every other row, top first
    for (int x = 0; x < width; x++) {
      int new_heat = HEAT(x, y + 1) - rand() % 4; // cool by 0 to 3
      if (new_heat < 0)
        new_heat = 0;
      int new_x = x + rand() % 3 - 1; // the wind
      if (new_x < 0 || new_x >= width)
        new_x = x;
      HEAT(new_x, y) = new_heat;
    }
  }
}

int colour_of(int h) { // hot is white, warm yellow, cool is red
  if (h > 16)
    return WHITE;
  if (h > 8)
    return YELLOW;
  return RED;
}

void draw(void) {
  erase();
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      int h = HEAT(x, y);
      if (h > 0) // a solid block
        mvaddch(y, x, ' ' | A_REVERSE | COLOR_PAIR(colour_of(h)));
    }
  }
  mvprintw(0, 0, "space: fire %s  q: quit", burning ? "on " : "off");
  refresh();
}

int main(void) {
  initscr();
  cbreak();
  noecho();
  curs_set(0);
  timeout(40); // getch waits 40ms at most
  start_color();
  use_default_colors();
  init_pair(RED, COLOR_RED, -1);
  init_pair(YELLOW, COLOR_YELLOW, -1);
  init_pair(WHITE, COLOR_WHITE, -1);
  getmaxyx(stdscr, height, width);
  heat = calloc(width * height, 1);
  int key;
  while ((key = getch()) != 'q') {
    if (key == ' ')
      burning = !burning;
    step();
    draw();
  }
  endwin();
  free(heat);
  return 0;
}
