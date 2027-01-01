#define _JW_FILEIO_IMPL
#include <jwstrm/stream.hxx>
#include <jwcxx/io_cfile.hxx>
#include <jwcxx/mmap.hxx>
#include <jwcxx/buffer.hxx>
#include <jwcxx/array.hxx>
#include <jw/fileio.h>
#include <jw/panic.h>
#include "clock.h"

int main(int argc, char *argv[]) {
    if (argc != 3) {
        jwstrm::eprintf( 
            "Error: invalid argc (%d, expected 3)\n"
            "Usage: %s <src> <dest>\n",
            argc, argv[0]
        );
        return -1;
    }

    jwcxx::FileDescHandle hifs(argv[1], O_BINARY | O_RDONLY);
    if (!hifs.is_open()) {
        jwstrm::eprintf("open: %s", strerror(errno));
        return errno;
    }

    jwcxx::FileDescHandle hofs(argv[2], O_BINARY | O_WRONLY | O_CREAT | O_TRUNC);
    if (!hofs.is_open()) {
        jwstrm::eprintf("open: %s", strerror(errno));
        return errno;
    }

//  setvbuf(hifs.get(), nullptr, _IOFBF, 4096);
//  setvbuf(hofs.get(), nullptr, _IOFBF, 4096);


    JW_CLOCK_START();

    jwcxx::array<unsigned char, 4096> buf = {};
    jw_ssize_t nread = 0UL;
    while ((nread = jw_read_full(hifs.get(), buf, sizeof(buf))) > 0) {
        jw_ssize_t nwritten = jw_write_full(hofs.get(), buf, nread);
        if (nwritten != nread) {
            jwstrm::eprintf(
                "write: expected (%zd) bytes but (%zd) written: %s",
                nread, nwritten,
                strerror(errno)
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
