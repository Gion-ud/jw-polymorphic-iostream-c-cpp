#pragma once
#include <jw/types.h>
#include <jw/compiler.h>
#include <jw/interface.h>

enum JWSTRM_STATUS {
    JWSTRM_ERR      = -1,
    JWSTRM_OK       = 0,
//  JWSTRM_EOF      = 1,
    JWSTRM_EINVAL   = 2,
    JWSTRM_ENOMEM   = 3,
    JWSTRM_ENOTSUP  = 4,
    JWSTRM_EIO      = 5,
};

#define JWSTRM_SEEK_SET 0
#define JWSTRM_SEEK_CUR 1
#define JWSTRM_SEEK_END 2

typedef struct _jw_istrmbuf_t {
    const jw_char  *sb_rbase_p;
    const jw_char  *sb_rpos_p;
    const jw_char  *sb_rend_p;
} jw_istrmbuf_t;

typedef struct _jw_ostrmbuf_t {
    jw_char        *sb_wbase_p;
    jw_char        *sb_wpos_p;
    jw_char        *sb_wend_p;
} jw_ostrmbuf_t;


typedef struct _jw_strmbuf_t {
    jw_char        *sb_wbase_p;
    jw_char        *sb_wpos_p;
    jw_char        *sb_wend_p;
    const jw_char  *sb_rbase_p;
    const jw_char  *sb_rpos_p;
    const jw_char  *sb_rend_p;
} jw_strmbuf_t;

typedef struct _jw_strmbuf_view_t {
    const jw_char  *sb_wbufp;
    jw_uoff_t       sb_wpos;
    jw_uoff_t       sb_wlen;
    const jw_char  *sb_rbufp;
    jw_uoff_t       sb_rpos;
    jw_uoff_t       sb_rlen;
} jw_strmbuf_view_t;





