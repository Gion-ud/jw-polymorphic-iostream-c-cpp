#include <jwstrm/stream.hxx>
#include <jwcxx/io_cfile.hxx>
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

    jwcxx::CFileHandle hifs(fopen(argv[1], "rb"));
    if (!hifs) {
        jwstrm::eprintf("fopen: %s", strerror(errno));
        return errno;
    }

    jwcxx::CFileHandle hofs(fopen(argv[2], "wb"));
    if (!hofs) {
        jwstrm::eprintf("fopen: %s", strerror(errno));
        return errno;
    }

//  setvbuf(hifs.get(), nullptr, _IOFBF, 4096);
//  setvbuf(hofs.get(), nullptr, _IOFBF, 4096);


    JW_CLOCK_START();

    jwcxx::array<unsigned char, 4096> buf = {};
    jw_size_t nread = 0UL;
    while ((nread = fread(buf, 1, sizeof(buf), hifs.get())) > 0) {
        jw_size_t nwritten = fwrite(buf, 1, nread, hofs.get());
        if (nwritten != nread) {
            jwstrm::eprintf(
                "fwrite: expected (%zu) bytes but (%zu) written: %s",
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
