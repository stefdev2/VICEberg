#pragma once
// ICEBERG mod ABI v1 port of Kerosene: compatibility header for main.cpp.
// The old separate runtime put this JSON into `.ICEBERG.mod` and exported
// `ICEBERG_mod_load_v1`. The native host's launcher wants all four metadata fields, so
// port/kerosene.cpp writes the one `.ICEBERG.mod` section of the library and this
// macro only keeps the literal compiling. The old entry points that main.cpp still
// defines stay inside the library, which exports `ICEBERG_mod_entry` only (src/lib.rs).
#include <main.h>
#define ICEBERG_METADATA(json_literal) \
    [[maybe_unused]] static constexpr char ICEBERG_legacy_metadata[] = json_literal
