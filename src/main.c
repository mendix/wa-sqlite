// Copyright 2024 Roy T. Hashimoto. All Rights Reserved.
#include <emscripten.h>
#include <sqlite3.h>

// Some SQLite API functions take a pointer to a function that frees
// memory. Although we could add a C binding to a JavaScript function
// that calls sqlite3_free(), it is more efficient to pass the sqlite3_free
// function pointer directly. This function provides the C pointer to
// JavaScript.
void* EMSCRIPTEN_KEEPALIVE getSqliteFree() {
  return sqlite3_free;
}

// Defined in the SQLite decimal extension (ext/misc/decimal.c), compiled into this build.
int sqlite3_decimal_init(sqlite3* db, char** pzErrMsg, const sqlite3_api_routines* pApi);

int main() {
  sqlite3_initialize();
  // Register the decimal functions (decimal_sum, decimal_cmp, ...) on every connection.
  sqlite3_auto_extension((void (*)(void))sqlite3_decimal_init);
  return 0;
}