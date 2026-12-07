// Laboratorio N° 5 - Reproducción de la envolvente por el DAC del ESP32 (GPIO25)
// La secuencia de semg.h (muestreada a FS_SEMG) se reproduce FACTOR_LENTITUD veces más lento.

#include "esp_timer.h"
#include "semg.h"

const uint8_t  PIN_DAC = 25;          // GPIO25 = DAC1
const uint32_t FACTOR_LENTITUD = 10 ;  // cada muestra se mantiene 10/FS_SEMG s (4,88 ms)

uint32_t i = 0;       // índice de la muestra (32 bits: admite N_SEMG > 65 535)
uint64_t k = 0;       // número de actualizaciones realizadas desde el inicio
int64_t  t0 = 0;      // instante inicial (µs)

void setup() {
  t0 = esp_timer_get_time();
}

void loop() {
  // Instante programado de la actualización k, calculado desde t0 para que el error no se acumule
  int64_t t_prog = t0 + (int64_t)(k * 1000000ULL * FACTOR_LENTITUD / FS_SEMG);
  if (esp_timer_get_time() >= t_prog) {
    dacWrite(PIN_DAC, SEMG[i]);
    i++;
    if (i >= N_SEMG) i = 0;
    k++;
  }
}
