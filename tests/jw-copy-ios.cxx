#include <jwstrm/stream.hxx>
#include <fstream>
#include <jwcxx/buffer.hxx>
#include <jwcxx/array.hxx>
#include <jw/fileio.h>
#include <jw/panic.h>
#include "clock.h"
#include <jwstrm/logger.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        jwstrm::eprintf( 
            "Error: invalid argc (%d, expected 3)\n"
            "Usage: %s <src> <dest>\n",
            argc, argv[0]
        );
        return -1;
    }
    jw_log_info("argv: %s %s %s", argv[0], argv[1], argv[2]);

    std::filebuf ifsbuf, ofsbuf;
    ifsbuf.open(argv[1], std::ios::binary | std::ios::in);
    ofsbuf.open(argv[2], std::ios::binary | std::ios::out);
    JW_PANIC_IF(!ifsbuf.is_open());
    JW_PANIC_IF(!ofsbuf.is_open());

    std::istream ifstrm(&ifsbuf);
    std::ostream ofstrm(&ofsbuf);

    jw_logger_logfmt("rwloop");
    JW_CLOCK_START();
    jwcxx::array<char, 4096> buf = {};
    while (ifstrm.read(buf, sizeof(buf)) || ifstrm.gcount() > 0L) {
        ofstrm.write((char*)buf, ifstrm.gcount());
    }
    ofstrm.flush();

    JW_CLOCK_END();
    jwstrm::printf("time taken: %.9f seconds\n", jw_clock_elapsed_seconds());

    jwstrm::cout_of->flush();
    jwstrm::eprintf("Operation Exited Successfully >_<\n");
    jwstrm::cerr_of->flush();

    return 0;
}
