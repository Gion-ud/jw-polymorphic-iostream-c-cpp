#include <jwstrm/fstream.h>
#include <jw/fileio.h>
#include <jw/panic.h>
#include <fmt/fmt-c.h>

int fmt_vformat(char* buffer, size_t size, const char* fmt, const fmt_arg* args, size_t num_args);
int fmt_vprint(FILE* stream, const char* fmt, const fmt_arg* args, size_t num_args);

/*
#  define fmt_format(buffer, size, fmt, ...) \
    fmt_vformat((buffer), (size), FMT_FORMAT_ARGS((fmt), ##__VA_ARGS__))

#  define fmt_print(ctx, fmt, ...) \
    fmt_vprint((stream), FMT_FORMAT_ARGS((fmt), ##__VA_ARGS__))

*/

int main(int argc, char *argv[]) {
    if (argc != 2) {
        jwstrm_eprintf(
            "Error: invalid argc (%d)\n"
            "Usage: %s <filename>\n",
            argc, argv[0]
        );
        return -1;
    }

    jwstrm_stream_t *ifp = nullptr;
    int rc = jwstrm_open_ifstream(argv[1], O_TEXT | O_RDONLY, &ifp);

    if (rc) {
        jwstrm_eprintf("jwstrm_open_ifstream: (%d)\n", rc);
        return -1;
    }

    jwstrm_istream_iface_t *isp = nullptr;
    rc = ifp->vtbl_p->query_interface(
        ifp,
        JWSTRM_TYPEID_IInputStream,
        (void**)&isp
    );
    JW_PANIC_IF(rc);

    char buf[32] = {};
    jw_size_t len = 0UL;

    while (jwstrm_read(isp, buf, sizeof(buf), &len) == JWSTRM_OK && len) {
        //jwstrm_write(jwstrm_stdout, buf, len, nullptr);
        // fmt_print(stdout, "{:.{}}\n", str, len);
        fmt_print(stdout, "{1:.{0}}", len, buf);
    }

    ifp->vtbl_p->destroy(ifp);

    return 0;
}