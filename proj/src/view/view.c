#include "view.h"
#include "model/player.h"
#include "model/sprite.h"

int draw_timer(uint8_t hours, uint8_t minutes, uint8_t seconds, uint16_t x, uint16_t y) {
    const uint8_t digit_width = 6; 
    sprite_t *digit_sprites[8]; 
    
    // Hours
    digit_sprites[0] = create_sprite(hours/10 == 0 ? zero : 
                                   hours/10 == 1 ? um :
                                   hours/10 == 2 ? dois :
                                   hours/10 == 3 ? tres :
                                   hours/10 == 4 ? quatro :
                                   hours/10 == 5 ? cinco :
                                   hours/10 == 6 ? seis :
                                   hours/10 == 7 ? sete :
                                   hours/10 == 8 ? oito : nove, x, y);
    
    digit_sprites[1] = create_sprite(hours%10 == 0 ? zero : 
                                   hours%10 == 1 ? um :
                                   hours%10 == 2 ? dois :
                                   hours%10 == 3 ? tres :
                                   hours%10 == 4 ? quatro :
                                   hours%10 == 5 ? cinco :
                                   hours%10 == 6 ? seis :
                                   hours%10 == 7 ? sete :
                                   hours%10 == 8 ? oito : nove, x + digit_width, y);
    
    // Colon
    digit_sprites[2] = create_sprite(pontos, x + 2*digit_width, y);
    
    // Minutes
    digit_sprites[3] = create_sprite(minutes/10 == 0 ? zero : 
                                    minutes/10 == 1 ? um :
                                    minutes/10 == 2 ? dois :
                                    minutes/10 == 3 ? tres :
                                    minutes/10 == 4 ? quatro :
                                    minutes/10 == 5 ? cinco :
                                    minutes/10 == 6 ? seis :
                                    minutes/10 == 7 ? sete :
                                    minutes/10 == 8 ? oito : nove, x + 3*digit_width, y);
    
    digit_sprites[4] = create_sprite(minutes%10 == 0 ? zero : 
                                    minutes%10 == 1 ? um :
                                    minutes%10 == 2 ? dois :
                                    minutes%10 == 3 ? tres :
                                    minutes%10 == 4 ? quatro :
                                    minutes%10 == 5 ? cinco :
                                    minutes%10 == 6 ? seis :
                                    minutes%10 == 7 ? sete :
                                    minutes%10 == 8 ? oito : nove, x + 4*digit_width, y);
    
    // Colon
    digit_sprites[5] = create_sprite(pontos, x + 5*digit_width, y);
    
    // Seconds
    digit_sprites[6] = create_sprite(seconds/10 == 0 ? zero : 
                                    seconds/10 == 1 ? um :
                                    seconds/10 == 2 ? dois :
                                    seconds/10 == 3 ? tres :
                                    seconds/10 == 4 ? quatro :
                                    seconds/10 == 5 ? cinco :
                                    seconds/10 == 6 ? seis :
                                    seconds/10 == 7 ? sete :
                                    seconds/10 == 8 ? oito : nove, x + 6*digit_width, y);
    
    digit_sprites[7] = create_sprite(seconds%10 == 0 ? zero : 
                                    seconds%10 == 1 ? um :
                                    seconds%10 == 2 ? dois :
                                    seconds%10 == 3 ? tres :
                                    seconds%10 == 4 ? quatro :
                                    seconds%10 == 5 ? cinco :
                                    seconds%10 == 6 ? seis :
                                    seconds%10 == 7 ? sete :
                                    seconds%10 == 8 ? oito : nove, x + 7*digit_width, y);

    
    for (int i = 0; i < 8; i++) {
        if (digit_sprites[i] == NULL) {
            for (int j = 0; j < i; j++) {
                destroy_sprite(digit_sprites[j]);
            }
            return 1;
        }
    }

    for (int i = 0; i < 8; i++) {
        draw_sprite(digit_sprites[i]);
    }

    for (int i = 0; i < 8; i++) {
        destroy_sprite(digit_sprites[i]);
    }

    return 0;
}
