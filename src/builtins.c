#define INIT_LENGTH = 256

#include <stdio.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>
#include <string.h>

#include "gsh.h"

char *builtin_str[] = {
  "nya",
  "yap",
  "rub",
  "meow",
  "help",
  "exit"
};

int (*builtin_func[])(char **) = {
  &gsh_cd,
  &gsh_ls,
  &gsh_nano,
  &gsh_echo,
  &gsh_help,
  &gsh_exit
};

int gsh_num_builtins(void)
{
  return sizeof(builtin_str) / sizeof(char *);
}

int gsh_cd(char **args)
{
  if (args[1] == NULL) {
    fprintf(stderr, "gsh: expected argument to \"cd\"\n");
  } else {
    if (chdir(args[1]) != 0) {
      perror("gsh");
    }
  }
  return 1;
}

int gsh_nano(char** args)
{
  int* pos_x, pos_y;
  int lines;

  if(args[1] == NULL){
    fprintf(stderr, "gsh: expected argument to \"rub\"\n");
  } else {
    char* fi = args[1]; 
    struct stat buf;
    if(stat(fi, &buf) == 0){
      if((buf.st_mode & S_IFMT) == S_IFREG){
      printf("awesome\n");
      

      gsh_nano_loop();

      return 1;

      }
      else {
      perror("gsh: rub can only be used with files.");
      }
    }
    else{
      perror("gsh: rub cannot access the argument");
      return 1;
    }
    
    
  }
  return 1;
}



int gsh_ls(char** args)
{
  DIR *dir_stream;

  dir_stream = opendir(".");

  struct dirent *dir_read;

  if(dir_stream == NULL){
    perror("gsh: error while opening directory \n");
    return 1;
  }
  while((dir_read = readdir(dir_stream)) != NULL){
    printf("%-15s\tbytes: %d\n", dir_read->d_name, dir_read->d_reclen);
  }

  if(closedir(dir_stream) == -1){
    perror("gsh: cannot close directory stream\n");
    return 1;
  }

  return 1;
}

int gsh_echo(char** args){
  if(args[1] == NULL){
    printf("");
    return 1;
  }
  else {
    printf("%s \n", args[1]);
    return 1;
  }
}

int gsh_help(char **args)
{
  int i;
  (void)args;

  printf("gabby's gsh!!!!!!!\n");
  printf("Type program names and arguments, and hit enter.\n");
  printf("The following are built in:\n");

  for (i = 0; i < gsh_num_builtins(); i++) {
    printf("  %s\n", builtin_str[i]);
  }

  printf("Use the man command for information on other programs.\n");
  return 1;
}

int gsh_exit(char **args)
{
  (void)args;
  return 0;
}
