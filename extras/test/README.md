# Native regression tests

Run `cmake -S . -B build`, `cmake --build build --config Release`, then
`ctest --test-dir build -C Release --output-on-failure` from the repository root.
The test executable compiles the real library sources. Parser's small Arduino
String adapter supports native regression tests; Arduino CI uses the real core.
