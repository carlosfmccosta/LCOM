#include <lcom/lcf.h>
#include "video_gr.h"

static void *video_mem; /* Address to which VRAM is mapped */
static unsigned hres; /* Frame horizontal resolution */
static unsigned vres; /* Frame vertical resolution */
static unsigned bytes_per_pixel;
static unsigned bits_per_pixel;

enum color_mode c_mode;
uint8_t redMaskSize;         /* size of direct color red mask in bits */
uint8_t redFieldPosition;    /* bit position of lsb of red mask */
uint8_t greenMaskSize;       /* size of direct color green mask in bits */
uint8_t greenFieldPosition;  /* bit position of lsb of green mask */
uint8_t blueMaskSize;        /* size of direct color blue mask in bits */
uint8_t blueFieldPosition;   /* bit position of lsb of blue mask */

extern uint8_t scan_code;

void* (vg_init)(uint16_t mode) {
  reg86_t r86;

  vbe_mode_info_t vmi_p;
  vbe_get_mode_info(mode, &vmi_p);

  struct minix_mem_range mr;
  unsigned int vram_base;  /* VRAM's physical addresss */
  unsigned int vram_size;  /* VRAM's size, but you can use the frame-buffer size, instead */
  int r;	

  //Set number of bits per pixel and bytes_per_pixel
  bytes_per_pixel = (vmi_p.BitsPerPixel+7)/8;
  bits_per_pixel = vmi_p.BitsPerPixel;

  /* Use VBE function 0x01 to initialize vram_base and vram_size */
  vram_base = vmi_p.PhysBasePtr;
  vram_size = vmi_p.XResolution * vmi_p.YResolution * bytes_per_pixel;

  //Get the resolution
  hres = vmi_p.XResolution;
  vres = vmi_p.YResolution;

  //Get the color mode
  switch (bytes_per_pixel) {
    case 1:
      c_mode = INDEXED;
      break;
    default:
      c_mode = DIRECT;
      redMaskSize = vmi_p.RedMaskSize;
      redFieldPosition = vmi_p.RedFieldPosition;
      greenMaskSize = vmi_p.GreenMaskSize;
      greenFieldPosition = vmi_p.GreenFieldPosition;
      blueMaskSize = vmi_p.BlueMaskSize;
      blueFieldPosition = vmi_p.BlueFieldPosition;
      break;
  }

  /* Allow memory mapping */
  mr.mr_base = (phys_bytes) vram_base;	
  mr.mr_limit = mr.mr_base + vram_size;  

  if( OK != (r = sys_privctl(SELF, SYS_PRIV_ADD_MEM, &mr))) {
    panic("sys_privctl (ADD_MEM) failed: %d\n", r);
  }

  /* Map memory */
  video_mem = vm_map_phys(SELF, (void *)mr.mr_base, vram_size);

  if(video_mem == MAP_FAILED) {
    panic("Couldn't map video memory\n");
  }

  /* Specify the appropriate register values */
  memset(&r86, 0, sizeof(r86));	/* zero the structure */

  r86.intno = 0x10; 
  r86.ax = 0x4F02;    
  r86.bx = (1<<14)|mode;   
  
  /* Make the BIOS call */
  if( sys_int86(&r86) != OK ) {
    printf("\tvg_exit(): sys_int86() failed \n");
    return NULL;
  }

  return video_mem;
}

int (vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color) {
  uint8_t *ptr;
  ptr = video_mem;

  if (x >= hres || y >= vres) {
    printf("Error: x and y out of range\n");
    return 1;
  }

  ptr = (ptr + (y * hres + x) * bytes_per_pixel);
  memcpy(ptr, &color, bytes_per_pixel);

  return 0;
}

int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color) {
  if (x+len > hres) {
    printf("Error: len is too big\n");
    return 1;
  }

  uint16_t dx = 0;
  while(dx < len) {
    if (vg_draw_pixel(x+dx, y, color)) {
      printf("Error: x and y out of range\n");
      return 1;
    }
    dx++;
  }
  return 0;
}

