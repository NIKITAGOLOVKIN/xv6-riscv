#include "types.h"
#include "param.h"
#include "spinlock.h"
#include "sleeplock.h"
#include "riscv.h"
#include "defs.h"
#include "fs.h"
#include "file.h"

static struct spinlock nullstat_lock;
static uint64 nullstat_count;

static int
pseudoread(int minor, int user_dst, uint64 dst, int n)
{
  if(n < 0)
    return -1;

  switch(minor){
  case MINOR_NULL:
    return 0;

  case MINOR_ZERO: {
    char zeros[64];
    memset(zeros, 0, sizeof(zeros));
    int tot = 0;
    while(tot < n){
      int m = n - tot;
      if(m > (int)sizeof(zeros))
        m = sizeof(zeros);
      if(either_copyout(user_dst, dst + tot, zeros, m) < 0)
        break;
      tot += m;
    }
    return tot;
  }

    case MINOR_NULLSTAT: {
    if(n != (int)sizeof(uint64))
      return -1;
    uint64 v;
    acquire(&nullstat_lock);
    v = nullstat_count;
    release(&nullstat_lock);
    if(either_copyout(user_dst, dst, &v, sizeof(v)) < 0)
      return -1;
    return sizeof(uint64);
  }

  default:
    return -1;
  }
}

static int
pseudowrite(int minor, int user_src, uint64 src, int n)
{
  if(n < 0)
    return -1;

  switch(minor){
  case MINOR_NULL:
    return n;

  case MINOR_NULLSTAT:
    acquire(&nullstat_lock);
    nullstat_count += n;
    release(&nullstat_lock);
    return n;

  case MINOR_ZERO:
  default:
    return -1;
  }
}

void
pseudoinit(void)
{
  initlock(&nullstat_lock, "nullstat");
  nullstat_count = 0;
  devsw[PSEUDO].read  = pseudoread;
  devsw[PSEUDO].write = pseudowrite;
}