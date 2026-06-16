FINAL PROJECT (STOPKY) project
===========================

Účel/Zadání/Funkce
-----------------------

Navrhněte a realizujte digitální stopky s měřením mezičasů na mikrokontroléru STM8S208RB. Výsledkem práce bude funkční zařízení ovládané třemi tlačítky, jehož veškerý výstup bude přenášen přes sériové rozhraní do terminálu PySerial. Pomocí LED diod na sonboardu signalizujte různé stavy (beží, stop, reset ...)

Schéma zapojení
-----------------------

![schéma](./docs/schéma%20stopky.jpeg)


Vývojový diagram
-----------------------

![vývojový diagram](./docs/vyvojovy_diagram_v3.png)


Popis funkce
-----------------------

Zařízení funguje jako digitální stopky s měřením mezičasů. Výstup je přenášen přes UART do terminálu PySerial, kde se na jednom řádku průběžně aktualizuje aktuální čas a poslední mezičas.
Ovládání tlačítky:

S1 krátký stisk — Start / Stop / Pokračovat
S1 dlouhý stisk (>500 ms) — Reset stopek
S2 — Uložení mezičasu

Signalizace LED:

LED1 — Stopky běží
LED2 — Stopky zastaveny
LED3 — Reset / nula

Časování zajišťuje Timer TIM3, který každou milisekundu vyvolá přerušení a inkrementuje čítač ms. Čas se zobrazuje ve formátu MM:SS,mmm.

Zhodnocení
-----------------------

Na tomto projektu jsem si procvičil práci s časovačem TIM3 a jeho využití v přerušení pro přesné měření času. Naučil jsem se jak správně nakonfigurovat UART pro výstup dat do terminálu a jak strukturovat stavový automat pro řízení chodu stopek. Propojil jsem více periferií MCU dohromady do funkčního celku.

Svoji práci hodnotím velmi dobře vše šlo bez problému až na pár zádrhelů s vypisováním a pár přepisů v kódu. Hodnotím za 1.
