#include "types.h"
#include "stat.h"
#include "user.h"
#include "procinfo.h"

#define MAX_CHILDREN 10

static void
usage(void)
{
  printf(1, "usage: accounttest [number_of_processes]\n");
  printf(1, "number_of_processes must be between 1 and 10\n");
  printf(1, "example: accounttest 5\n");
}

static void
busywork(int child)
{
  volatile int x;
  int i;

  x = 0;
  for(i = 0; i < 50000000; i++)
    x += i + child;
  printf(1, "child %d busy work finished: %d\n", child, x);
}

int
main(int argc, char *argv[])
{
  struct procinfo info;
  int pids[MAX_CHILDREN];
  int isbusy[MAX_CHILDREN];
  int children;
  int busy_count;
  int sleep_count;
  uint busy_ticks;
  uint sleep_ticks;
  int i;
  int pid;

  children = 2;
  if(argc == 2){
    children = atoi(argv[1]);
    if(children < 1 || children > MAX_CHILDREN){
      usage();
      exit();
    }
  } else if(argc != 1){
    usage();
    exit();
  }

  printf(1, "accounttest running %d child process(es)\n", children);
  printf(1, "even children do CPU work, odd children sleep\n");

  for(i = 0; i < children; i++){
    isbusy[i] = (i % 2) == 0;
    pid = fork();
    if(pid == 0){
      if((i % 2) == 0)
        busywork(i);
      else
        sleep(200);
      exit();
    }
    pids[i] = pid;
    if(pid < 0){
      printf(1, "fork failed for child %d\n", i);
      children = i;
      break;
    }
    if(isbusy[i])
      printf(1, "child %d pid %d type busy\n", i, pid);
    else
      printf(1, "child %d pid %d type sleep\n", i, pid);
  }

  sleep(100);

  printf(1, "CPU accounting result:\n");
  busy_count = 0;
  sleep_count = 0;
  busy_ticks = 0;
  sleep_ticks = 0;
  for(i = 0; i < children; i++){
    if(getprocinfo(pids[i], &info) == 0){
      if(isbusy[i]){
        printf(1, "child %d busy pid %d used %d ticks\n",
               i, info.pid, info.cpu_ticks_total);
        busy_count++;
        busy_ticks += info.cpu_ticks_total;
      } else {
        printf(1, "child %d sleep pid %d used %d ticks\n",
               i, info.pid, info.cpu_ticks_total);
        sleep_count++;
        sleep_ticks += info.cpu_ticks_total;
      }
    } else {
      printf(1, "child %d pid %d not found\n", i, pids[i]);
    }
  }

  printf(1, "Summary:\n");
  printf(1, "busy processes: %d total ticks %d\n", busy_count, busy_ticks);
  printf(1, "sleep processes: %d total ticks %d\n", sleep_count, sleep_ticks);
  if(busy_ticks > sleep_ticks)
    printf(1, "result: CPU-bound processes used more CPU ticks\n");
  else
    printf(1, "result: check again with more busy work or fewer processes\n");

  for(i = 0; i < children; i++)
    wait();
  exit();
}
