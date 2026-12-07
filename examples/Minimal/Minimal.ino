#include <QuickMedianLib.h>

int samples[] = {7, 2, 100, 4, 3};

void setup() {
  Serial.begin(115200);
  // GetMedian rearranges samples. The result is 4.
  Serial.println(QuickMedian<int>::GetMedian(samples, sizeof(samples) / sizeof(samples[0])));
}

void loop() {}
