#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int i;
  int x = 0;
  
  if(argc != 2){
    printf("Usage: spin <iterations>\n");
    exit(1);
  }
  
  int limit = atoi(argv[1]);
  printf("Spinning for %d iterations...\n", limit);

  // A simple loop to burn CPU cycles
  for(i = 0; i < limit; i++){
      x = x + i;
  }
  
  exit(0);
}