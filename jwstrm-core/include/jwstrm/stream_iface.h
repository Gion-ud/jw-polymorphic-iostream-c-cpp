#pragma once
#include <jwstrm/types.h>
#include <jwobj/objbase.h>
#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif

//typedef struct _jwstrm_streambuf_t jwstrm_streambuf_t;

#ifdef __cplusplus
extern "C++" {
namespace jwstrm {
    struct streambuf;
}
namespace jwcxx {
    struct _buffer_base;
}

typedef jwstrm::streambuf jwstrm_streambuf_t;
typedef jwcxx::_buffer_base jwstrm_jwcxx_buffer_t;
}
#else
typedef void jwstrm_streambuf_t;
typedef void jwstrm_jwcxx_buffer_t;
#endif

typedef JW_INTERFACE jw_objbase_iface jwstrm_objbase_iface_t;
typedef JW_INTERFACE jwstrm_istream_iface_t jwstrm_istream_iface_t;
typedef JW_INTERFACE jwstrm_ostream_iface_t jwstrm_ostream_iface_t;
typedef JW_INTERFACE jwstrm_text_istrm_iface_t jwstrm_text_istrm_iface_t;
typedef JW_INTERFACE jwstrm_text_ostrm_iface_t jwstrm_text_ostrm_iface_t;

#ifdef __cplusplus
extern "C++" {
namespace jwstrm {
    using objbase_iface = jwstrm_objbase_iface_t;
    using istream_iface = jwstrm_istream_iface_t;
    using ostream_iface = jwstrm_ostream_iface_t;
    using text_istrm_iface = jwstrm_text_istrm_iface_t;
    using text_ostrm_iface = jwstrm_text_ostrm_iface_t;

    using stream_t = objbase_iface;

    typedef JW_INTERFACE jw_objbase_iface IObjectBase;
    typedef JW_INTERFACE jwstrm_istream_iface_t IInputStream;
    typedef JW_INTERFACE jwstrm_ostream_iface_t IOutputStream;
    typedef JW_INTERFACE jwstrm_text_istrm_iface_t ITextInputStream;
    typedef JW_INTERFACE jwstrm_text_ostrm_iface_t ITextOutputStream;
}
}
#endif

#define _JWSTRM_TYPEID_NAME(Type) JWSTRM_TYPEID_##Type

#define _JWSTRM_TYPE_LIST(_ACTION) \
    _ACTION(IObjectBase)        \
    _ACTION(IInputStream)       \
    _ACTION(IOutputStream)      \
    _ACTION(ITextInputStream)   \
    _ACTION(ITextOutputStream)

#define _JWSTRM_DECL_TYPEID_VAR(Type) \
    JW_EXPORT JW_EXTERN const jw_typeid_t _JWSTRM_TYPEID_NAME(Type);

_JWSTRM_TYPE_LIST(_JWSTRM_DECL_TYPEID_VAR)

/*
#ifndef __cplusplus
#define jwstrm_typeid_of(Type) _JWSTRM_TYPEID_NAME(Type)
#endif
*/



JW_DECL_INTERFACE(jwstrm_istream_iface_t) {
    JW_IFACE_METHOD(close, int)
    JW_IFACE_METHOD(get_storage, int,
        jwstrm_streambuf_t    **out_sbuf_pp
    )

    JW_IFACE_METHOD(read, int,
        void       *dest_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    )
    JW_IFACE_METHOD(read_at, int,
        jw_uoff_t   uoffset,
        void       *dest_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    )
    JW_IFACE_METHOD(seek_rpos, int,
        jw_off_t    offset,
        int         origin,
        jw_uoff_t  *out_uoffset_p
    )
    JW_IFACE_METHOD(_fill, int)
};

JW_DECL_INTERFACE(jwstrm_ostream_iface_t) {
    JW_IFACE_METHOD(close, int)
    JW_IFACE_METHOD(get_storage, int,
        jwstrm_streambuf_t    **out_sbuf_pp
    )

    JW_IFACE_METHOD(write, int,
        const void *src_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    )
    JW_IFACE_METHOD(write_at, int,
        jw_uoff_t   uoffset,
        const void *src_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    )
    JW_IFACE_METHOD(seek_wpos, int,
        jw_off_t    offset,
        int         origin,
        jw_uoff_t  *out_uoffset_p
    )
    JW_IFACE_METHOD(truncate, int,
        jw_size_t   length,
        jw_size_t  *out_length_p
    )

    JW_IFACE_METHOD(flush, int)
    JW_IFACE_METHOD(sync, int)
};

JW_DECL_INTERFACE(jwstrm_text_istrm_iface_t) {
    JW_IFACE_METHOD(peek, int,
        const char    **out_rembuf_pp,
        jw_size_t      *out_remlen_p
    )
    JW_IFACE_METHOD(readln, int,
        char       *dest_p,
        jw_size_t   dest_len,
        int         delim_ch,
        jw_size_t  *out_count_p
    )
    JW_IFACE_METHOD(getline, int,
        jwstrm_jwcxx_buffer_t  *dest_bufp,
        int                     delim_ch
    )
};

JW_DECL_INTERFACE(jwstrm_text_ostrm_iface_t) {
    JW_IFACE_METHOD(strm_printf, int, const char *fmt, ...)
    JW_IFACE_METHOD(_strm_vprintf, int, const char *fmt, va_list args)
};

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


#ifdef __cplusplus
}
#endif

