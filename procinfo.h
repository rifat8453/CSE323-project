#ifndef XV6_PROCINFO_H
#define XV6_PROCINFO_H

#define PRIORITY_MIN 1
#define PRIORITY_MAX 10
#define PRIORITY_DEFAULT 5
#define PRIORITY_AGING_WAIT_TICKS 100

struct procinfo {
  int pid;
  char name[16];
  int state;
  int priority;
  int effective_priority;
  uint cpu_ticks_total;
};

#endif
