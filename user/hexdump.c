#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

char buf[64];
char hex[] = "0123456789abcdef";

int
main(int argc, char *argv[])
{
  if(argc != 3) {
    printf("Usage: hexdump N FILE\n"); exit(1);
  }

  int n = atoi(argv[1]);
  int fd = open(argv[2], O_RDONLY);

  if(fd < 0) {
    printf("Open error\n"); exit(1);
  }

  int got = 0;
  while(got < n){
    int want = n - got;

    if(want > (int)sizeof(buf)) {
      want = sizeof(buf);
    }

    int r = read(fd, buf, want);

    if(r < 0) {
      printf("Read error\n");
      exit(1);
    }

    if(r == 0) 
      break;
    
    for(int i = 0; i < r; i++){
      char b = buf[i];
      unsigned char high = b / 16;
      unsigned char low = b % 16;
      printf("%c%c ", hex[high], hex[low]);
    }
    got += r;
  }
  printf("\n");
  close(fd);
  exit(0);
}