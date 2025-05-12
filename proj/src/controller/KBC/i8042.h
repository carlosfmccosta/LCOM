#ifndef _LCOM_I8042_H_
#define _LCOM_I8042_H_

#include <lcom/lcf.h>

/** @defgroup i8042 i8042
 * @{
 *
 * Constants for programming the i8042 Keyboard and Mouse
 */

/* Mouse */
#define MS_ACKNOWLEDGE 0xFA
#define MS_NACKNOWLEDGE 0xFE
#define MS_ENABLE_REPORTING 0xF4
#define MS_DISABLE_REPORTING 0xF5
#define KBC_WRITE_TO_MS 0xD4


//https://www.eecg.utoronto.ca/~jayar/ece241_08F/AudioVideoCores/ps2/ps2.html

/* Status */
#define ST_OUTB   BIT(0)  /**<@brief 0: Output buffer empty, don't read yet. 1: Output buffer full, can be read. This bit is cleared when port 0x60 is read.*/
#define ST_INPB   BIT(1)  /**<@brief 0: Input buffer empty, can be written. 1: Input buffer full, don't write yet.*/
#define ST_SYSF   BIT(2)  /**<@brief Set to 0 after power on reset. Set to 1 after successful completion of the keyboard controller self-test (Basic Assurance Test, BAT).*/
#define ST_A2     BIT(3)  /**<@brief 0: Last write to input buffer was data (written via port 0x60). 1: Last write to input buffer was a command (written via port 0x64). (Address Line A2.)*/
#define ST_KEYL   BIT(4)  /**<@brief 0: Locked. 1: Not locked.*/
#define ST_AUXB   BIT(5)  /**<@brief  0: OK. 1: Timeout on transmission from keyboard controller to keyboard. This may indicate that no keyboard is present.*/
#define ST_TIM    BIT(6)  /**<@brief 0: OK. 1: Timeout on transmission from keyboard to keyboard controller. Possibly parity error (in which case both bits 6 and 7 are set).*/
#define ST_PARE   BIT(7)  /**<@brief 0: OK; 1: Parity error with last byte.*/

/* Command Byte Keyboard */
#define KBD_CMD_KIE   BIT(0)  /**<@brief 0: Output buffer empty, don't read yet. 1: Output buffer full, can be read. This bit is cleared when port 0x60 is read.*/
#define KBD_CMD_MIE   BIT(1)  /**<@brief 0: Input buffer empty, can be written. 1: Input buffer full, don't write yet.*/
#define KBD_CMD_SYSF  BIT(2)  /**<@brief Set to 0 after power on reset. Set to 1 after successful completion of the keyboard controller self-test (Basic Assurance Test, BAT).*/
#define KBD_CMD_IGNLK BIT(3)  /**<@brief 0: Last write to input buffer was data (written via port 0x60). 1: Last write to input buffer was a command (written via port 0x64). (Address Line A2.)*/
#define KBD_CMD_KE    BIT(4)  /**<@brief 0: Locked. 1: Not locked.*/
#define KBD_CMD_ME    BIT(5)  /**<@brief  0: OK. 1: Timeout on transmission from keyboard controller to keyboard. This may indicate that no keyboard is present.*/
#define KBD_CMD_XLATE BIT(6)  /**<@brief 0: No translation. 1: Translate keyboard scancodes*/
#define KBD_CMD_ZERO  BIT(7)  /**<@brief Always 0*/


/*https://aeb.win.tue.nl/linux/kbd/scancodes-11.html*/
/*https://aeb.win.tue.nl/linux/kbd/scancodes-10.html#translationtable*/
/*https://www.kernel.org/doc/html/v4.15/driver-api/usb/usb.html*/

/* Keyboard Controller */
#define KBD_IRQ 1             /**< @brief Keyboard IRQ line */
#define MOUSE_IRQ 12          /**< @brief Mouse IRQ line */

#define DELAY_US 20000        /**< @brief Keyboard delay: 20 miloseconds*/


/* Keyboard registers */
#define KBC_OUT_BUF 0x60      /**< @brief Keyboard Output Buffer*/

/* Keyboard control */
#define KBD_CMD_REG 0x64 /**< @brief Address to write all keyboard and mouse related commands*/

/* KBC Commands */
#define KBD_RD_CMD  0x20      /**< @brief Returns Command Byte*/
#define KBD_WRT_CMD 0x60      /**< @brief Receives Command Byte*/
#define CHECK_KBC   0xAA      /**< @brief Self test on KBC*/
/* Check KBC Commands Return*/
#define KBC_OK      0x55
#define KBC_ERROR   0xFC

/* Keyboard Interface */
#define CHECK_KBD_INT   0xAB  /**< @brief Checks keyboard Interface. Returns 0 if OK*/
#define DISABLE_KBD_INT 0xAD  /**< @brief Disable KBD Interface */
#define ENABLE_KBD_INT  0xAE  /**< @brief Enable KBD Interface */



/* Keyboard Keys */
#define ESC_KEY         0x81
#define BREAK_CODE_BIT  BIT(7)        /**< @brief Escape key*/
#define KEY_W   0x11
#define KEY_A   0x1E
#define KEY_S   0x1F
#define KEY_D   0x20

#define FIRST_BYTE_SCANCODE 0xE0 /**< @brief first*/

/**@}*/

#endif /* _LCOM_I8042_H */


