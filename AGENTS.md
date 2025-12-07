# Aison design guidelines

- Standard: C++17 only; stay pedantic and portable.
- Intrusive-free: map data through member pointers; avoid RTTI (`typeid`, `dynamic_cast`) and keep names explicit through schema registration.
- Avoid exceptions
- Minimal built-ins: adapters are pluggable; built-ins for primitive/enum/vector are replaceable.
- Schema-first: objects/arrays/enums are registered explicitly; validation catches key/member conflicts, missing adapters, and flattening collisions before runtime use.
- Error reporting: encode/decode/introspect produce structured errors with context names from schema (not RTTI).
- Formatting: keep headers ASCII, tidy, and light on comments unless clarifying non-obvious behavior.


## Build & test

- build with `cmake --build build`
- test with `ctest --test-dir build --output-on-failure`
