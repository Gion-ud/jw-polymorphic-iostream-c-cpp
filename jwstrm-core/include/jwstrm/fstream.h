#pragma once
#include <jwstrm/stream_iface.h>
#include <jwstrm/stream.h>

#ifdef __cplusplus
extern "C" {
#endif

extern JW_EXPORT jwstrm_istream_iface_t *jwstrm_g_stdin_ifstrm_p;
extern JW_EXPORT jwstrm_ostream_iface_t *jwstrm_g_stdout_ofstrm_p;
extern JW_EXPORT jwstrm_ostream_iface_t *jwstrm_g_stderr_ofstrm_p;
extern JW_EXPORT jwstrm_text_istrm_iface_t *jwstrm_g_stdin_txtstrm_p;
extern JW_EXPORT jwstrm_text_ostrm_iface_t *jwstrm_g_stdout_txtstrm_p;
extern JW_EXPORT jwstrm_text_ostrm_iface_t *jwstrm_g_stderr_txtstrm_p;

#define jwstrm_stdin  jwstrm_g_stdin_ifstrm_p
#define jwstrm_stdout jwstrm_g_stdout_ofstrm_p
#define jwstrm_stderr jwstrm_g_stderr_ofstrm_p
#define jwstrm_txtcin jwstrm_g_stdin_txtstrm_p
#define jwstrm_txtcout jwstrm_g_stdout_txtstrm_p
#define jwstrm_txtcerr jwstrm_g_stderr_txtstrm_p

JW_EXPORT int jwstrm_open_ifstream(
    const char         *filename,
    int                 oflag,
    jwstrm_stream_t   **out_strm_pp
) JW_NOEXCEPT;

JW_EXPORT int jwstrm_open_ifstream_fd(
    int                 fd,
    jwstrm_stream_t   **out_strm_pp
) JW_NOEXCEPT;

JW_EXPORT int jwstrm_open_ofstream(
    const char         *filename,
    int                 oflag,
    jwstrm_stream_t   **out_strm_pp
) JW_NOEXCEPT;

JW_EXPORT int jwstrm_open_ofstream_fd(
    int                 fd,
    jwstrm_stream_t   **out_strm_pp
) JW_NOEXCEPT;

#ifdef __cplusplus
}
#endif
