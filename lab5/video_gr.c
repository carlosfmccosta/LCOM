#include <lcom/lcf.h>
#include <video_gr.h>
#include <keyboard.h>

static void *video_mem; /* Address to which VRAM is mapped */
static unsigned hres; /* Frame horizontal resolution */
static unsigned vres; /* Frame vertical resolution */
static unsigned bytes_per_pixel;

extern uint8_t scan_code;

void* (vg_init)(uint16_t mode) {
  reg86_t r86;

  vbe_mode_info_t vmi_p;
  vbe_get_mode_info(mode, &vmi_p);

  struct minix_mem_range mr;
  unsigned int vram_base;  /* VRAM's physical addresss */
  unsigned int vram_size;  /* VRAM's size, but you can use the frame-buffer size, instead */
  int r;	

  //Set number of bits per pixel
  bytes_per_pixel = (vmi_p.BitsPerPixel+7)/8;

  /* Use VBE function 0x01 to initialize vram_base and vram_size */
  vram_base = vmi_p.PhysBasePtr;
  vram_size = vmi_p.XResolution * vmi_p.YResolution * bytes_per_pixel;

  //Get the resolution
  hres = vmi_p.XResolution;
  vres = vmi_p.YResolution;

  /* Allow memory mapping */
  mr.mr_base = (phys_bytes) vram_base;	
  mr.mr_limit = mr.mr_base + vram_size;  

  if( OK != (r = sys_privctl(SELF, SYS_PRIV_ADD_MEM, &mr))) {
    panic("sys_privctl (ADD_MEM) failed: %d\n", r);
  }

  /* Map memory */
  video_mem = vm_map_phys(SELF, (void *)mr.mr_base, vram_size);

  if(video_mem == MAP_FAILED) {
    panic("couldn't map video memory");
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
  if (x > len) {
    printf("Error: x out of range\n");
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

  while(scan_code != ESC_KEY) {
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
              bytes[0] = scan_code; //store first byte
              //check if it is a 2 byte scan code
              size = kbd_code_size(scan_code);
              first = false;
            }
            if (size == 2 && !first) {
              bytes[1] = scan_code;
            } else {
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
