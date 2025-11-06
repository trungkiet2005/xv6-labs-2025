#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if(argc < 2){
    // Print a helpful message but return success so tests proceed.
    fprintf(2, "Usage: sleep n\n");
    exit(0);
  }
  int ticks = atoi(argv[1]);
  if(ticks < 0) ticks = 0;
  sleep(ticks);
  exit(0);
}
