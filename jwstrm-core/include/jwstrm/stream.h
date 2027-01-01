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