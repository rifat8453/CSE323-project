#include "types.h"
#include "stat.h"
#include "user.h"
#include "procinfo.h"

#define MAX_SCAN_PID 1024

static uint last_ticks[MAX_SCAN_PID];
static int seen[MAX_SCAN_PID];

static char*
statename(int state)
{
  switch(state){
  case 1: return "embryo";
  case 2: return "sleep";
  case 3: return "runnable";
  case 4: return "running";
  case 5: return "zombie";
  default: return "unknown";
  }
}

static void
usage(void)
{
  printf(1, "usage: cpuusage [samples]\n");
  printf(1, "samples defaults to 1; use 0 for continuous output\n");
}

int
main(int argc, char *argv[])
{
  struct procinfo info;
  int loops;
  int i;
  int pid;
  uint delta;

  loops = 1;
  if(argc == 2){
    loops = atoi(argv[1]);
    if(loops < 0){
      usage();
      exit();
    }
  } else if(argc != 1){
    usage();
    exit();
  }

  for(i = 0; loops == 0 || i < loops; i++){
    printf(1, "CPU usage sample %d\n", i + 1);
    printf(1, "PID\tSTATE\t\tPRIO\tEFF\tTICKS\tDELTA\tNAME\n");
    for(pid = 1; pid < MAX_SCAN_PID; pid++){
      if(getprocinfo(pid, &info) == 0){
        if(seen[pid])
          delta = info.cpu_ticks_total - last_ticks[pid];
        else
          delta = 0;
        seen[pid] = 1;
        last_ticks[pid] = info.cpu_ticks_total;
        printf(1, "%d\t%s\t\t%d\t%d\t%d\t%d\t%s\n",
               info.pid, statename(info.state), info.priority,
               info.effective_priority, info.cpu_ticks_total,
               delta, info.name);
      }
    }
    if(loops == 1 || i == loops - 1)
      break;
    printf(1, "\n");
    sleep(100);
  }

  exit();
}
