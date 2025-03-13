#ifndef _LCOM_I8042_H_
#define _LCOM_I8042_H_

#include <lcom/lcf.h>

/** @defgroup i8042 i8042
 * @{
 *
 * Constants for programming the i8042 Keyboard. 
 */

 // Status Register 

#define OBF      BIT(0) /* 0 means empty,1 means full*/
#define IBF      BIT(1) /* 0 means empty,1 means full*/
#define SYS      BIT(2) /* 0 after a power-on reset,may be set to 0 or 1 by writting to the system flag in the command byte of the keyboard controller */
#define A2       BIT(3) /* 0: Data byte OR 1:Command byte*/
#define INH      BIT(4) /* 0: Keyboard Inhibited OR 1: Keyboard NOT Inhibited*/
#define AUX      BIT(5) /* Mouse data, 1 if transit time out error*/
#define TIMEOUT  BIT(6) /* 1 if Receive time out error*/
#define PARITY   BIT(7) /* 1 if error (even parity)*/

