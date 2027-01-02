#include <jw/interface.h>
#include "jw_fmtbuf.h"
#include <jw/buffer.h>
#include <jw/panic.h>
#include <jwstrm/logger.h>
#include <jwstrm/fstream.h>
#include <jwstrm/stream.h>
#include <jw/fileio.h>

static int g_main_retval = 0;
int main(int argc, char *argv[]) {
    if (argc != 2) {
        jwstrm_eprintf(
            "Error: invalid argc (%d)\n"
            "Usage: %s <filename>\n",
            argc, argv[0]
        );
        return -1;
    }

    jw_dynbuf_t buf = {};
    jwstrm_stream_t *ifsp = nullptr;
    jwstrm_istream_iface_t *isp = nullptr;
    jw_fmt_c_iface_t *fmtp = nullptr;


    int rc = jw_dynbuf_init(&buf);
    if (rc) {
        jw_log_err("jw_dynbuf_init failed");
        g_main_retval = -1;
        goto main_ret;
    }

    rc = jwstrm_open_ifstream(argv[1], O_TEXT | O_RDONLY, &ifsp);

    if (rc) {
        jwstrm_eprintf("jwstrm_open_ifstream: (%d)\n", rc);
        g_main_retval = -1;
        goto dtor1;
    }
/*

*/
    isp = jwstrm_strm_cast(ifsp, JWSTRM_TYPEID_IInputStream, __typeof__(*isp));
    JW_PANIC_IF(!ifsp);
/*
    rc = ifsp->vtbl_p->query_interface(
        ifsp,
        JWSTRM_TYPEID_IInputStream,
        (void**)&isp
    );
    JW_PANIC_IF(rc);
*/



    fmtp = jw_create_fmtbuf(&buf);
    if (!fmtp) {
        jwstrm_eprintf("jw_create_fmtbuf failed\n");
        g_main_retval = -1;
        goto dtor2;
    }

    char rdbuf[32] = {};
    jw_size_t len = 0UL;

    while (jwstrm_read(isp, rdbuf, sizeof(rdbuf), &len) == JWSTRM_OK && len) {
        fmtp->vtbl_p->fmt_print(fmtp, "{1:.{0}}", len, rdbuf);
    }

    fmt_print(stdout, "{1:.{0}}\n", buf.buf_length, buf.buf_data);
    fmt_print(stdout, "---- ROUND TWO ----\n");

    jwstrm_seek_rpos(isp, 0, SEEK_SET, nullptr);
    jw_dynbuf_reset(&buf);
    
    auto igtln_p = jwstrm_strm_cast(ifsp, JWSTRM_TYPEID_ITextCGetline, jwstrm_c_getline_iface_t);
    JW_PANIC_IF(!igtln_p);

    while (jwstrm_getline(igtln_p, &buf, '\n') > 0) {
        fmt_print(stdout, "{1:.{0}}", buf.buf_length, buf.buf_data);
    }

    fmtp->vtbl_p->destroy(fmtp);
dtor2:
    ifsp->vtbl_p->destroy(ifsp);
dtor1:
    jw_dynbuf_cleanup(&buf);
main_ret:
    return g_main_retval;
}