#include "hstrview.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct strview strview_create(const char *const str, uint32_t start, uint32_t len) {
    struct strview view;
    view.str = str + start;
    view.len = len;

    return view;
}
bool strview_is_equal(const struct strview *const a, const struct strview *const b) {
    if(!a || !b) return false;
    if(!a->str || !b->str) return false;
    if(a->len != b->len) return false;
    if(0 == a->len) return true;

    return !memcmp(a->str, b->str, a->len);
}

bool strview_is_equal_str(const struct strview *const a, const char *const b) {
    struct strview b_v = strview_create(b, 0, strlen(b));

    return strview_is_equal(a, &b_v);
}

void strview_print(const struct strview *const view) {
    for(uint32_t i = 0;i < view->len; ++i) {
        const char c = view->str[i];
        if('\0' == c) break;
        printf("%c", c);
    }
}

uint8_t strview_as_u8(const struct strview *const view) {
    uint8_t base = 10;
    if(view->len > 2 && !isdigit(view->str[1])) {
        char ch = view->str[1];
        if ('x' == ch) base = 16;
        else if ('b' == ch) base = 2;
    }
    return strtol(view->str, NULL, base);
}

uint16_t strview_as_u16(const struct strview *const view) {
    uint8_t base = 10;
    if(view->len > 2 && !isdigit(view->str[1])) {
        char ch = view->str[1];
        if ('x' == ch) base = 16;
        else if ('b' == ch) base = 2;
    }
    return strtol(view->str, NULL, base);
}