int(vg_draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color) {
  int dy = 0;

  while(dy < height) {
    if (vg_draw_hline(x, y+dy, width, color)) {
      printf("Error: drawing line\n");
      return 1;
    }
    dy++;
  }
  return 0;
}

int (vg_draw_rectangles)(uint8_t no_rectangles, uint32_t first, uint8_t step) {
  uint16_t width = hres / no_rectangles;
  uint16_t heigth = vres / no_rectangles;
  
  if (c_mode == DIRECT) {
    uint8_t f_red = ((first >> redFieldPosition) << (32 - redMaskSize)) >> (32 - redMaskSize);
    uint8_t f_green = ((first >> greenFieldPosition) << (32 - greenMaskSize)) >> (32 - greenMaskSize);
    uint8_t f_blue = ((first >> blueFieldPosition) << (32 - blueMaskSize)) >> (32 - blueMaskSize);

    for (int row = 0; row < no_rectangles; row++) {
      for (int col = 0; col < no_rectangles; col++) {
        uint8_t red = (f_red + col * step) % (1 << redMaskSize);
	      uint8_t green = (f_green + row * step) % (1 << greenMaskSize);
	      uint8_t blue = (f_blue + (col + row) * step) % (1 << blueMaskSize);

        int32_t color = (red << redFieldPosition) | (blue << blueFieldPosition) | (green << greenFieldPosition);
        if (vg_draw_rectangle(col*width, row*heigth, width, heigth, color)) {
          printf("Error drawing rectangles.\n");
          return 1;
        }
      }
    }

  } else if (c_mode == INDEXED) {
    for (int row = 0; row < no_rectangles; row++) {
      for (int col = 0; col < no_rectangles; col++) {
        int32_t color = (first + (row * no_rectangles + col) * step) % (1 << bits_per_pixel);

        if (vg_draw_rectangle(col*width, row*heigth, width, heigth, color)) {
          printf("Error drawing rectangles.\n");
          return 1;
        }
      }
    }
  } else {
    printf("Error\n");
    return 1;
  }
  return 0;
}

int (draw_xpm)(xpm_image_t img, uint16_t x, uint16_t y) {
  int dy = y;
  int dx = x;
  uint8_t *bytes = img.bytes;
  int size = (int)(x + img.width - bytes_per_pixel);
  
  for (int i = 0; i < (int)img.size; i++) {
    if (vg_draw_pixel(dx, dy, *(bytes))) {
      return 1;
    }

    if (dx == size) {
      dx = x;
      dy += bytes_per_pixel;
    } else {
      dx += bytes_per_pixel;
    }
    bytes++;
  }
  return 0;
}

int (loop_keyboard)() {
  int ipc_status;
  message msg;

  u_int8_t bit_no = 5;
  int irq_set = BIT(bit_no);

  bool first = true;
  int size = 1;

  uint8_t bytes[2];

  if (kbd_subscribe_int(&bit_no)!=0) {
    return 1;
  }

  while(!(bytes[0] == ESC_KEY  && size == 1)) {
    int r = driver_receive(ANY, &msg, &ipc_status);

    if (r != 0) {
      printf("driver_receive failed with: %d", r);
      continue;
    }
    
    //receive notifications
    if(is_ipc_notify(ipc_status)) { /* received notification */
      switch(_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:  /* hardware interrupt notification */
          if (msg.m_notify.interrupts & irq_set) { /* subscribed interrupt */
            kbd_int_handler(); //call interrupt handler
            if (first) {
              bytes[0] = get_scan_code(); //store first byte
              //check if it is a 2 byte scan code
              size = kbd_code_size(get_scan_code());
              first = false;
            } else {
              if (size == 2) {
                bytes[1] = get_scan_code();
              }
              first = true;
            }
          }
          break;
        default:
          break; /* no other notifications expected: do nothing */
      }
    }
  }
  if (kbd_unsubscribe_int() != 0) {
    return 1;
  } 
  return 0;
}

unsigned int get_hres() { return hres; }
unsigned int get_vres() { return vres; }
unsigned int get_bytes_per_pixel() { return bytes_per_pixel; }
