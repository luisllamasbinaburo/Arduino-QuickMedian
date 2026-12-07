# Arduino QuickMedian

Find the lower median of a numeric array in place, without sorting the whole array.

![QuickMedian selection](docs/images/banner.svg)

[![CI](https://github.com/luisllamasbinaburo/Arduino-QuickMedian/actions/workflows/ci.yml/badge.svg)](https://github.com/luisllamasbinaburo/Arduino-QuickMedian/actions/workflows/ci.yml)
[![License: Apache-2.0](https://img.shields.io/badge/license-Apache--2.0-blue.svg)](LICENSE)

Use a single static call to extract a typical sample from a batch, for example when
occasional sensor spikes make an arithmetic average less useful. This is a batch
selection algorithm, not a streaming or sliding-window filter.

- **Numeric templates:** integer, float and double arrays.
- **Constant auxiliary memory:** no allocation, recursion or second array.
- **In-place Quickselect:** partition around a pivot using Wirth's selection algorithm.
- **Explicit even-count rule:** return the lower middle sample, without averaging.

## Contents

- [Quick start](#quick-start)
- [Installation](#installation)
- [How it works](#how-it-works)
- [API reference](#api-reference)
- [Examples](#examples)
- [Platforms and limits](#platforms-and-limits)
- [Tests](#tests)

## Quick start

An Arduino Uno and USB cable are sufficient. Upload this complete sketch and open
Serial Monitor at **115200 baud**; it prints `4`. No sensor or external wiring is needed.

```cpp
#include <QuickMedianLib.h>

int samples[] = {7, 2, 100, 4, 3};

void setup() {
  Serial.begin(115200);
  // GetMedian rearranges samples. The result is 4.
  Serial.println(QuickMedian<int>::GetMedian(samples, sizeof(samples) / sizeof(samples[0])));
}

void loop() {}
```

## Installation

In Arduino IDE, search Library Manager for **QuickMedianLib** by Luis Llamas.
For this checkout, download the repository ZIP and use **Sketch > Include Library >
Add .ZIP Library**, or copy the checkout to `libraries/QuickMedianLib` in your sketchbook.
Include `QuickMedianLib.h`. There are no external dependencies.

For PlatformIO, add the repository URL to your existing project's `platformio.ini`:

```ini
lib_deps =
    https://github.com/luisllamasbinaburo/Arduino-QuickMedian.git
```

## How it works

![Lower median for odd and even arrays](docs/images/flow.svg)

The selection index is `(count - 1) / 2`. The algorithm partitions the array around
a pivot, then continues only in the portion containing that index. The input is
rearranged and is **not guaranteed to be fully sorted** after the call.

| Input, shown sorted for explanation | Result | Meaning |
| --- | --- | --- |
| `1, 3, 5, 7, 9` | `5` | Middle of five |
| `1, 3, 7, 9` | `3` | Lower middle of four |
| Integers 1 through 100 | `50` | Not the arithmetic midpoint 50.5 |

Typical Quickselect work is linear in the sample count; worst-case work is quadratic.
The algorithm uses constant extra memory. To preserve the input, copy it first as
shown in [PreserveInput](examples/PreserveInput/PreserveInput.ino); that copy needs
`count * sizeof(T)` additional bytes.

## API reference

| Signature | Behavior |
| --- | --- |
| `static T QuickMedian<T>::GetMedian(T* data, int dataLength)` | Rearranges `data` and returns its lower median |

Pass a writable array containing at least `dataLength` elements. The count must fit
in a positive `int` (16-bit on AVR). Null pointers or nonpositive lengths return `T()`;
for arithmetic types this is zero. This fallback does not distinguish invalid input
from a valid zero median, so validate the count in application code.

## Examples

| Sketch | Demonstrates | Hardware |
| --- | --- | --- |
| [Minimal](examples/Minimal/Minimal.ino) | Five integer samples | USB serial |
| [QuickMedianInt](examples/QuickMedianInt/QuickMedianInt.ino) | Lower median and timing for 100 integers | USB serial |
| [QuickMedianFloat](examples/QuickMedianFloat/QuickMedianFloat.ino) | Lower median and timing for 100 floats | USB serial |
| [PreserveInput](examples/PreserveInput/PreserveInput.ino) | Copy input and select an even-count lower median | USB serial |

## Platforms and limits

| Platform | Validation |
| --- | --- |
| AVR Uno | Arduino CI compiles all examples |
| ESP8266 NodeMCU | Arduino CI compiles all examples |
| ESP32 | Arduino CI compiles all examples |
| Native C++11 | Randomized and deterministic regression tests |

The library declares `architectures=*` and its header also works without Arduino.
Elements must support copying and `<` comparisons with a consistent ordering.
For floating-point input, exclude NaNs before calling the function. A median helps
reject isolated extreme samples, but does not replace calibration or a temporal filter.
The two 100-sample demos need 200 bytes for AVR integers or 400 bytes for floats;
account for the rest of the sketch's RAM on an Uno.

## Tests

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Native tests compare the real library against a fully sorted reference over thousands
of odd/even arrays, duplicates, negative values, sorted/reverse data and fractions.
They also check that selection preserves the input multiset and safely handles
invalid arguments. CI compiles all four Arduino examples for each platform above.

## License

[Apache License 2.0](LICENSE). Created by [Luis Llamas](https://www.luisllamas.es/libreria-arduino-quickmedian/).
