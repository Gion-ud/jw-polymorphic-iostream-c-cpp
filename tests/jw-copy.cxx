#include <jwstrm/stream.hxx>
#include <jwcxx/buffer.hxx>
#include <jwcxx/array.hxx>
#include <jw/fileio.h>
#include <jw/panic.h>
#include "clock.h"

int main(int argc, char *argv[]) {
    using jwstrm::IInputStream;
    using jwstrm::IOutputStream;
    using jwstrm::ITextInputStream;
    using jwstrm::ITextOutputStream;

    if (argc != 3) {
        jwstrm::strm_printf(
            jwstrm::cerr_txt, 
            "Error: invalid argc (%d, expected 3)\n"
            "Usage: %s <src> <dest>\n",
            argc, argv[0]
        );
        return -1;
    }

    jw_log_info("");
    jwstrm::stream_handle hifstrm, hofstrm;
    int rc = jwstrm_open_ifstream(argv[1], O_BINARY | O_RDONLY, &hifstrm);
    if (rc) {
        jwstrm::eprintf("jwstrm_open_ifstream failed: (%d)\n", rc);
        return -1;
    }

    jw_log_info("");
    rc = jwstrm_open_ofstream(argv[2], O_BINARY | O_RDWR | O_CREAT | O_TRUNC, &hofstrm);
    if (rc) {
        jwstrm::eprintf("jwstrm_open_ifstream failed: (%d)\n", rc);
        return -1;
    }

    auto *ifsp = jwstrm::strm_cast<IInputStream>(hifstrm);
    auto *ofsp = jwstrm::strm_cast<IOutputStream>(hofstrm);
    JW_PANIC_IF(!ifsp || !ofsp);
    JW_PANIC_IF(jwstrm::strm_cast<IInputStream>(hofstrm));
    JW_PANIC_IF(jwstrm::strm_cast<IOutputStream>(hifstrm));

    
    JW_CLOCK_START();

    jwcxx::array<unsigned char, 4096> buf = {};
    jw_ssize_t nread = 0UL;
    while ((nread = jwstrm::strm_read(ifsp, buf, sizeof(buf))) > 0L) {
        jw_ssize_t nwritten = jwstrm::strm_write(ofsp, buf, nread);
        if (nwritten != nread) {
            jwstrm::eprintf(
                "jwstrm::strm_write: expected (%zd) bytes written but (%zd) bytes were written\n",
                nread, nwritten
            );
            break;
        }
    }

    JW_CLOCK_END();

    jwstrm::printf("time taken: %.9f seconds\n", jw_clock_elapsed_seconds());

    jwstrm::cout_of->flush();
    jwstrm::eprintf("Operation Exited Successfully >_<\n");
    jwstrm::cerr_of->flush();

    return 0;
}
