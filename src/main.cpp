#include <cstdlib>
#include <ctime>
#include <ncurses.h>

enum Direction { UP, RIGHT, DOWN, LEFT };

// directions are MOVEMENT, not which position they came from
chtype pipe_char(Direction from, Direction to) {
  if (from == to) {
    if (to == UP || to == DOWN)
      return ACS_VLINE;
    else
      return ACS_HLINE;
  }

  // Corners
  if ((from == UP && to == RIGHT) || (from == LEFT && to == DOWN))
    return ACS_ULCORNER; // ╔ or lower right corner

  if ((from == UP && to == LEFT) || (from == RIGHT && to == DOWN))
    return ACS_URCORNER; // ╚ or lower left corner

  if ((from == DOWN && to == LEFT) || (from == RIGHT && to == UP))
    return ACS_LRCORNER; // ╗ or upper right corner

  if ((from == DOWN && to == RIGHT) || (from == LEFT && to == UP))
    return ACS_LLCORNER; // ╔ or upper left corner

  return ACS_BULLET; // fallback (should never happen)
}

int main() {
  srand(time(nullptr));

  initscr();
  noecho();
  curs_set(0);
  nodelay(stdscr, TRUE); // non-blocking input
  keypad(stdscr, TRUE);
  start_color();

  // Initialize 7 color pairs (1-7)
  for (int i = 1; i <= 7; ++i) {
    init_pair(i, i, COLOR_BLACK);
  }

  int max_y, max_x;
  getmaxyx(stdscr, max_y, max_x);

  int y = max_y / 2;
  int x = max_x / 2;

  Direction dir = static_cast<Direction>(rand() % 4);
  Direction last_dir = dir;

  int color = 1;
  int steps = 0;

  while (true) {
    int ch = getch();
    if (ch == 'q')
      break;

    // Randomly decide to turn left or right or continue straight
    int turn_chance = rand() % 10;
    if (turn_chance < 2) {
      if (rand() % 2) {
        dir = static_cast<Direction>((dir + 1) % 4); // turn right
      } else {
        dir = static_cast<Direction>((dir + 3) % 4); // turn left
      }
    }

    // Draw pipe character at current position using last_dir and dir
    attron(COLOR_PAIR(color));
    mvaddch(y, x, pipe_char(last_dir, dir));
    attroff(COLOR_PAIR(color));
    refresh();

    // Move one step in current direction
    last_dir = dir;
    switch (dir) {
    case UP:
      y--;
      break;
    case DOWN:
      y++;
      break;
    case LEFT:
      x--;
      break;
    case RIGHT:
      x++;
      break;
    }

    // Wrap around and change color if we wrap
    bool wrapped = false;
    if (x < 0) {
      x = max_x - 1;
      wrapped = true;
    } else if (x >= max_x) {
      x = 0;
      wrapped = true;
    }
    if (y < 0) {
      y = max_y - 1;
      wrapped = true;
    } else if (y >= max_y) {
      y = 0;
      wrapped = true;
    }

    if (wrapped) {
      color = (color % 7) + 1; // Cycle colors 1-7
    }

    napms(10);
  }

  endwin();
  return 0;
}
