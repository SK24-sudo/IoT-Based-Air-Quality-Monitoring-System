#include "wokwi-api.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
  uart_dev_t uart;
  timer_t timer;

  uint16_t pm25;
  uint16_t pm10;

  int increasing;
  int startup_ticks;

} chip_state_t;

static void send_sensor_data(void *user_data) {

  chip_state_t *chip = user_data;

  uint8_t frame[10];

  uint16_t currentPM25 = chip->pm25;
  uint16_t currentPM10 = chip->pm10;

  // SDS011 data frame
  frame[0] = 0xAA;
  frame[1] = 0xC0;

  // PM2.5 - little endian
  frame[2] = currentPM25 & 0xFF;
  frame[3] = currentPM25 >> 8;

  // PM10 - little endian
  frame[4] = currentPM10 & 0xFF;
  frame[5] = currentPM10 >> 8;

  // Device ID
  frame[6] = 0x00;
  frame[7] = 0x00;

  // Checksum
  uint8_t checksum = 0;

  for (int i = 2; i <= 7; i++) {
    checksum += frame[i];
  }

  frame[8] = checksum;
  frame[9] = 0xAB;

  // Transmit UART data
  uart_write(chip->uart, frame, 10);

  printf("SDS011 PM2.5: %.1f | PM10: %.1f\n",
         currentPM25 / 10.0,
         currentPM10 / 10.0);

  // Hold initial GOOD readings for 12 seconds
  if (chip->startup_ticks < 12) {
    chip->startup_ticks++;
    return;
  }

  // Gradually increase pollution
  if (chip->increasing) {

    chip->pm25 += 50;
    chip->pm10 += 75;

    if (chip->pm25 >= 700) {
      chip->pm25 = 700;
      chip->pm10 = 1050;

      chip->increasing = 0;

      printf("Peak pollution reached. Starting decrease.\n");
    }

  } else {

    // Gradually decrease pollution
    if (chip->pm25 > 100) {
      chip->pm25 -= 50;
      chip->pm10 -= 75;
    }

    if (chip->pm25 <= 100) {

      chip->pm25 = 100;
      chip->pm10 = 150;

      chip->increasing = 1;

      printf("Air quality restored. Starting new cycle.\n");
    }
  }
}

void chip_init(void) {

  chip_state_t *chip = malloc(sizeof(chip_state_t));

  chip->pm25 = 100;
  chip->pm10 = 150;

  chip->increasing = 1;
  chip->startup_ticks = 0;

  const uart_config_t uart_config = {
    .tx = pin_init("TX", INPUT_PULLUP),
    .rx = pin_init("RX", INPUT),
    .baud_rate = 9600,
    .user_data = chip
  };

  chip->uart = uart_init(&uart_config);

  const timer_config_t timer_config = {
    .callback = send_sensor_data,
    .user_data = chip
  };

  chip->timer = timer_init(&timer_config);

  // Update every second
  timer_start(chip->timer, 1000000, true);

  printf("Virtual SDS011 initialized!\n");
  printf("Starting with GOOD air quality.\n");
}