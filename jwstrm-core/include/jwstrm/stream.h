#pragma once
#include <jwstrm/stream_iface.h>


#ifdef __cplusplus
extern "C" {
#endif

typedef jwstrm_objbase_iface_t jwstrm_stream_t;

JW_EXPORT int jwstrm_create_stream(
    jwstrm_streambuf_t     *sbuf_p,
    jwstrm_stream_t       **out_strm_pp
) JW_NOEXCEPT;

JW_EXPORT jwstrm_streambuf_t *
    jwstrm_create_strmbuf(
        const jw_char  *rbase_p,
        const jw_char  *rend_p,
        jw_char        *wbase_p,
        jw_char        *wend_p
    ) JW_NOEXCEPT;

JW_EXPORT jwstrm_streambuf_t *
    jwstrm_create_dynstrmbuf() JW_NOEXCEPT;

JW_EXPORT jwstrm_streambuf_t *
    jwstrm_create_mmap_strmbuf(
        jw_size_t   size,
        int         prot,
        int         flags,
        int         fd
    ) JW_NOEXCEPT;

JW_EXPORT void  
    jwstrm_destroy_strmbuf(jwstrm_streambuf_t *sbufp) JW_NOEXCEPT;

JW_EXPORT int jwstrm_get_strmbuf_view(
    const jwstrm_streambuf_t   *sbufp,
    jw_strmbuf_view_t          *out_sbv_p
) JW_NOEXCEPT;


#define jwstrm_printf(fmt, ...) \
    jwstrm_txtcout->vtbl_p->strm_printf(jwstrm_txtcout, fmt,## __VA_ARGS__)

#define jwstrm_eprintf(fmt, ...) \
    jwstrm_txtcerr->vtbl_p->strm_printf(jwstrm_txtcerr, fmt,## __VA_ARGS__)


#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#define _JWSTRM_INVOKE(strm_p, method, ...) (strm_p)->method(strm_p,## __VA_ARGS__)
#else
#define _JWSTRM_INVOKE(strm_p, method, ...) (strm_p)->vtbl_p->method(strm_p,## __VA_ARGS__)
#endif


#define jwstrm_close(strm_p, ...) _JWSTRM_INVOKE(strm_p, close,## __VA_ARGS__)
#define jwstrm_get_storage(strm_p, ...) _JWSTRM_INVOKE(strm_p, get_storage,## __VA_ARGS__)
#define jwstrm_read(strm_p, ...) _JWSTRM_INVOKE(strm_p, read,## __VA_ARGS__)
#define jwstrm_read_at(strm_p, ...) _JWSTRM_INVOKE(strm_p, read_at,## __VA_ARGS__)
#define jwstrm_seek_rpos(strm_p, ...) _JWSTRM_INVOKE(strm_p, seek_rpos,## __VA_ARGS__)
#define jwstrm_fill(strm_p, ...) _JWSTRM_INVOKE(strm_p, _fill,## __VA_ARGS__)
#define jwstrm_write(strm_p, ...) _JWSTRM_INVOKE(strm_p, write,## __VA_ARGS__)
#define jwstrm_write_at(strm_p, ...) _JWSTRM_INVOKE(strm_p, write_at,## __VA_ARGS__)
#define jwstrm_seek_wpos(strm_p, ...) _JWSTRM_INVOKE(strm_p, seek_wpos,## __VA_ARGS__)
#define jwstrm_truncate(strm_p, ...) _JWSTRM_INVOKE(strm_p, truncate,## __VA_ARGS__)
#define jwstrm_flush(strm_p, ...) _JWSTRM_INVOKE(strm_p, flush,## __VA_ARGS__)
#define jwstrm_sync(strm_p, ...) _JWSTRM_INVOKE(strm_p, sync,## __VA_ARGS__)
#define jwstrm_peek(strm_p, ...) _JWSTRM_INVOKE(strm_p, peek,## __VA_ARGS__)
#define jwstrm_readln(strm_p, ...) _JWSTRM_INVOKE(strm_p, readln,## __VA_ARGS__)
#define jwstrm_getline(strm_p, ...) _JWSTRM_INVOKE(strm_p, getline,## __VA_ARGS__)
#define jwstrm_strm_printf(strm_p, ...) _JWSTRM_INVOKE(strm_p, strm_printf,## __VA_ARGS__)
#define jwstrm_strm_vprintf(strm_p, ...) _JWSTRM_INVOKE(strm_p, _strm_vprintf,## __VA_ARGS__)

#ifndef __cplusplus
#define jwstrm_strm_cast(strm_p, iid, Type) \
({\
    Type *__vobjp = nullptr;\
    int __rc = (strm_p)->vtbl_p->query_interface(strm_p, iid, (void**)&__vobjp);\
    if (__rc) __vobjp = nullptr;\
    __vobjp;\
})
#endif