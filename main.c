    #include <stdint.h>
    #include <stdbool.h>
    #include "tm4c123gh6pm.h"


    #define LED     1   // PF1 = Red LED
    #define SW      4   // PF4 = Switch SW1
    #define SET_BIT(REG, BIT)     ((REG) |=  (1U << (BIT)))
    #define CLEAR_BIT(REG, BIT)   ((REG) &= ~(1U << (BIT)))

    int main(void)
    {
    SYSCTL_RCGC2_R |= 0x20;              // Enable clock to Port F
    GPIO_PORTF_LOCK_R = 0x4C4F434B;      // Unlock GPIOCR register
    GPIO_PORTF_CR_R   = 0x1F;            // Commit PF0-PF4
    CLEAR_BIT(GPIO_PORTF_DIR_R, SW);   // PF4 as input
    SET_BIT(GPIO_PORTF_DIR_R, LED);    // PF1 as output
    SET_BIT(GPIO_PORTF_DEN_R, SW);     // Enable digital on PF4
    SET_BIT(GPIO_PORTF_DEN_R, LED);    // Enable digital on PF1
    SET_BIT(GPIO_PORTF_PUR_R, SW);     // Enable pull-up on PF4 (switch)

    while(1)
    {

        if((GPIO_PORTF_DATA_R & (1U << SW)) == 0)
            SET_BIT(GPIO_PORTF_DATA_R, LED);     // LED ON
        else
            CLEAR_BIT(GPIO_PORTF_DATA_R, LED);   // LED OFF
    }
    }

