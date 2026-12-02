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
  
  //fptr = fopen(filename, "r+");
  initscr(); 
  cbreak(); 
  char* words = 0;
  bool flag = true;
  //raw();
  noecho(); keypad(stdscr, TRUE); clear();

  FILE* fptr;
  fptr = fopen(filename, "r");
  fseek(fptr, 0, SEEK_END);

  size_t sz = ftell(fptr);
  fseek(fptr, 0, SEEK_SET);

  char file_text[sz];

  fgets(file_text, sz, fptr);

  printw(file_text);
  fclose(fptr);


  while(flag){
    //if some key is pressed, then break
    //mvaddchstr(0, 3, "(\    /\ ");
    //getch();
    
    switch (getch()){
      case KEY_UP:
        printw("ᓚᘏᗢ\n");
        break;
      case KEY_LEFT:
        printw("awa");
        break;
      case 343:
        printw(" \n");
        break;
      case 58:
        printw(":");
        break;
      case 113:
        flag = false;
        break;
    }
    
    //mvaddch(1, 1, 'x');
    // if(kbhit()){
    //   getchar();
    //   break;
    // }
    //flushinp();
    //intrflush(stdscr, FALSE);

  }
  //fclose(fptr);
  endwin();
}

void gsh_nano_edit(void){

}
