#ifndef H_STRVIEW_H
#define H_STRVIEW_H

#include <stdint.h>
#include <stdbool.h>

struct strview {
    const char *str;
    uint32_t len;
};

struct strview strview_create(const char *const str, uint32_t start, uint32_t len);
bool strview_is_equal(const struct strview *const a, const struct strview *const b);
bool strview_is_equal_str(const struct strview *const a, const char *const b);

void strview_print(const struct strview *const view);

uint8_t strview_as_u8(const struct strview *const view);
uint16_t strview_as_u16(const struct strview *const view);

#endif
