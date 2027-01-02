#include <jwstrm/stream.hxx>
#include <jwcxx/string.hxx>
#include <fmt/fmt-c.h>

int main() {    
    jwcxx::string s = "";
    auto cstrls = {
        "open", "close", "read", "write", "seek"
    };

    for (auto cstr : cstrls) {
        s.append_printf("\"%s\", ", cstr);
    }

    jwstrm::printf("%s\n", s.get_cstr());

    return 0;
}