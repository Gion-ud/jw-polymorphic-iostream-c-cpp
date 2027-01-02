#include <stdlib.h>
#include <jw/panic.h>
#define _JWBUF_INCLUDE_IMPL
#include <jw/buffer.h>


#include "jw_fmtbuf.h"
struct jw_fmtbuf_c_impl {
    jw_fmt_c_iface_t    _base;
    jw_dynbuf_t *       _fmt_dynbufp;
};

static int jw_fmtbuf_c_destroy_impl(void *_this) JW_NOEXCEPT {
    auto _cfmtp = (struct jw_fmtbuf_c_impl*)_this;
    free(_cfmtp);
    return 0;
}

static int jw_fmtbuf_c_vprint_impl(
    void *          _this,
    const char *    fmt,
    const fmt_arg * args_p,
    size_t          nargs
) JW_NOEXCEPT {
    auto _cfmtp = (struct jw_fmtbuf_c_impl*)_this;
    jw_dynbuf_t *_bufp = _cfmtp->_fmt_dynbufp;

    size_t len = fmt_vformat(NULL, 0, fmt, args_p, nargs);
    size_t _buf_pos = _bufp->buf_length;
    if (jw_dynbuf_truncate(
        _bufp,
        _buf_pos + len + 1
    )) return -1;

    int rc = jw_dynbuf_truncate(
        _bufp,
        _buf_pos + len
    );
    JW_PANIC_IF(rc);

    return fmt_vformat(
        _bufp->buf_data + _buf_pos,
        len + 1,
        fmt, args_p, nargs
    );
}

LIBJWCXX_INTERFACE_DECL_FULL_VTBL(jw_fmt_c_iface_t)
static LIBJWCXX_INTERFACE_VTBL_FULL(jw_fmt_c_iface_t) s_fmtbuf_c_vtbl = {
    ._off_to_top    = 0UL,
    ._rtti_p        = nullptr,
    ._base          = {
        .destroy    = &jw_fmtbuf_c_destroy_impl,
        .fmt_vprint = &jw_fmtbuf_c_vprint_impl,
    }
};

jw_fmt_c_iface_t *jw_create_fmtbuf(jw_dynbuf_t *bufp) JW_NOEXCEPT {
    auto fmtp = (struct jw_fmtbuf_c_impl*)malloc(sizeof(struct jw_fmtbuf_c_impl));
    if (!fmtp) return nullptr;

    fmtp->_base.vtbl_p  = &s_fmtbuf_c_vtbl._base;
    fmtp->_fmt_dynbufp  = bufp;

    return (jw_fmt_c_iface_t*)fmtp;
}


