#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define MAXLINE 1024

int
main(int argc, char *argv[])
{
  if(argc < 2){
    // No command provided; nothing to do.
    exit(0);
  }

  // Handle optional "-n N" for compatibility; xv6 xargs doesn't batch,
  // so we ignore N and just drop the option from argv parsing.
  int start = 1;
  if(argc >= 3 && strcmp(argv[1], "-n") == 0){
    start = 3; // skip -n and N
  }
  if(start >= argc){
    exit(0);
  }

  // Base command argv (argv[start..argc-1])
  char *cmd = argv[start];
  char *base[32];
  int bcnt = 0;
  for(int i = start; i < argc && bcnt < 31; i++){
    base[bcnt++] = argv[i];
  }

  static char line[MAXLINE];
  int idx = 0;
  char ch;
  while(1){
    int n = read(0, &ch, 1);
    if(n < 1){
      // EOF; if we have a partial line, process it
      if(idx > 0){
        line[idx] = 0;
        int pid = fork();
        if(pid == 0){
          // Build argv: base + line + NULL
          char *args[32];
          int ac = 0;
          for(int i = 0; i < bcnt && ac < 31; i++) args[ac++] = base[i];
          if(ac < 31) args[ac++] = line;
          args[ac] = 0;
          exec(cmd, args);
          fprintf(2, "xargs: exec failed\n");
          exit(1);
        } else if(pid > 0){
          wait(0);
        }
      }
      break;
    }
    if(ch == '\n'){
      line[idx] = 0;
      idx = 0;
      if(line[0] == 0) continue; // skip empty lines
      int pid = fork();
      if(pid == 0){
        char *args[32];
        int ac = 0;
        for(int i = 0; i < bcnt && ac < 31; i++) args[ac++] = base[i];
        if(ac < 31) args[ac++] = line;
        args[ac] = 0;
        exec(cmd, args);
        fprintf(2, "xargs: exec failed\n");
        exit(1);
      } else if(pid > 0){
        wait(0);
      } else {
        fprintf(2, "xargs: fork failed\n");
      }
    } else {
      if(idx + 1 < MAXLINE)
        line[idx++] = ch;
    }
  }

  exit(0);
}
