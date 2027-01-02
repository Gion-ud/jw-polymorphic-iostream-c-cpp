#pragma once

#include <jw/logger.h>

#ifdef __cplusplus
#include <jwstrm/stream.hxx>
#else
#include <jwstrm/fstream.h>
#endif

#ifdef jw_logger_logfmt
#undef jw_logger_logfmt

#ifdef __cplusplus
#define jw_logger_logfmt(fmt, ...) \
    do {\
        jwstrm::cout_of->flush(); \
        jwstrm::eprintf(JwLocFmt fmt "\n", JwLocArgs,## __VA_ARGS__); \
        jwstrm::cerr_of->flush(); \
    } while(0)
#else
#define jw_logger_logfmt(fmt, ...) \
    do {\
        jwstrm_flush(jwstrm_stdout); \
        jwstrm_strm_printf(jwstrm_txtcerr, JwLocFmt fmt "\n", JwLocArgs,## __VA_ARGS__); \
        jwstrm_flush(jwstrm_stderr); \
    } while(0)
#endif

#endif
