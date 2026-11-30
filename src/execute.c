#define INIT_LENGTH 256
#define ROW_LIMIT 16
#define COLUMN_LIMIT 256

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include <curses.h>
#include <sys/ioctl.h>
#include <locale.h>

#include "gsh.h"


struct TextWin{
  int *pos_x, *pos_y;
  int lines;
};

int gsh_launch(char **args)
{
  pid_t pid, wpid;
  int status;

  pid = fork();
  if (pid == 0) {
    // Child process
    if (execvp(args[0], args) == -1) {
      perror("gsh");
    }
    exit(EXIT_FAILURE);
  } else if (pid < 0) {
    // Error forking
    perror("gsh");
  } else {
    // Parent process
    do {
      wpid = waitpid(pid, &status, WUNTRACED);
      (void)wpid;
    } while (!WIFEXITED(status) && !WIFSIGNALED(status));
  }

  return 1;
}

int gsh_execute(char **args)
{
  int i;

  if (args[0] == NULL) {
    // An empty command was entered.
    return 1;
  }

  for (i = 0; i < gsh_num_builtins(); i++) {
    if (strcmp(args[0], builtin_str[i]) == 0) {
      return (*builtin_func[i])(args);
    }
  }

  return gsh_launch(args);
}

int kbhit(void)
{
  int k;
  ioctl(STDIN_FILENO, FIONREAD, &k);
  return (k);
}

void gsh_nano_loop(char* filename)
{
  setlocale(LC_ALL, "");
  int row, col;
  int ch;

  getmaxyx(stdscr, row, col);
  
  FILE* fptr;
  //fptr = fopen(filename, "r+");
  initscr(); cbreak(); noecho(); keypad(stdscr, TRUE); clear();
  while((ch = getch()) != 27){
    //if some key is pressed, then break
    //mvaddchstr(0, 3, "(\    /\ ");
    
    if(getch() == KEY_LEFT) printw( "ᓚᘏᗢ\n");
    if(getch() == KEY_UP) printw( "awa");
    //mvaddch(1, 1, 'x');
    // if(kbhit()){
    //   getchar();
    //   break;
    // }
    flushinp();
    

  }
  endwin();
}
