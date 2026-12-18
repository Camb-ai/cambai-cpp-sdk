# Agentic dubbing regression tests

With CMake, cpprestsdk, Boost and OpenSSL installed:

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --target test_agentic_dubbing example_dubbing example_agentic_dubbing
ctest --test-dir build --output-on-failure
```

`agentic_dubbing.cpp` runs without API credentials or network calls. It checks
omission, explicit `ModeEnum::STANDARD` and `ModeEnum::AGENTIC` values, JSON and
multipart round trips, unknown mode strings throwing `std::invalid_argument`
through both parsers as in generated enum models, unsetting, empty prompts,
null optional fields, and preservation of structured
and legacy status messages. Checks remain active in Release builds.
