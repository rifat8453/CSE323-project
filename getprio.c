#include "types.h"
#include "stat.h"
#include "user.h"

int
main(int argc, char *argv[])
{
  int pid;
  int priority;

  if(argc != 2){
    printf(2, "usage: getprio pid\n");
    exit();
  }

  pid = atoi(argv[1]);
  priority = getpriority(pid);

  if(priority < 0){
    printf(2, "getprio: pid %d not found\n", pid);
    exit();
  }

  printf(1, "pid %d priority is %d\n", pid, priority);
  exit();
}
