#include "types.h"
#include "stat.h"
#include "user.h"
#include "procinfo.h"

static void
usage(void)
{
  printf(1, "usage: prioritytest [prio0 prio1 prio2]\n");
  printf(1, "priority range is 1 to 10; lower number means higher priority\n");
  printf(1, "examples: prioritytest 10 5 1 or prioritytest 8 4 2\n");
}

static void
print_expected_order(int priorities[])
{
  int order[3];
  int i;
  int j;
  int tmp;

  for(i = 0; i < 3; i++)
    order[i] = i;

  for(i = 0; i < 3; i++){
    for(j = i + 1; j < 3; j++){
      if(priorities[order[j]] < priorities[order[i]]){
        tmp = order[i];
        order[i] = order[j];
        order[j] = tmp;
      }
    }
  }

  printf(1, "expected finish order by priority: ");
  for(i = 0; i < 3; i++){
    printf(1, "child %d(prio %d)", order[i], priorities[order[i]]);
    if(i < 2)
      printf(1, " -> ");
  }
  printf(1, "\n");
}

static void
work(int child, int start_ticks)
{
  struct procinfo info;
  volatile int x;
  int elapsed_ticks;
  int i;

  x = 0;
  sleep(20);
  for(i = 0; i < 70000000; i++)
    x += i + child;

  elapsed_ticks = uptime() - start_ticks;
  if(getprocinfo(getpid(), &info) == 0)
    printf(1, "done child %d pid %d priority %d effective %d cpu_ticks %d elapsed_ticks %d\n",
           child, info.pid, info.priority, info.effective_priority,
           info.cpu_ticks_total, elapsed_ticks);
  printf(1, "child %d result %d\n", child, x);
}

int
main(int argc, char *argv[])
{
  int pids[3];
  int priorities[3];
  int pipefd[2];
  char done_child;
  int actual_order[3];
  int start_ticks;
  int i;
  int pid;

  priorities[0] = 10;
  priorities[1] = 5;
  priorities[2] = 1;

  if(argc != 1 && argc != 4){
    usage();
    exit();
  }

  if(argc == 4){
    for(i = 0; i < 3; i++){
      priorities[i] = atoi(argv[i + 1]);
      if(priorities[i] < PRIORITY_MIN || priorities[i] > PRIORITY_MAX){
        printf(1, "priority must be between 1 and 10\n");
        usage();
        exit();
      }
    }
  }

  printf(1, "priority test starting\n");
  printf(1, "child 0 priority %d\n", priorities[0]);
  printf(1, "child 1 priority %d\n", priorities[1]);
  printf(1, "child 2 priority %d\n", priorities[2]);
  print_expected_order(priorities);
  printf(1, "actual finish order is printed after all children finish\n");

  if(pipe(pipefd) < 0){
    printf(1, "pipe failed\n");
    exit();
  }

  start_ticks = uptime();

  for(i = 0; i < 3; i++){
    pid = fork();
    if(pid == 0){
      close(pipefd[0]);
      work(i, start_ticks);
      done_child = i;
      write(pipefd[1], &done_child, 1);
      close(pipefd[1]);
      exit();
    }
    pids[i] = pid;
  }

  close(pipefd[1]);

  for(i = 0; i < 3; i++){
    if(setpriority(pids[i], priorities[i]) < 0)
      printf(1, "setpriority failed for pid %d\n", pids[i]);
    else
      printf(1, "pid %d priority set to %d\n", pids[i], priorities[i]);
  }

  for(i = 0; i < 3; i++){
    if(read(pipefd[0], &done_child, 1) == 1)
      actual_order[i] = done_child;
    else
      actual_order[i] = -1;
  }
  close(pipefd[0]);

  printf(1, "actual finish order: ");
  for(i = 0; i < 3; i++){
    if(actual_order[i] >= 0)
      printf(1, "child %d(prio %d)", actual_order[i], priorities[actual_order[i]]);
    else
      printf(1, "unknown");
    if(i < 2)
      printf(1, " -> ");
  }
  printf(1, "\n");

  for(i = 0; i < 3; i++)
    wait();

  exit();
}
