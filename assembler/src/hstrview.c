#include "hstrview.h"
#include <stdio.h>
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

void strview_print(const struct strview *const view) {
    for(uint32_t i = 0;i < view->len; ++i) {
        const char c = view->str[i];
        if('\0' == c) break;
        printf("%c", c);
    }
}
