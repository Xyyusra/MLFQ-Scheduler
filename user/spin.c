#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int i;
  int x = 0;
  
  if(argc != 2){
    printf("usage: spin <ticks>\n");
    exit(1);
  }

  int ticks = atoi(argv[1]);
  printf("Spinning for %d intervals...\n", ticks);

  // Simple busy loop to burn CPU
  for(i = 0; i < ticks; i++){
      for(int k = 0; k < 1000000; k++){
          x += k; // Just useless math
      }
  }
  
  exit(0);
}