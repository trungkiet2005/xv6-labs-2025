#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

static void sieve(int rfd) __attribute__((noreturn));
static void
sieve(int rfd)
{
  int p;
  int n;
  // Read the first number for this stage
  if(read(rfd, &p, sizeof(p)) != sizeof(p)){
    // No more numbers
    close(rfd);
    exit(0);
  }
  printf("prime %d\n", p);

  int fds[2];
  if(pipe(fds) < 0){
    fprintf(2, "primes: pipe failed\n");
    close(rfd);
    exit(1);
  }

  int pid = fork();
  if(pid < 0){
    fprintf(2, "primes: fork failed\n");
    close(rfd);
    close(fds[0]);
    close(fds[1]);
    exit(1);
  }

  if(pid == 0){
    // Child: next stage; read from fds[0]
    close(fds[1]);
    close(rfd);
    sieve(fds[0]);
    // never returns
    exit(0);
  } else {
    // Parent: filter numbers not divisible by p and write to child
    close(fds[0]);
    while(read(rfd, &n, sizeof(n)) == sizeof(n)){
      if(n % p != 0){
        if(write(fds[1], &n, sizeof(n)) != sizeof(n)){
          // ignore short write
          break;
        }
      }
    }
    close(rfd);
    close(fds[1]);
    wait(0);
    exit(0);
  }
}

int
main(int argc, char *argv[])
{
  int p[2];
  if(pipe(p) < 0){
    fprintf(2, "primes: pipe failed\n");
    exit(1);
  }

  int pid = fork();
  if(pid < 0){
    fprintf(2, "primes: fork failed\n");
    close(p[0]);
    close(p[1]);
    exit(1);
  }

  if(pid == 0){
    // child: run sieve reading from p[0]
    close(p[1]);
    sieve(p[0]);
    // never returns
    exit(0);
  } else {
    // parent: generate numbers 2..280 and write to p[1]
    close(p[0]);
    for(int i = 2; i <= 280; i++){
      if(write(p[1], &i, sizeof(i)) != sizeof(i)){
        break;
      }
    }
    close(p[1]);
    wait(0);
  }
  exit(0);
}
