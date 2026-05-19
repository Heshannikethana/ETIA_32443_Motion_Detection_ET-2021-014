#include <avr/io.h>
#include <util/delay.h>

#define LED_STATUS   PB5
#define LED_ALERT1   PB0
#define LED_ALERT2   PB1
#define PIR_SENSOR   PD2

void init_system(void)
{
    DDRB |= (1 << LED_STATUS);
    DDRB |= (1 << LED_ALERT1);
    DDRB |= (1 << LED_ALERT2);

    
    DDRD &= ~(1 << PIR_SENSOR);
}

void blink_status_led(void)
{
    PORTB ^= (1 << LED_STATUS);
    _delay_ms(500);
}

void motion_alert(void)
{
    PORTB |= (1 << LED_ALERT1);
    PORTB |= (1 << LED_ALERT2);

    _delay_ms(5000);

    PORTB &= ~(1 << LED_ALERT1);
    PORTB &= ~(1 << LED_ALERT2);
}

int main(void)
{
    init_system();

    _delay_ms(30000);

    while (1)
    {
        blink_status_led();

        if (PIND & (1 << PIR_SENSOR))
        {
            motion_alert();
        }
    }
}