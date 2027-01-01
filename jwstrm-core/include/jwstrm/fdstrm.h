#pragma once

#include <jwstrm/stream_iface.h>
#include <jwstrm/stream.h>

#ifdef __cplusplus
extern "C" {
#endif

JW_EXTERN JW_EXPORT jwstrm_istream_iface_t *jwstrm_g_stdin_fdstrm_p;
JW_EXTERN JW_EXPORT jwstrm_ostream_iface_t *jwstrm_g_stdout_fdstrm_p;
JW_EXTERN JW_EXPORT jwstrm_ostream_iface_t *jwstrm_g_stderr_fdstrm_p;

#define jwfdstrm_stdin  jwstrm_g_stdin_fdstrm_p
#define jwfdstrm_stdout jwstrm_g_stdout_fdstrm_p
#define jwfdstrm_stderr jwstrm_g_stderr_fdstrm_p

JW_EXPORT int jwstrm_open_fdstrm(
    const char         *filename,
    int                 oflag,
    jwstrm_stream_t   **out_strm_pp
) JW_NOEXCEPT;

JW_EXPORT int jwstrm_open_fdstrm_onfd(
    int                 fd,
    jwstrm_stream_t   **out_strm_pp
) JW_NOEXCEPT;

#ifdef __cplusplus
}
#endif


