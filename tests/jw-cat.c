#include <jwstrm/fstream.h>
#include <jw/fileio.h>
#include <jw/panic.h>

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
        jwstrm_write(jwstrm_stdout, buf, len, nullptr);
    }

    ifp->vtbl_p->destroy(ifp);

    return 0;
}