#pragma once
#include <jwstrm/stream.h>
#include <jwstrm/fdstrm.h>
#include <jwstrm/fstream.h>
#include <jwstrm/handle.hxx>
#include <jwcxx/string.hxx>
//#include <utility>

/*
#define _JWSTRM_LAMBDA_FROM_FUNCTION(func) \
    [] (auto &&...args_rr) -> decltype(auto) { \
        return (func)(std::forward<decltype(args_rr)>(args_rr)...); \
    }


#define _JWSTRM_MAKE_FUNC_ALIAS(func) std::addressof(func)
*/

namespace jwstrm {

static auto *stdin_fdstrm   = jwstrm_g_stdin_fdstrm_p;
static auto *stdout_fdstrm  = jwstrm_g_stdout_fdstrm_p;
static auto *stderr_fdstrm  = jwstrm_g_stderr_fdstrm_p;

static auto *cin_if     = jwstrm_g_stdin_ifstrm_p;
static auto *cout_of    = jwstrm_g_stdout_ofstrm_p;
static auto *cerr_of    = jwstrm_g_stderr_ofstrm_p;
static auto *cin_txt    = jwstrm_g_stdin_txtstrm_p;
static auto *cout_txt   = jwstrm_g_stdout_txtstrm_p;
static auto *cerr_txt   = jwstrm_g_stderr_txtstrm_p;

// strm_printf
template<typename ..._Args>
inline int strm_printf(
    text_ostrm_iface *  osp,
    const char *        fmt,
    _Args &&...         args_rref
) noexcept {
    return osp->strm_printf(fmt, std::forward<_Args>(args_rref)...);
}

template<typename ..._Args>
inline int printf(
    const char *    fmt,
    _Args &&...     args_rref
) noexcept {
    return cout_txt->strm_printf(fmt, std::forward<_Args>(args_rref)...);
}

template<typename ..._Args>
inline int eprintf(
    const char *    fmt,
    _Args &&...     args_rref
) noexcept {
    if (cout_of->flush()) return -1;
    int res = cerr_txt->strm_printf(fmt, std::forward<_Args>(args_rref)...);
    return (cerr_of->flush()) ? -1 : res;
}

// strm_write
inline jw_ssize_t strm_write(
    ostream_iface * osp,
    const void *    srcp,
    jw_size_t       cnt
) noexcept {
    jw_size_t _nwritten = 0UL;
    int rc = osp->write(srcp, cnt, &_nwritten);
    return (rc) ? -1L : (jw_ssize_t)_nwritten;
}

inline jw_ssize_t strm_write(
    ostream_iface *             osp,
    const jwcxx::buffer_view &  bv_ref
) noexcept {
    jw_size_t _nwritten = 0UL;
    int rc = osp->write(bv_ref.data(), bv_ref.length(), &_nwritten);
    return (rc) ? -1L : (jw_ssize_t)_nwritten;
}

inline jw_ssize_t strm_write(
    ostream_iface *         osp,
    const jwcxx::buffer &   buf_ref
) noexcept {
    jw_size_t _nwritten = 0UL;
    int rc = osp->write(buf_ref.data(), buf_ref.length(), &_nwritten);
    return (rc) ? -1L : (jw_ssize_t)_nwritten;
}

inline jw_ssize_t strm_write(
    ostream_iface *         osp,
    const jwcxx::string &   str_ref
) noexcept {
    jw_size_t _nwritten = 0UL;
    int rc = osp->write(str_ref.data(), str_ref.length(), &_nwritten);
    return (rc) ? -1L : (jw_ssize_t)_nwritten;
}

// strm_read
inline jw_ssize_t strm_read(
    istream_iface * isp,
    void *          dest_p,
    jw_size_t       count
) noexcept {
    jw_size_t _nread = 0UL;
    int rc = isp->read(dest_p, count, &_nread);
    return (rc) ? -1L : (jw_ssize_t)_nread;
}

inline jw_ssize_t strm_read(
    istream_iface * isp,
    jwcxx::buffer * bufp,
    jw_size_t       count
) noexcept {
    jw_size_t _nread = 0UL;
    if (!bufp->truncate(count)) return -1L;
    int rc = isp->read(bufp->data(), count, &_nread);
    return (rc) ? -1L : (jw_ssize_t)_nread;
}

// strm_getpos
inline jw_off_t strm_getpos(istream_iface *isp) noexcept {
    jw_uoff_t _spos = 0UL;
    return (isp->seek_rpos(0, SEEK_CUR, &_spos))
        ? -1L : (jw_off_t)_spos;
}

inline jw_off_t strm_getpos(ostream_iface *osp) noexcept {
    jw_uoff_t _spos = 0UL;
    return (osp->seek_wpos(0, SEEK_CUR, &_spos))
        ? -1L : (jw_off_t)_spos;
}

// strm_length
inline jw_off_t strm_length(istream_iface *isp) noexcept {
    jw_off_t _saved_pos = strm_getpos(isp);
    if (_saved_pos < 0L) return -1L;

    jw_uoff_t _len = 0UL;
    jw_uoff_t _saved_pos1 = 0UL;
    return (
        isp->seek_rpos(0, SEEK_END, &_len) ||
        isp->seek_rpos(_saved_pos, SEEK_SET, &_saved_pos1) ||
        _saved_pos1 != (jw_uoff_t)_saved_pos
    ) ? -1L : _len;
}

inline jw_off_t strm_length(ostream_iface *osp) noexcept {
    return strm_getpos(osp);
}

// strm_peak
inline bool strm_peek(
    text_istrm_iface *  isp,
    jwcxx::buffer_view *out_bufv_p
) noexcept {
    if (!isp || !out_bufv_p) return false;

    const char *ptr = nullptr;
    jw_size_t len = 0UL;
    if (isp->peek(&ptr, &len)) return false;
    out_bufv_p->buf_data    = ptr;
    out_bufv_p->buf_length  = len;

    return true;
}

inline jwcxx::buffer_view strm_peek(text_istrm_iface *isp) noexcept {
    const char *ptr = nullptr;
    jw_size_t len = 0UL;

    return (!isp || isp->peek(&ptr, &len))
        ? jwcxx::buffer_view() : jwcxx::buffer_view(ptr, len);
}


template<typename _Ty>
struct _jwstrm_typeid_getter;

#define _JWSTRMCXX_REG_TYPEID(Type) \
template<> \
struct _jwstrm_typeid_getter<Type> {\
    static jw_typeid_t get() noexcept {\
        return _JWSTRM_TYPEID_NAME(Type);\
    }\
};

_JWSTRM_TYPE_LIST(_JWSTRMCXX_REG_TYPEID)

#define jwstrm_typeid_of(Type) jwstrm::_jwstrm_typeid_getter<Type>::get()

template<typename _Ty>
inline _Ty *strm_cast(stream_t *sp) noexcept {
    _Ty *p = nullptr;
    int rc = sp->query_interface(
        jwstrm_typeid_of(_Ty),
        (void**)&p
    );
    return (rc) ? nullptr : p;
}

template<typename _Ty>
inline _Ty *strm_cast(stream_handle &hstrm) noexcept {
    _Ty *p = nullptr;
    int rc = hstrm->query_interface(
        jwstrm_typeid_of(_Ty),
        (void**)&p
    );
    return (rc) ? nullptr : p;
}



}
