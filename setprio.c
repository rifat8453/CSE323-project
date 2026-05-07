#include "types.h"
#include "stat.h"
#include "user.h"
#include "procinfo.h"

int
main(int argc, char *argv[])
{
  int pid;
  int priority;

  if(argc != 3){
    printf(2, "usage: setprio pid priority\n");
    printf(2, "priority must be between 1 and 10\n");
    exit();
  }

  pid = atoi(argv[1]);
  priority = atoi(argv[2]);
  if(priority < PRIORITY_MIN || priority > PRIORITY_MAX){
    printf(2, "setprio: priority must be between 1 and 10\n");
    exit();
  }

  if(setpriority(pid, priority) < 0){
    printf(2, "setprio: failed to set pid %d priority to %d\n", pid, priority);
    exit();
  }

  printf(1, "pid %d priority set to %d\n", pid, priority);
  exit();
}
