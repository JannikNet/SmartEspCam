#ifndef PIR_H
#define PIR_H

void initPir();
bool lesePir();
void debugPir(); // Debug: loggt nur PIR-Pegelwechsel + Haltedauer
void configPirWakeup(); // Neue Funktion für den Deep Sleep Wakeup

#endif