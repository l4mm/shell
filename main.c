#include<stdlib.h>
#include<stdio.h>
#include <string.h>

#define MAX_USERINPUT_SIZE 100
#define MAX_COMMAND_SIZE   100
#define MAX_ARGS_SIZE      100

void
get_user_input(char *user_input, char *cmd, char *args)
{
  size_t size = 0;
  getline(&user_input, &size, stdin);

  cmd = strtok(user_input, " ");
  args = strtok(NULL, " ");
}

int
main(void)
{
  char user_input[MAX_USERINPUT_SIZE];
  char cmd[MAX_COMMAND_SIZE];
  char args[MAX_ARGS_SIZE];

  printf("-> ");
  get_user_input(user_input, cmd, args);

  return EXIT_SUCCESS;
}
