#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "kernel/param.h"

int exec_mode = 0;
int exec_argc = 0;
char *exec_argv[MAXARG];

void run_exec(char* path) {
  int pid = fork();
  if (pid < 0) {
    fprintf(2, "find: fork failed\n");
    return;
  }

  if (pid == 0) {
    char *argv[MAXARG];
    for (int i = 0; i < exec_argc; i++) {
      argv[i] = exec_argv[i];
    }
    argv[exec_argc] = path;
    argv[exec_argc + 1] = 0;
    exec(argv[0], argv);
    fprintf(2, "find: exec failed\n");
    exit(1);
  }
  wait(0);
}

void find(char *path, char *name)
{
  int fd = open(path, 0);
  if(fd < 0){
    fprintf(2, "find: cannot open %s\n", path);
    return;
  }

  struct stat st;
  if(fstat(fd, &st) < 0){ 
    fprintf(2, "find: cannot stat %s\n", path);
    close(fd);
    return;
  }

  switch(st.type){
  case T_DEVICE:
  case T_FILE:
    // if(strcmp(path, name) == 0)
    //   printf("%s\n", path);
    break;
  case T_DIR:
    {
      struct dirent de;
      while(read(fd, &de, sizeof(de)) == sizeof(de)){
        if (de.inum == 0)
          continue;
        if(strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
          continue;
        char buf[512];
        int n = strlen(path);
        if(n + 1 + DIRSIZ + 1 > sizeof(buf)){
          fprintf(2, "find: path too long\n");
          continue;
        }
        memmove(buf, path, n);
        buf[n] = '/';
        memmove(buf+n+1, de.name, DIRSIZ);
        buf[n+1+DIRSIZ] = 0;
        if (strcmp(de.name, name) == 0)
        {
          if (exec_mode) {
            run_exec(buf);
          } else {
            printf("%s\n", buf);
          }
        }
        find(buf, name);
      }
    }
    break;
  }
  close(fd);
}

int
main(int argc, char *argv[])
{
  if(argc < 3){
    fprintf(2, "Usage: find path name\n");
    exit(1);
  }

  if (argc > 5 && strcmp(argv[3], "-exec") == 0) {
    exec_mode = 1;
    exec_argc = argc - 4;
    for (int i = 0; i < exec_argc; i++) {
      exec_argv[i] = argv[i + 4];
    }
    exec_argv[exec_argc] = 0;
  }

  find(argv[1], argv[2]);
}