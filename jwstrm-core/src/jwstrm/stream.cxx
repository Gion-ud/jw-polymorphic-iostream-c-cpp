#include <jw/panic.h>
#include <jwstrm/stream.h>
#include "_bufstrm.hxx"

JW_DECL_INTERFACE(IBASE) {
    JW_IFACE_DTOR(IBASE)

    JW_IFACE_METHOD(close, int)
    JW_IFACE_METHOD(get_storage, int)
};

namespace jwstrm {

struct CStreamImpl final :
    public IObjectBase,
    public IInputStream,
    public IOutputStream,
    public ITextInputStream,
    public ITextOutputStream,
    public ITextCGetline
{
    streambuf  *m_sbufp = nullptr;

    CStreamImpl(streambuf *sbufp) noexcept :
        IObjectBase(),
        IInputStream(),
        IOutputStream(),
        ITextInputStream(),
        ITextOutputStream(),
        ITextCGetline(),
        m_sbufp(sbufp) {}

    ~CStreamImpl() = default;

    // IObjbase
    int destroy() noexcept override {
        ::delete static_cast<CStreamImpl*>(this);
        return JWSTRM_OK;
    }
    
    int query_interface(
        jw_typeid_t     type,
        void          **out_vobj_pp
    ) noexcept override {
        if (!out_vobj_pp) return JWSTRM_EINVAL;
    
        if (type == _JWSTRM_TYPEID_NAME(IObjectBase))
            *out_vobj_pp = static_cast<IObjectBase*>(this);
        
        else if (type == _JWSTRM_TYPEID_NAME(IInputStream))
            *out_vobj_pp = static_cast<IInputStream*>(this);
        
        else if (type == _JWSTRM_TYPEID_NAME(IOutputStream))
            *out_vobj_pp = static_cast<IOutputStream*>(this);

        else if (type == _JWSTRM_TYPEID_NAME(ITextInputStream))
            *out_vobj_pp = static_cast<ITextInputStream*>(this);

        else if (type == _JWSTRM_TYPEID_NAME(ITextOutputStream))
            *out_vobj_pp = static_cast<ITextOutputStream*>(this);

        else if (type == _JWSTRM_TYPEID_NAME(ITextCGetline))
            *out_vobj_pp = static_cast<ITextCGetline*>(this);

        else
            return JWSTRM_ENOTSUP;

        return 0;
    }

    // IInputStream && IOutputStream
    int close() noexcept override {
        return JWSTRM_ENOTSUP;
    }

    int get_storage(streambuf **out_storage_pp) noexcept override {
        if (!out_storage_pp) return JWSTRM_EINVAL;
        *out_storage_pp = m_sbufp;
        return JWSTRM_OK;
    }

    // IInputStream
    int read(
        void       *dest_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
        return _sbuf_rd::read(m_sbufp, dest_p, count, out_count_p);
    }

    int read_at(
        jw_uoff_t   uoffset,
        void       *dest_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
        return _sbuf_rd::read_at(m_sbufp, uoffset, dest_p, count, out_count_p);
    }

    int seek_rpos(
        jw_off_t    offset,
        int         origin,
        jw_uoff_t  *out_uoffset_p
    ) noexcept override {
        return _sbuf_rd::seek_rpos(m_sbufp, offset, origin, out_uoffset_p);
    }

    int _fill() noexcept override {
        return JWSTRM_ENOTSUP;
    }

    // IOutputStream
    int write(
        const void *src_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
        return _sbuf_wr::write(m_sbufp, src_p, count, out_count_p);
    }

    int write_at(
        jw_uoff_t   uoffset,
        const void *src_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
        return _sbuf_wr::write_at(m_sbufp, uoffset, src_p, count, out_count_p);
    }

    int seek_wpos(
        jw_off_t    offset,
        int         origin,
        jw_uoff_t  *out_uoffset_p
    ) noexcept override {
        return _sbuf_wr::seek_wpos(m_sbufp, offset, origin, out_uoffset_p);
    }

    int truncate(
        jw_size_t   length,
        jw_size_t  *out_length_p
    ) noexcept override {
        return _sbuf_wr::truncate(m_sbufp, length, out_length_p);
    }

    int flush() noexcept override {
        return _sbuf_wr::flush(m_sbufp);
    }

    int sync() noexcept override {
        return _sbuf_wr::sync(m_sbufp);
    }

    // ITextInputStream
    int peek(
        const char    **out_rembuf_pp,
        jw_size_t      *out_remlen_p
    ) noexcept override {
        return _sbuf_rdtxt::peek(m_sbufp, out_rembuf_pp, out_remlen_p);
    }

    int readln(
        char       *dest_p,
        jw_size_t   dest_len,
        int         delim_ch,
        jw_size_t  *out_count_p
    ) noexcept override {
        return _sbuf_rdtxt::readln(m_sbufp, dest_p, dest_len, delim_ch, out_count_p);
    }

    int getline(
        jwcxx::buffer  *dest_bufp,
        int             delim_ch
    ) noexcept override {
        return _sbuf_rdtxt::getline(m_sbufp, dest_bufp, delim_ch);
    }

    // ITextOutputStream
    int _strm_vprintf(
        const char *fmt,
        va_list     args
    ) noexcept override {
        return _sbuf_wrtxt::_vprintf(m_sbufp, fmt, args);
    }

    int strm_printf(
        const char *fmt,
        ...
    ) noexcept override {
        va_list args;
        va_start(args, fmt);
        int ret = this->_strm_vprintf(fmt, args);
        va_end(args);
        return ret;
    }

    // ITextCGetline
    int getline(
        jw_dynbuf_t    *dest_bufp,
        int             delim_ch
    ) noexcept override {
        return _sbuf_rdtxt::_jw_c_dynbuf_getline(m_sbufp, dest_bufp, delim_ch);
    }
};

JW_EXTERN_C JW_EXPORT int jwstrm_create_stream(
    streambuf          *sbuf_p,
    jwstrm::stream_t  **out_strm_pp
) JW_NOEXCEPT {
    if (!sbuf_p || !out_strm_pp) return JWSTRM_EINVAL;
    *out_strm_pp = ::new (std::nothrow) CStreamImpl(sbuf_p);
    return (!*out_strm_pp) ? JWSTRM_ENOMEM : JWSTRM_OK;
}

}

