#ifndef _LCOM_I8042_H_
#define _LCOM_I8042_H_

#include <lcom/lcf.h>

/** @defgroup i8042 i8042
 * @{
 *
 * Constants for programming the i8042 Keyboard.
 */

#define KBD_IRQ 1 /**< @brief Keyboard IRQ line */

#define DELAY_US 20000 /**< @brief Keyboard delay: 20 miloseconds*/


/* Keyboard registers */
#define KBC_OUT_BUF 0x60 /**< @brief Keyboard Output Buffer*/

/* Keyboard control */
#define KBD_CMD_WRT_ADDR 0x64 /**< @brief Address to write all keyboard related commands*/

/* KBC Commands */
#define KBD_RD_CMD 0x20     /**< @brief Returns Command Byte*/
#define KBD_WRT_CMD 0x60    /**< @brief Receives Command Byte*/
#define CHECK_KBC 0xAA      /**< @brief Self test on KBC*/
/* Check KBC Commands Return*/
#define KBC_OK 0x55
#define KBC_ERROR 0xFC

/* Keyboard Interface */
#define CHECK_KBD_INT 0xAB    /**< @brief Checks keyboard Interface. Returns 0 if OK*/
#define DISABLE_KBD_INT 0xAD  /**< @brief Disable KBD Interface */
#define ENABLE_KBD_INT 0xAE   /**< @brief Enable KBD Interface */


/* Keyboard Status */
#define OBF      BIT(0) /* 0 means empty,1 means full*/
#define IBF      BIT(1) /* 0 means empty,1 means full*/
#define SYS      BIT(2) /* 0 after a power-on reset,may be set to 0 or 1 by writting to the system flag in the command byte of the keyboard controller */
#define A2       BIT(3) /* 0: Data byte OR 1:Command byte*/
#define INH      BIT(4) /* 0: Keyboard Inhibited OR 1: Keyboard NOT Inhibited*/
#define AUX      BIT(5) /* Mouse data, 1 if transit time out error*/
#define TIMEOUT  BIT(6) /* 1 if Receive time out error*/
#define PARITY   BIT(7) /* 1 if error (even parity)*/



/* Keyboard Keys */
#define ESC_KEY 0x81 /**< @brief Escape key*/
#define FIRST_BYTE_SCANCODE 0xE0

/**@}*/

#endif /* _LCOM_I8042_H */

