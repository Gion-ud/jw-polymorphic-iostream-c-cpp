#include <jwstrm/stream.hxx>
#include <jwstrm/streambuf.hxx>
#include <jwcxx/buffer.hxx>
#include <jwcxx/string.hxx>
#include <jwcxx/array.hxx>
#include <jw/fileio.h>
#include <jw/panic.h>
#include <jwstrm/logger.h>

int main(int argc, char *argv[]) {
    using jwstrm::IInputStream;
    using jwstrm::IOutputStream;
    using jwstrm::ITextInputStream;
    using jwstrm::ITextOutputStream;

    if (argc != 2) {
        jwstrm::strm_printf(
            jwstrm::cerr_txt, 
            "Error: invalid argc (%d, expected 2)\n"
            "Usage: %s <src>\n",
            argc, argv[0]
        );
        return -1;
    }

    jwstrm::stream_handle hifstrm, hstrm;
    int rc = jwstrm_open_ifstream(argv[1], O_BINARY | O_RDONLY, &hifstrm);
    if (rc) {
        jwstrm::eprintf("jwstrm_open_ifstream failed: (%d)\n", rc);
        return -1;
    }

    jwstrm::dyn_streambuf sbuf;
    rc = jwstrm_create_stream(&sbuf, &hstrm);
    if (rc) {
        jwstrm::eprintf("jwstrm_create_stream failed: (%d)\n", rc);
        return -1;
    }


    auto *ifsp = jwstrm::strm_cast<IInputStream>(hifstrm);
    auto *osp = jwstrm::strm_cast<IOutputStream>(hstrm);
    auto *isp = jwstrm::strm_cast<IInputStream>(hstrm);
    auto *txtisp = jwstrm::strm_cast<ITextInputStream>(hstrm);

    JW_PANIC_IF(!ifsp || !osp || !isp || !txtisp);

    jw_off_t iflen = jwstrm::strm_length(ifsp);
    JW_PANIC_IF(iflen < 0L);

    jw_log_info("file length: %zd", iflen);
    sbuf.wrbuf_trunc(iflen);

    jwcxx::array<unsigned char, 4096> buf = {};
    jw_ssize_t nread = 0UL;
    while ((nread = jwstrm::strm_read(ifsp, buf, sizeof(buf))) > 0L) {
        //jw_ssize_t nwritten = jwstrm::strm_write(osp, buf, nread);

        jw_size_t nwritten = 0UL;
        rc = osp->write(buf, nread, &nwritten);
        if ((jw_ssize_t)nwritten != nread) {
            jw_log_trace();
            jwstrm::eprintf(
                "jwstrm::strm_write: expected (%zd) bytes written but (%zd) bytes were written: (%d)\n",
                nread, (jw_ssize_t)nwritten, rc
            );
            break;
        }
    }

    isp->seek_rpos(0, SEEK_SET, nullptr);
    while ((nread = jwstrm::strm_read(isp, buf, sizeof(buf))) > 0L) {
        jwstrm::strm_write(jwstrm::cout_of, buf, nread);
    }

    jwstrm::cout_txt->strm_printf("\n\n---------ROUNDTWO---------\n");
    isp->seek_rpos(0, SEEK_SET, nullptr);
    while ((nread = jwstrm::strm_read(isp, buf, sizeof(buf))) > 0L) {
        jwstrm::strm_write(jwstrm::cout_of, buf, nread);
    }

    jwstrm::cout_txt->strm_printf("\n\n---------ROUNDTHREE---------\n");
    jwstrm::cout_of->flush();
    isp->seek_rpos(0, SEEK_SET, nullptr);

    jwcxx::string_view str = {};
    bool res = jwstrm::strm_peek(txtisp, &str);
    JW_PANIC_IF(!res);

    JW_PANIC_IF(iflen != jwstrm::strm_length(osp));
    JW_PANIC_IF(iflen != jwstrm::strm_length(isp));

    jwstrm::printf("%.*s", (int)str.length(), str.data());

    jwstrm::printf("\n");

    jwstrm::cout_of->flush();
    jwstrm::eprintf("Operation Exited Successfully >_<\n");
    jwstrm::cerr_of->flush();

    return 0;
}
