#pragma once
#include <jwstrm/stream.hxx>
#include <jwfmt/format.hxx>

namespace jwstrm {

template<typename... _Args>
inline int _fmt_print_impl(
    ostream_iface *     osp,    
    fmt::string_view    fmt,
    _Args &&...         args_rr
) noexcept {
    if (!osp) return -1;

    thread_local jwcxx::dynbuf s_buf = {};
    s_buf.reset();

    if (jwfmt::_format_to_impl(&s_buf, fmt, JWFMT_ARGS(_Args, args_rr)) < 0) return -1;

    jw_size_t nwritten = 0UL;
    return (
        osp->write(s_buf.data(), s_buf.length(), &nwritten)
    ) ? -1 : (int)nwritten;
}

template<typename... _Args>
inline int _fmt_println_impl(
    ostream_iface *     osp,    
    fmt::string_view    fmt,
    _Args &&...         args_rr
) noexcept {
    if (!osp) return -1;

    thread_local jwcxx::dynbuf s_buf = {};
    s_buf.reset();

    if (jwfmt::_format_to_impl(&s_buf, fmt, JWFMT_ARGS(_Args, args_rr)) < 0) return -1;

    jw_size_t nwritten = 0UL;
    if (osp->write(s_buf.data(), s_buf.length(), &nwritten))
        return -1;

    jw_size_t nwritten1 = 0UL;
    return (osp->write("\n", 1, &nwritten1))
        ? -1 : (int)(nwritten + nwritten1);
}

template<typename... _Args>
inline void print(
    fmt::format_string<_Args...>    fmt,
    _Args &&...                     args_rr
) noexcept {
    _fmt_print_impl(cout_of, fmt, JWFMT_ARGS(_Args, args_rr));
}

template<typename... _Args>
inline void println(
    fmt::format_string<_Args...>    fmt,
    _Args &&...                     args_rr
) noexcept {
    _fmt_println_impl(cout_of, fmt, JWFMT_ARGS(_Args, args_rr));
}

template<typename... _Args>
inline void eprint(
    fmt::format_string<_Args...>    fmt,
    _Args &&...                     args_rr
) noexcept {
    _fmt_print_impl(cerr_of, fmt, JWFMT_ARGS(_Args, args_rr));
}

template<typename... _Args>
inline void eprintln(
    fmt::format_string<_Args...>    fmt,
    _Args &&...                     args_rr
) noexcept {
    _fmt_println_impl(cerr_of, fmt, JWFMT_ARGS(_Args, args_rr));
}

template<typename... _Args>
inline void strm_print(
    ostream_iface                  *osp,
    fmt::format_string<_Args...>    fmt,
    _Args &&...                     args_rr
) noexcept {
    _fmt_print_impl(osp, fmt, JWFMT_ARGS(_Args, args_rr));
}

template<typename... _Args>
inline void strm_println(
    ostream_iface                  *osp,
    fmt::format_string<_Args...>    fmt,
    _Args &&...                     args_rr
) noexcept {
    _fmt_println_impl(osp, fmt, JWFMT_ARGS(_Args, args_rr));
}


}