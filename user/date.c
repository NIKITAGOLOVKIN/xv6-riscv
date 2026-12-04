#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fcntl.h"

static int
is_leap(int y)
{
  return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int
main(void)
{
  uint64 ns;
  int fd = open("rtc", O_RDONLY);
  if(fd < 0){ printf("date: cannot open rtc\n"); exit(1); }
  if(read(fd, &ns, 8) != 8){ printf("date: read error\n"); exit(1); }
  close(fd);

  uint64 sec  = ns / 1000000000ULL;
  uint64 frac = ns % 1000000000ULL;

  int days = sec / 86400;
  int rem  = sec % 86400;
  int hour = rem / 3600;
  int min  = (rem % 3600) / 60;
  int s    = rem % 60;

  int year = 1970;
  for(;;){
    int ydays = is_leap(year) ? 366 : 365;
    if(days < ydays) break;
    days -= ydays;
    year++;
  }
  int mdays[] = {31,28,31,30,31,30,31,31,30,31,30,31};
  if(is_leap(year)) mdays[1] = 29;
  int month = 0;
  while(days >= mdays[month]){
    days -= mdays[month];
    month++;
  }
  int day = days + 1;
  month += 1;

  printf("%02d.%02d.%04d %02d:%02d:%02d.%03d%03d%03d\n",
         day, month, year, hour, min, s,
         (int)(frac/1000000), (int)((frac/1000)%1000), (int)(frac%1000));
  exit(0);
}