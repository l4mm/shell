#include<stdlib.h>
#include<stdio.h>
#include <string.h>

#define MAX_USERINPUT_SIZE 100
#define MAX_COMMAND_SIZE   100
#define MAX_ARGS_SIZE      100

void
get_user_input(char *user_input, char *cmd, char **args)
{
  size_t size = 0;
  int i = 0;

  getline(&user_input, &size, stdin);

  user_input[strcspn(user_input, "\n")] = 0;

  cmd = strtok(user_input, " ");
  args[i] = strtok(NULL, " ");

  while (args[i] != NULL && i < MAX_ARGS_SIZE)
  {
    ++i;
    args[i] = strtok(NULL, " ");
  }
  
}

int
ex_builtin(char *cmd, char **args)
{
  if (strcmp(cmd, "exit"))
  {
    printf("exiting shell...\n");
    exit(0);
  }
  return 1; // not an built in command
}

int
ex_extern(char *cmd, char **args)
{
  return 0;
}

int
main(void)
{
  char user_input[MAX_USERINPUT_SIZE];
  char cmd[MAX_COMMAND_SIZE];
  char *args[MAX_ARGS_SIZE];

  while (1)
  {
    printf("-> ");
    get_user_input(user_input, cmd, args);

    if (ex_builtin(cmd, args) == 1)
    {
      ex_extern(cmd, args);
    }
  }

  return EXIT_SUCCESS;
}
