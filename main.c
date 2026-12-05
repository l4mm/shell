#include<stdlib.h>
#include<stdio.h>
#include <string.h>
#include<unistd.h>
#include<sys/wait.h>

#define MAX_USERINPUT_SIZE 100
#define MAX_COMMAND_SIZE   100
#define MAX_ARGS_SIZE      100

void
get_user_input(char *user_input, char **cmd, char **args)
{
  size_t size = 0;
  int i = 0;

  fgets(user_input, MAX_USERINPUT_SIZE, stdin);

  user_input[strcspn(user_input, "\n")] = 0;

  *cmd = strtok(user_input, " ");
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
  if (cmd == NULL) return 0;
  if (strcmp(cmd, "exit") == 0)
  {
    printf("exiting shell...\n");
    exit(0);
  }

  if (strcmp(cmd, "help") == 0)
  {
    printf("SHELL by lam\n\n");
    printf("this is a simple unix shell implementation using C. Still in developing.\n");
    printf("commands:\n");
    printf("help\t\t\tdisplay this help message\n");
    printf("exit\t\t\texit shell\n");
    printf("cd\t\t\tchange current directory\n");
    printf("use any command avaliable on your system\n");
    return 0; 
  }

  if (strcmp(cmd, "cd") == 0)
  {
    if (args[0] == NULL)
      printf("expect argument\n");
    if (chdir(args[0]) != 0)
      perror("chdir failed");
    return 0;
  }

  return 1;
}

int
ex_extern(char *cmd, char **args)
{
  pid_t pid = fork();

  if (pid == 0)
  {
    if (execvp(cmd, args - 1) < 0) perror("command failed");
    exit(0);
  }
  else
  {
    wait(NULL);
  }

  return 0;
}

int
main(void)
{
  char user_input[MAX_USERINPUT_SIZE];
  char *cmd;
  char *args[MAX_ARGS_SIZE];

  char cwd[1024];

  printf("welcome to the shell. type 'help' to get started\n");

  while (1)
  {
    getcwd(cwd, sizeof(cwd));
    printf("in %s\n", cwd);
    printf("-> ");

    get_user_input(user_input, &cmd, args);

    if (ex_builtin(cmd, args) == 1)
    {
      ex_extern(cmd, args);
    }
  }

  return EXIT_SUCCESS;
}
