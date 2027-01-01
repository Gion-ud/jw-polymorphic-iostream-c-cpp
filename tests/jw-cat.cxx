#include <jwstrm/stream.hxx>
#include <jwcxx/buffer.hxx>
#include <jw/fileio.h>
#include <jw/panic.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        jwstrm::strm_printf(
            jwstrm::cerr_txt, 
            "Error: invalid argc (%d, expected %d)\n"
            "Usage: %s <filename>\n",
            argc, 2, argv[0]
        );
        return -1;
    }

    jwstrm::stream_handle hstrm;
    int rc = jwstrm_open_ifstream(argv[1], O_TEXT | O_RDONLY, &hstrm);
    if (rc) {
        jwstrm::eprintf("jwstrm_open_ifstream failed: (%d)\n", rc);
        return -1;
    }

    auto isp = jwstrm::strm_cast<jwstrm::ITextInputStream>(hstrm);
    JW_PANIC_IF(!isp);

    jwcxx::dynbuf line;
    while (isp->getline(&line, '\n') > 0) {
        if (*(line.end() - 1) == '\n') line.popc();
        jwstrm::strm_write(jwstrm::cout_of, line);
        jwstrm::strm_write(jwstrm::cout_of, "\n");
    }


    jwstrm::cout_of->flush();
    jwstrm::eprintf("Operation Exited Successfully >_<\n");
    jwstrm::cerr_of->flush();

    return 0;
}
