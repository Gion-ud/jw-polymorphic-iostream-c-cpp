#pragma once

#include <jw/types.h>
#include <fmt/fmt-c.h>
#include <jw/interface.h>
#include <jw/buffer.h>

typedef JW_INTERFACE jw_fmt_c_iface_t jw_fmt_c_iface_t;

JW_DECL_INTERFACE(jw_fmt_c_iface_t) {
    JW_IFACE_METHOD(destroy, int)
    JW_IFACE_METHOD(fmt_vprint, int,
        const char *    fmt,
        const fmt_arg * args_p,
        size_t          nargs
    )
};

JW_EXTERN jw_fmt_c_iface_t *jw_create_fmtbuf(jw_dynbuf_t *bufp) JW_NOEXCEPT;
