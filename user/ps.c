#include "kernel/types.h"
#include "user/user.h"

enum procstate { UNUSED, USED, SLEEPING, RUNNABLE, RUNNING, ZOMBIE };

struct pstat st;

int
main(int argc, char *argv[])
{
  int i;
  char *states[] = {
    [UNUSED]    "UNUSED  ",
    [USED]      "USED    ",
    [SLEEPING]  "SLEEPING",
    [RUNNABLE]  "RUNNABLE",
    [RUNNING]   "RUNNING ",
    [ZOMBIE]    "ZOMBIE  "
  };

  if(getpinfo(&st) < 0){                        //call the syscall
    printf("getpinfo failed\n");
    exit(1);
  }

  printf("PID\tPPID\tPrio\tState\tSize\tName\t\tTicks\n");

  for(i = 0; i < NPROC; i++){                   //iterate over all slots
    if(st.inuse[i]){                            //check if process exists
      printf("%d\t%d\t%d\t%s\t%d\t%s\t",      // Changed %l to %d
        st.pid[i], 
        st.ppid[i], 
        st.priority[i], 
        states[st.state[i]], 
        (int)st.size[i],                      // Cast to (int)
        st.name[i]
      );
      
      printf("%d %d %d %d\n",                   //print tick history
        st.ticks[i][0],
        st.ticks[i][1],
        st.ticks[i][2],
        st.ticks[i][3]
      );
    }
  }
  exit(0);
}