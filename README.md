# STM32F411 Controller-Projekt: Interrupt-gesteuerte LED-Blinkersteuerung

Dieses Projekt implementiert eine interrupt-gesteuerte Steuerung der Board-LED auf einem STM32F411-Mikrocontroller (z. B. auf einem **STM32 Nucleo-F411RE** Board). Über den integrierten Benutzer-Taster lässt sich die Blinkgeschwindigkeit der LED in verschiedenen Stufen umschalten.

## Hardware-Komponenten & Zuweisung
* **Mikrocontroller:** STM32F411xE
* **User-LED:** Verbunden mit Pin **PA5** (Port A, Pin 5)
* **User-Taster:** Verbunden mit Pin **PC13** (Port C, Pin 13)

## Funktionsweise & Features
1. **Interrupt-Steuerung (EXTI):** Der Taster an Pin `PC13` ist mit einem externen Interrupt (`EXTI13`) verbunden. Ein Druck auf den Taster löst den Handler `EXTI15_10_IRQHandler` aus.
2. **Entprellung (Software Debounce):** Um Fehlfunktionen durch Tastenprellen zu minimieren, wird im Interrupt-Handler eine Software-Entprellung durchgeführt.
3. **Timer-basiertes Blinken (TIM2):** Die Steuerung der LED erfolgt über den Hardware-Timer `TIM2` und dessen Update-Interrupt. Die Hauptschleife `while(1)` in `main.c` bleibt vollständig leer und das System reagiert rein interrupt-gesteuert.
4. **Zustände / Geschwindigkeiten:**
   * Aus (`BLINK_OFF`)
   * Langsam (`BLINK_SLOW` - 500 ms)
   * Mittelschnell (`BLINK_MEDIUM` - 250 ms)
   * Schnell (`BLINK_FAST` - 100 ms)

## Projektstruktur
* **`Core/Src/main.c`:** Enthält die gesamte Logik für GPIO-, EXTI- und Timer-Initialisierung sowie die jeweiligen Interrupt Service Routinen.
* **`Projekt.ioc`:** Die STM32CubeMX-Konfigurationsdatei für das Pinout- und Takt-Mapping.
* **`EWARM/`:** Die Projektdateien für die Entwicklungsumgebung **IAR Embedded Workbench**.
* **`Drivers/`:** Die STM32 HAL- und CMSIS-Treiberdateien.

## Inbetriebnahme / Build
1. Öffne die Datei `EWARM/Project.eww` in der **IAR Embedded Workbench**.
2. Kompiliere das Projekt (Build).
3. Flashe die Firmware auf dein STM32-Board.
4. Drücke den blauen Taster (`PC13`), um die Blinkmodi der grünen LED (`PA5`) durchzuschalten.
