#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "user/user.h"

static char*
basename(char *path)
{
  char *p = path + strlen(path);
  while(p >= path && *p != '/') p--;
  return p + 1;
}

static void
find(char *path, char *name)
{
  int fd;
  struct stat st;

  if((fd = open(path, 0)) < 0){
    return;
  }
  if(fstat(fd, &st) < 0){
    close(fd);
    return;
  }

  if(st.type == T_FILE){
    char *base = basename(path);
    if(strcmp(base, name) == 0){
      printf("%s\n", path);
    }
  } else if(st.type == T_DIR){
    char buf[512];
    struct dirent de;
    int len = strlen(path);
    if(len + 1 + DIRSIZ + 1 > sizeof(buf)){
      close(fd);
      return;
    }
    strcpy(buf, path);
    char *p = buf + len;
    if(len == 0 || buf[len-1] != '/'){
      *p++ = '/';
    }
    while(read(fd, &de, sizeof(de)) == sizeof(de)){
      if(de.inum == 0) continue;
      if(strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
        continue;
      memmove(p, de.name, DIRSIZ);
      p[DIRSIZ] = 0;
      // Trim trailing spaces from fixed-size name
      for(int i = strlen(buf)-1; i >= 0 && buf[i] == ' '; i--) buf[i] = 0;

      // Recurse or match file
      int cfd = open(buf, 0);
      if(cfd < 0) continue;
      struct stat cst;
      if(fstat(cfd, &cst) == 0){
        if(cst.type == T_DIR){
          find(buf, name);
        } else if(cst.type == T_FILE){
          char *b = basename(buf);
          if(strcmp(b, name) == 0){
            printf("%s\n", buf);
          }
        }
      }
      close(cfd);
    }
  }
  close(fd);
}

int
main(int argc, char *argv[])
{
  if(argc != 3){
    fprintf(2, "Usage: find <path> <name>\n");
    exit(1);
  }
  find(argv[1], argv[2]);
  exit(0);
}
