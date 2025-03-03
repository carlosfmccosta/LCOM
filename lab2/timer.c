#include <lcom/lcf.h>
#include <lcom/timer.h>

#include <stdint.h>

#include "i8254.h"

int (timer_set_frequency)(uint8_t timer, uint32_t freq) {
  uint16_t div =TIMER_FREQ/freq;
  uint8_t st;
  if(timer_get_conf(timer,&st)!=0) return 1;
  uint8_t newctrlwrd=(timer<<6)| TIMER_LSB_MSB | (st & 0x0F);
  if (sys_outb(TIMER_CTRL, newctrlwrd) != OK) return 1;
  uint8_t lsb,msb;
  if(util_get_LSB(div,&lsb)!=0) return 1;
  if(util_get_MSB(div,&msb)!=0) return 1;
  if (sys_outb(TIMER_0 + timer, lsb) != OK) return 1;
  if (sys_outb(TIMER_0 + timer, msb) != OK) return 1;

  return 0;
}

int (timer_subscribe_int)(uint8_t *bit_no) {
    /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

int (timer_unsubscribe_int)() {
  /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

void (timer_int_handler)() {
  /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);
}

int (timer_get_conf)(uint8_t timer, uint8_t *st) {
  if(timer>2 || timer<0) return 1;
  uint8_t rbcommand= TIMER_RB_CMD | TIMER_RB_COUNT_ | TIMER_RB_SEL(timer);
  if(sys_outb(TIMER_CTRL,rbcommand)!=0) return 1;
  if(util_sys_inb(TIMER_0+timer,st)!=0) return 1;

  return 0;
}

int (timer_display_conf)(uint8_t timer, uint8_t st,
                        enum timer_status_field field) {
    union timer_status_field_val val;
    switch(field){
      case tsf_all:
      val.byte=st;
      break;
      case tsf_initial:
      switch((st & (BIT(4) | BIT(5)))>>4){
        case 1:
        val.in_mode=LSB_only;
        break;
        case 2:
        val.in_mode=MSB_only;
        break;
        case 3:
        val.in_mode=MSB_after_LSB;
        break;
        default:
        val.in_mode=INVAL_val;
        break;
      }
      break;
      case tsf_mode:
      val.count_mode=((st & (BIT(1) | BIT(2) | BIT(3))) >> 1);
      break;
      case tsf_base:
      val.bcd=st & 0x01;
      break;
      default:
      return 1;
    }
    if(timer_print_config(timer,field,val)!=0) return 1;
  

  return 0;
}
