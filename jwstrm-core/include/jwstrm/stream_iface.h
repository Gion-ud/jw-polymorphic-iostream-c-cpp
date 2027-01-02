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
typedef JW_INTERFACE jwstrm_c_getline_iface_t jwstrm_c_getline_iface_t;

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
    typedef JW_INTERFACE jwstrm_c_getline_iface_t ITextCGetline;
}
}
#endif

#define _JWSTRM_TYPEID_NAME(Type) JWSTRM_TYPEID_##Type

#define _JWSTRM_TYPE_LIST(_ACTION) \
    _ACTION(IObjectBase)        \
    _ACTION(IInputStream)       \
    _ACTION(IOutputStream)      \
    _ACTION(ITextInputStream)   \
    _ACTION(ITextOutputStream)  \
    _ACTION(ITextCGetline)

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

JW_DECL_INTERFACE(jwstrm_c_getline_iface_t) {
    JW_IFACE_METHOD(getline, int,
        jw_dynbuf_t    *dest_bufp,
        int             delim_ch
    )
};

JW_DECL_INTERFACE(jwstrm_text_ostrm_iface_t) {
    JW_IFACE_METHOD(strm_printf, int, const char *fmt, ...)
    JW_IFACE_METHOD(_strm_vprintf, int, const char *fmt, va_list args)
};

#ifdef __cplusplus
}
#endif

