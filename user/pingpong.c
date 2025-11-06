#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int p2c[2]; // parent -> child
  int c2p[2]; // child -> parent
  if(pipe(p2c) < 0 || pipe(c2p) < 0){
    fprintf(2, "pingpong: pipe failed\n");
    exit(1);
  }

  int pid = fork();
  if(pid < 0){
    fprintf(2, "pingpong: fork failed\n");
    exit(1);
  }

  if(pid == 0){
    // Child: read a byte from parent, print, write back, exit.
    close(p2c[1]); // close write end of p2c
    close(c2p[0]); // close read end of c2p
    char buf;
    if(read(p2c[0], &buf, 1) == 1){
      printf("%d: received ping\n", getpid());
      // send back
      if(write(c2p[1], &buf, 1) != 1){
        // ignore
      }
    }
    close(p2c[0]);
    close(c2p[1]);
    exit(0);
  } else {
    // Parent: write a byte to child, then read a byte back.
    close(p2c[0]);
    close(c2p[1]);
    char x = 'X';
    if(write(p2c[1], &x, 1) != 1){
      fprintf(2, "pingpong: write failed\n");
    }
    close(p2c[1]);
    char y;
    if(read(c2p[0], &y, 1) == 1){
      printf("%d: received pong\n", getpid());
    }
    close(c2p[0]);
    wait(0);
    exit(0);
  }
}
