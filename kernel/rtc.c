#include "types.h"
#include "param.h"
#include "spinlock.h"
#include "sleeplock.h"
#include "riscv.h"
#include "defs.h"
#include "fs.h"
#include "file.h"
#include "memlayout.h"

#define RTC_LOW  0
#define RTC_HIGH 4

static struct spinlock rtc_lock;

static uint32
rtc_read_reg(int reg)
{
  return *(volatile uint32 *)(RTC0 + reg);
}

static uint64
rtc_get_ns(void)
{
  uint32 low, high;
  acquire(&rtc_lock);
  low  = rtc_read_reg(RTC_LOW);
  high = rtc_read_reg(RTC_HIGH);
  release(&rtc_lock);
  return ((uint64)high << 32) | low;
}

static int
rtcread(int minor, int user_dst, uint64 dst, int n)
{
  uint64 val;

  if(minor != MINOR_RTC)
    return -1;
  if(n != sizeof(uint64))
    return -1;

  val = rtc_get_ns();
  if(either_copyout(user_dst, dst, &val, sizeof(val)) < 0)
    return -1;
  return sizeof(uint64);
}

static int
rtcwrite(int minor, int user_src, uint64 src, int n)
{
  return -1;  
}

void
rtcinit(void)
{
  initlock(&rtc_lock, "rtc");
  devsw[RTC].read  = rtcread;
  devsw[RTC].write = rtcwrite;
}