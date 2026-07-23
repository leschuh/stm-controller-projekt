#include <stm32f4xx.h>

// Definition der Blinkgeschwindigkeiten (in Millisekunden)
#define BLINK_SLOW 500
#define BLINK_MEDIUM 250
#define BLINK_FAST 100
#define BLINK_ON 1
#define BLINK_OFF 0

// Zustandsvariablen
volatile uint32_t blink_speed = BLINK_OFF; // Aktuelle Blinkgeschwindigkeit
volatile int button_pressed = 0;           // Flag für Taster-Entprellung

// Funktion zur Initialisierung der GPIOs
void GPIO_Init(void)
{
    RCC->AHB1ENR |= (1 << 0);  // GPIOA aktivieren (LED auf PA5)
    RCC->AHB1ENR |= (1 << 2);  // GPIOC aktivieren (Taster auf PC13)
    
    GPIOA->MODER |= (1 << 10);  // PA5 als Output
    GPIOA->OTYPER &= ~(1 << 5); // Push-Pull
    GPIOA->OSPEEDR |= (1 << 10); // High Speed
    GPIOA->PUPDR &= ~(3 << 10);  // Kein Pull-Up/Pull-Down
    
    GPIOC->MODER &= ~(3 << 26); // PC13 als Input
    GPIOC->PUPDR |= (1 << 26);  // Pull-Down aktivieren
}

// Funktion zur Initialisierung des externen Interrupts für den Taster
void EXTI_Init(void)
{
    RCC->APB2ENR |= (1 << 14);  // SYSCFG Clock aktivieren
    
    SYSCFG->EXTICR[3] |= (2 << 4);  // EXTI13 mit Port C verbinden
    EXTI->IMR |= (1 << 13);         // Interrupt für EXTI13 aktivieren
    EXTI->FTSR |= (1 << 13);        // Falling Edge Trigger aktivieren (Taster gedrückt)

    NVIC_EnableIRQ(EXTI15_10_IRQn); // EXTI15_10 IRQ aktivieren
    NVIC_SetPriority(EXTI15_10_IRQn, 1); // Priorität setzen
}

// Timer für LED-Blinken initialisieren
void Timer_Init(void)
{
    RCC->APB1ENR |= (1 << 0);  // TIM2 Clock aktivieren

    TIM2->PSC = 16000 - 1;     // Prescaler: 16 MHz / 16000 = 1 kHz
    TIM2->ARR = BLINK_SLOW;    // Standardmäßig langsames Blinken
    TIM2->DIER |= (1 << 0);    // Update Interrupt aktivieren
    TIM2->CR1 |= (1 << 0);     // Timer starten

    NVIC_EnableIRQ(TIM2_IRQn); // TIM2 IRQ aktivieren
    NVIC_SetPriority(TIM2_IRQn, 2); // Priorität setzen
}

// Software-Entprellung: Kurze Wartezeit, um Mehrfachauslösungen zu vermeiden
void debounce_delay(void)
{
    for (volatile int i = 0; i < 100000; i++);
}

// Hauptprogramm
int main(void)
{
    GPIO_Init();   // GPIOs initialisieren
    EXTI_Init();   // EXTI für Taster konfigurieren
    Timer_Init();  // Timer für LED konfigurieren
    
    while (1)
    {
        // Hauptschleife bleibt leer (Interrupt-gesteuert)
    }
}

// EXTI Interrupt-Handler für den Taster
void EXTI15_10_IRQHandler(void)
{
    if (EXTI->PR & (1 << 13)) // Prüfen, ob EXTI13 ausgelöst wurde
    {
        debounce_delay(); // Entprellung

        if ((GPIOC->IDR & (1 << 13)) == 0) // Prüfe erneut, ob der Taster noch gedrückt ist
        {
            // Button-Zustand umschalten
            button_pressed = 1;   // Flag setzen, um Verarbeitung im Timer vorzunehmen

            // Blinkgeschwindigkeit ändern mit vollem Zyklus (nach "AUS" wieder langsam)
            if (blink_speed == BLINK_OFF)
            {
                blink_speed = BLINK_SLOW;  // Start: Langsames Blinken
            }
            else if (blink_speed == BLINK_SLOW)
            {
                blink_speed = BLINK_MEDIUM; // Mittleres Blinken
            }
            else if (blink_speed == BLINK_MEDIUM)
            {
                blink_speed = BLINK_FAST; // Schnelles Blinken
            }
            else if (blink_speed == BLINK_FAST)
            {
                blink_speed = BLINK_ON; // LED dauerhaft an
                GPIOA->ODR |= (1 << 5); // LED sofort einschalten
            }
            else if (blink_speed == BLINK_ON)
            {
                blink_speed = BLINK_OFF; // LED aus
                GPIOA->ODR &= ~(1 << 5); // LED sofort ausschalten
            }

            // Timer an die neue Geschwindigkeit anpassen (außer bei Dauerlicht)
            if (blink_speed != BLINK_ON)
            {
                TIM2->ARR = blink_speed;
            }
        }

        EXTI->PR |= (1 << 13); // Interrupt-Flag zurücksetzen
    }
}

// TIM2 Interrupt-Handler für das Blinken der LED
void TIM2_IRQHandler(void)
{
    if (TIM2->SR & (1 << 0))  // Prüfen, ob Update Interrupt ausgelöst wurde
    {
        TIM2->SR &= ~(1 << 0); // Interrupt-Flag zurücksetzen

        if (blink_speed != BLINK_OFF && blink_speed != BLINK_ON)
        {
            GPIOA->ODR ^= (1 << 5); // LED-Zustand toggeln
        }
    }
}
