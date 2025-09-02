#include <stdint.h>
#include <stdbool.h>
#include "tm4c123gh6pm.h"

int main(void)
{
    SYSCTL_RCGC2_R |= 0x20;              // Enable clock to Port F
    GPIO_PORTF_LOCK_R = 0x4C4F434B;      // Unlock GPIOCR register
    GPIO_PORTF_CR_R   = 0x1F;            // Commit PF0-PF4
    GPIO_PORTF_DIR_R  = 0x0E;            // PF1-3 = output (LEDs), PF0 & PF4 = input (switches)
    GPIO_PORTF_DEN_R  = 0x1F;            // Enable digital PF0-PF4
    GPIO_PORTF_PUR_R  = 0x11;            // Enable pull-ups on PF0 & PF4

    uint8_t led_state = 0;

    while(1)
    {
        uint8_t SW2 = GPIO_PORTF_DATA_R & 0x01;  // PF0
        uint8_t SW1 = GPIO_PORTF_DATA_R & 0x10;  // PF4

        // If any switch is pressed
        if(SW1 == 0 || SW2 == 0)
        {
            if(led_state < 3)
                led_state++;

            else
                led_state = 1;

            // LED outputs
            if(led_state == 1)
                GPIO_PORTF_DATA_R = 0x02;   // Red LED

            if(led_state == 2)
                GPIO_PORTF_DATA_R = 0x08;   // Green LED

            if(led_state == 3)
                GPIO_PORTF_DATA_R = 0x04;   // Blue LED

            // Wait until switches are released
            while((GPIO_PORTF_DATA_R & 0x11) != 0x11);
        }
    }
}
