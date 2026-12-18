#ifndef GM_FORM_H
#define GM_FORM_H
#include <stdio.h>
#include <stdint.h>
typedef int (*gm_chunk_cb)(const char tag[5], uint32_t offset, uint32_t size, void *ctx);
/* Returns 0 on success, -1 on invalid input or I/O failure. */
int gm_form_scan(FILE *f, gm_chunk_cb cb, void *ctx);
#endif
