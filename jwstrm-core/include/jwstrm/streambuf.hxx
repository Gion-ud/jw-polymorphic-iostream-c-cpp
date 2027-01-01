#pragma once

#include <jwstrm/types.h>
#include <jwcxx/bufview.hxx>

namespace jwstrm {

struct streambuf : protected jw_strmbuf_t {
    using view = jw_strmbuf_view_t;
//  typedef bool (*sbuf_trunc_fn)(jw_strmbuf_t *, jw_uoff_t);
protected:
    streambuf() noexcept : jw_strmbuf_t() {}
public:
    virtual ~streambuf() noexcept = default;
    virtual bool wrbuf_trunc(jw_uoff_t length) noexcept = 0;

    streambuf(const streambuf &) = delete;
    streambuf &operator=(const streambuf &) = delete;

    jw_strmbuf_t *_get_storage() noexcept { return this; }

    jw_char *wbase() noexcept { return this->sb_wbase_p; }
    jw_char *wpos() noexcept { return this->sb_wpos_p; }
    jw_char *wend() noexcept { return this->sb_wend_p; }
    const jw_char *wbase() const noexcept { return this->sb_wbase_p; }
    const jw_char *wpos() const noexcept { return this->sb_wpos_p; }
    const jw_char *wend() const noexcept { return this->sb_wend_p; }
    const jw_char *rbase() const noexcept { return this->sb_rbase_p; }
    const jw_char *rpos() const noexcept { return this->sb_rpos_p; }
    const jw_char *rend() const noexcept { return this->sb_rend_p; }

    void set_wrbuf(
        jw_char    *base_p,
        jw_char    *pos_p,
        jw_char    *end_p
    ) noexcept {
        this->sb_wbase_p    = base_p;
        this->sb_wpos_p     = pos_p;
        this->sb_wend_p     = end_p;
    }
    void set_rdbuf(
        const jw_char  *base_p,
        const jw_char  *pos_p,
        const jw_char  *end_p
    ) noexcept {
        this->sb_rbase_p    = base_p;
        this->sb_rpos_p     = pos_p;
        this->sb_rend_p     = end_p;
    }

    bool get_view(jw_strmbuf_view_t *out_sbv_p) noexcept {
        if (!out_sbv_p) return false;
        out_sbv_p->sb_wbufp = this->wbase();
        out_sbv_p->sb_wpos  = this->wpos() - this->wbase();
        out_sbv_p->sb_wlen  = this->wend() - this->wbase();
        out_sbv_p->sb_rbufp = this->rbase();
        out_sbv_p->sb_rpos  = this->rpos() - this->rbase();
        out_sbv_p->sb_rlen  = this->rend() - this->rbase();
        return true;
    }
};


struct JW_EXPORT fixed_streambuf : public streambuf {
public:
    fixed_streambuf() noexcept;
    fixed_streambuf(jw_char *bufp, jw_size_t bufsz) noexcept;
    fixed_streambuf(const jw_char *bufp, jw_size_t bufsz) noexcept;
    fixed_streambuf(const fixed_streambuf &) = delete;
    fixed_streambuf &operator=(const fixed_streambuf &) = delete;

    ~fixed_streambuf() noexcept override;
    bool wrbuf_trunc(jw_uoff_t length) noexcept override;
};


struct JW_EXPORT dyn_streambuf : public streambuf {
private:
    jw_char    *m_bufp      = nullptr;
    jw_size_t   m_buflen    = 0UL;
    jw_size_t   m_bufsz     = 0UL;
public:
    dyn_streambuf() noexcept;
    dyn_streambuf(const jw_char *bufp, jw_size_t bufsz) noexcept;
    dyn_streambuf(const dyn_streambuf &) = delete;
    dyn_streambuf &operator=(const dyn_streambuf &) = delete;

    ~dyn_streambuf() noexcept override;
    bool wrbuf_trunc(jw_uoff_t length) noexcept override;
};


struct JW_EXPORT mmap_streambuf : public streambuf {
private:
    void   *m_addr  = nullptr;
    size_t  m_size  = 0UL;
public:
    bool is_open() const noexcept { return (!!m_addr); }

    mmap_streambuf(
        jw_size_t   size,
        int         prot,
        int         flags,
        int         fd
    ) noexcept;
    mmap_streambuf(const dyn_streambuf &) = delete;
    mmap_streambuf &operator=(const mmap_streambuf &) = delete;

    ~mmap_streambuf() noexcept override;
    bool wrbuf_trunc(jw_uoff_t length) noexcept override;
};

}
