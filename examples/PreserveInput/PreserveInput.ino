#include <QuickMedianLib.h>
#include <string.h>

const float samples[] = {9.0f, 1.0f, 3.0f, 7.0f};
float working[sizeof(samples) / sizeof(samples[0])];

void setup() {
  Serial.begin(115200);
  memcpy(working, samples, sizeof(samples));
  // For an even count, return the lower middle sample (3), not their mean (5).
  Serial.println(QuickMedian<float>::GetMedian(working, sizeof(working) / sizeof(working[0])));
}

void loop() {}
