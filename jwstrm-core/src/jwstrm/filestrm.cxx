#define _JW_FILEIO_IMPL
#define _FILE_OFFSET_BITS 64
#include <jw/fileio.h>
#include <jw/array.h>
#include <jwstrm/fstream.h>
#include <jwcxx/buffer.hxx>
#include <jw/buffer.h>

namespace jwstrm {

struct CInputFileStreamImpl final : 
    public IObjectBase,
    public IInputStream,
    public ITextInputStream,
    public ITextCGetline
{
    jw_char        *m_bufp      = nullptr;
    jw_size_t       m_bufpos    = 0UL;
    jw_size_t       m_buflen    = 0UL;
    jw_size_t       m_bufsz     = 0UL;
    jw_file_desc_t  m_fd        = JW_INVAL_FILENO;

    static constexpr size_t BUFSIZE = 4096UL;
    bool is_open() const noexcept { return (m_fd != JW_INVAL_FILENO && m_bufp); }

    CInputFileStreamImpl(const char *filename, int oflag) noexcept :
        m_fd(jw_open_file(filename, oflag))
    {
        if (m_fd == JW_INVAL_FILENO) return;
        m_bufp = jw_array_new(jw_char, BUFSIZE);
        if (!m_bufp) return;
        m_bufsz = BUFSIZE;
    }

    CInputFileStreamImpl(jw_file_desc_t fd) noexcept : m_fd(::dup(fd)) {
        if (m_fd == JW_INVAL_FILENO) return;
        m_bufp = jw_array_new(jw_char, BUFSIZE);
        if (!m_bufp) return;
        m_bufsz = BUFSIZE;
    }

    ~CInputFileStreamImpl() noexcept {
        if (m_fd != JW_INVAL_FILENO)
            jw_close_file(m_fd);

        jw_array_free(m_bufp, m_bufsz);
    }

    // IObjectBase
    int destroy() noexcept override {
        ::delete static_cast<CInputFileStreamImpl*>(this);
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
        
        else if (type == _JWSTRM_TYPEID_NAME(ITextInputStream))
            *out_vobj_pp = static_cast<ITextInputStream*>(this);

        else if (type == _JWSTRM_TYPEID_NAME(ITextCGetline))
            *out_vobj_pp = static_cast<ITextCGetline*>(this);

        else
            return JWSTRM_ENOTSUP;

        return 0;
    }

    // IInputStream
    int close() noexcept override {
        int rc = JWSTRM_OK;
        if (m_fd != JW_INVAL_FILENO) {
            if (jw_close_file(m_fd))
                rc = JWSTRM_EIO;

            m_fd = JW_INVAL_FILENO;
        }
        return rc;
    }

    int get_storage(streambuf **out_storage_pp) noexcept override {
        (void)out_storage_pp;
        return JWSTRM_ENOTSUP;
    }

    int read(
        void       *dest_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
        jw_size_t _nread_total = 0UL;
        auto *_dest_p = (jw_char*)dest_p;
    
        while (_nread_total < count) {
            if (m_bufpos == m_buflen) {
                if (this->_fill() < 0) return JWSTRM_EIO;
                if (!m_buflen) break;
            }
    
            jw_size_t _nread_rem = count - _nread_total;
            jw_size_t _navail = m_buflen - m_bufpos;
            jw_size_t _ncopy = (_nread_rem > _navail) ? _navail : _nread_rem;

            memcpy(_dest_p + _nread_total, m_bufp + m_bufpos, _ncopy);
            m_bufpos += _ncopy;
            _nread_total += _ncopy;
        }

        if (out_count_p) *out_count_p = _nread_total;
        return JWSTRM_OK;
    }

    int read_at(
        jw_uoff_t   uoffset,
        void       *dest_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
        jw_off_t _fpos = lseek(m_fd, 0, SEEK_CUR);
        if (lseek(m_fd, uoffset, SEEK_SET) != (jw_off_t)uoffset)
            return JWSTRM_EINVAL;

        jw_ssize_t nread = ::jw_read_full(m_fd, dest_p, count);
        lseek(m_fd, _fpos, SEEK_SET);
        if (nread < 0L) return JWSTRM_EIO;
        if (out_count_p) *out_count_p = nread;
        return JWSTRM_OK;
    }

    int seek_rpos(
        jw_off_t    offset,
        int         origin,
        jw_uoff_t  *out_uoffset_p
    ) noexcept override {
        jw_off_t _off = lseek(m_fd, offset, origin);
        if (_off < 0L) return JWSTRM_EINVAL;
        if (out_uoffset_p) *out_uoffset_p = _off;

        m_bufpos = 0UL;
        m_buflen = 0UL;
        return JWSTRM_OK;
    }

    int _fill() noexcept override {
        m_bufpos = 0UL;
        m_buflen = 0UL;
        jw_ssize_t _nread = 0L;

        do {
            _nread = ::read(m_fd, m_bufp, m_bufsz);
        } while (_nread < 0L && errno == EINTR);
 
        if (_nread < 0) return JWSTRM_EIO;
        m_buflen = (jw_size_t)_nread;
        return 0;
    }

    // ITextInputStream
    int peek(
        const char    **out_rembuf_pp,
        jw_size_t      *out_remlen_p
    ) noexcept override {
        if (!out_rembuf_pp || !out_remlen_p)
            return JWSTRM_EINVAL;

        *out_rembuf_pp = m_bufp + m_bufpos;
        *out_remlen_p = m_buflen - m_bufpos;

        return JWSTRM_ENOTSUP;
    }

    int readln(
        char       *dest_p,
        jw_size_t   dest_len,
        int         delim_ch,
        jw_size_t  *out_count_p
    ) noexcept override {
        if (!dest_p || !dest_len) return JWSTRM_EINVAL;       

        jw_size_t _nread_total = 0UL;
        while (_nread_total < dest_len - 1) {
            if (m_bufpos == m_buflen) {
                if (this->_fill() < 0) return JWSTRM_EIO;
                if (!m_buflen) break;
            }

            jw_size_t _navail = m_buflen - m_bufpos;
            jw_size_t _nread_rem = (dest_len - 1) - _nread_total;

            auto *_delim_p =
                (jw_char *)memchr(m_bufp + m_bufpos, delim_ch, _navail);

            if (_delim_p) {
                jw_uoff_t _delim_off = (jw_uoff_t)(_delim_p - (m_bufp + m_bufpos));
                jw_size_t _ncopy =
                    (_delim_off + 1 > _nread_rem) ? _nread_rem : _delim_off + 1;
    
                memcpy(dest_p + _nread_total, m_bufp + m_bufpos, _ncopy);
    
                _nread_total += _ncopy;
                m_bufpos += _ncopy;
                break;
            } else {
                jw_size_t _ncopy = (_navail > _nread_rem) ? _nread_rem : _navail;
                memcpy(dest_p + _nread_total, m_bufp + m_bufpos, _ncopy);
        
                _nread_total += _ncopy;
                m_bufpos += _ncopy;
            }
        }

        dest_p[_nread_total] = '\0';
        if (out_count_p) *out_count_p = _nread_total;
        return JWSTRM_OK;
    }

    int getline(
        jwcxx::buffer  *dest_bufp,
        int             delim_ch
    ) noexcept override {
        if (!dest_bufp) return -JWSTRM_EINVAL;
        dest_bufp->reset();

        jw_size_t _nread_total = 0UL;
        while (true) {
            if (m_bufpos == m_buflen) {
                if (this->_fill() < 0) return -JWSTRM_EIO;
                if (!m_buflen) break;
            }

            jw_size_t _navail = m_buflen - m_bufpos;
            auto *_delim_p =
                (jw_char *)memchr(m_bufp + m_bufpos, delim_ch, _navail);

            if (_delim_p) {
                jw_uoff_t _delim_off = (jw_uoff_t)(_delim_p - (m_bufp + m_bufpos));
                jw_size_t _ncopy = _delim_off + 1;
        
                if (!dest_bufp->truncate(_nread_total + _ncopy))
                    return -JWSTRM_ENOMEM;

                memcpy(
                    dest_bufp->data() + _nread_total,
                    m_bufp + m_bufpos,
                    _ncopy
                );

                _nread_total += _ncopy;
                m_bufpos += _ncopy;
                break;
            } else {
                if (!dest_bufp->truncate(_nread_total + _navail))
                    return -JWSTRM_ENOMEM;

                memcpy(
                    dest_bufp->data() + _nread_total,
                    m_bufp + m_bufpos,
                    _navail
                );

                _nread_total += _navail;
                m_bufpos += _navail;
            }
        }

        return (int)_nread_total;
    }

    // ITextCGetline
    int getline(
        jw_dynbuf_t    *dest_bufp,
        int             delim_ch
    ) noexcept override {
        if (!dest_bufp) return -JWSTRM_EINVAL;
        dest_bufp->buf_length = 0UL;

        jw_size_t _nread_total = 0UL;
        while (true) {
            if (m_bufpos == m_buflen) {
                if (this->_fill() < 0) return -JWSTRM_EIO;
                if (!m_buflen) break;
            }

            jw_size_t _navail = m_buflen - m_bufpos;
            auto *_delim_p =
                (jw_char *)memchr(m_bufp + m_bufpos, delim_ch, _navail);

            if (_delim_p) {
                jw_uoff_t _delim_off = (jw_uoff_t)(_delim_p - (m_bufp + m_bufpos));
                jw_size_t _ncopy = _delim_off + 1;
        
                if (jw_dynbuf_truncate(dest_bufp, _nread_total + _ncopy))
                    return -JWSTRM_ENOMEM;

                memcpy(
                    dest_bufp->buf_data + _nread_total,
                    m_bufp + m_bufpos,
                    _ncopy
                );

                _nread_total += _ncopy;
                m_bufpos += _ncopy;
                break;
            } else {
                if (jw_dynbuf_truncate(dest_bufp, _nread_total + _navail))
                    return -JWSTRM_ENOMEM;

                memcpy(
                    dest_bufp->buf_data + _nread_total,
                    m_bufp + m_bufpos,
                    _navail
                );

                _nread_total += _navail;
                m_bufpos += _navail;
            }
        }

        return (int)_nread_total;
    }
};

struct COutputFileStreamImpl final :
    public IObjectBase,
    public IOutputStream,
    public ITextOutputStream
{
    jw_char        *m_bufp      = nullptr;
    jw_size_t       m_buflen    = 0UL;
    jw_size_t       m_bufsz     = 0UL;
    jw_file_desc_t  m_fd        = JW_INVAL_FILENO;
    jwcxx::dynbuf   m_fmtbuf    = {};

    static constexpr size_t BUFSIZE = 4096UL;
    bool is_open() const noexcept { return (m_fd != JW_INVAL_FILENO && m_bufp); }

    COutputFileStreamImpl(const char *filename, int oflag) noexcept :
        m_fd(jw_open_file(filename, oflag))
    {
        if (m_fd == JW_INVAL_FILENO) return;
        m_bufp = jw_array_new(jw_char, BUFSIZE);
        if (!m_bufp) return;
        m_bufsz = BUFSIZE;
    }

    COutputFileStreamImpl(jw_file_desc_t fd) noexcept : m_fd(::dup(fd)) {
        if (m_fd == JW_INVAL_FILENO) return;
        m_bufp = jw_array_new(jw_char, BUFSIZE);
        if (!m_bufp) return;
        m_bufsz = BUFSIZE;
    }

    ~COutputFileStreamImpl() noexcept {
        this->flush();
        this->sync();
        if (m_fd != JW_INVAL_FILENO)
            jw_close_file(m_fd);

        jw_array_free(m_bufp, m_bufsz);
    }
  
    // IObjectBase
    int destroy() noexcept override {
        ::delete static_cast<COutputFileStreamImpl*>(this);
        return JWSTRM_OK;
    }

    int query_interface(
        jw_typeid_t     type,
        void          **out_vobj_pp
    ) noexcept override {
        if (!out_vobj_pp) return JWSTRM_EINVAL;
    
        if (type == _JWSTRM_TYPEID_NAME(IObjectBase))
            *out_vobj_pp = static_cast<IObjectBase*>(this);
        
        else if (type == _JWSTRM_TYPEID_NAME(IOutputStream))
            *out_vobj_pp = static_cast<IOutputStream*>(this);
        
        else if (type == _JWSTRM_TYPEID_NAME(ITextOutputStream))
            *out_vobj_pp = static_cast<ITextOutputStream*>(this);

        else
            return JWSTRM_ENOTSUP;

        return 0;
    }

    // IOutputStream
    int close() noexcept override {
        int rc = JWSTRM_OK;
        if (m_fd != JW_INVAL_FILENO) {
            if (this->flush() || jw_close_file(m_fd))
                rc = JWSTRM_EIO;

            m_fd = JW_INVAL_FILENO;
        }
        return rc;
    }

    int get_storage(streambuf **out_storage_pp) noexcept override {
        (void)out_storage_pp;
        return JWSTRM_ENOTSUP;
    }

    bool _flush() noexcept {
        jw_ssize_t _nwritten = ::jw_write_full(m_fd, m_bufp, m_buflen);
        if (_nwritten < 0) return false;
        m_buflen -=_nwritten;
        return true;
    }

    void _reset_buf() noexcept {
        m_buflen = 0UL;
    }

    // IOutputStream
    int write(
        const void *src_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
        auto *_src_p = (const char *)src_p;

        jw_size_t _nwritten = 0UL;
        while (_nwritten < count) {
            if (m_buflen == m_bufsz) {
                if (!this->_flush() || m_buflen)
                    return JWSTRM_EIO;
            }

            jw_size_t _nbytes_rem = count - _nwritten;
            jw_size_t _navail = m_bufsz - m_buflen;
            jw_size_t _ncopy = (_nbytes_rem > _navail) ? _navail : _nbytes_rem;

            memcpy(m_bufp + m_buflen, _src_p + _nwritten, _ncopy);
            _nwritten += _ncopy;
            m_buflen += _ncopy;
        }

        if (out_count_p) *out_count_p = _nwritten;
        return JWSTRM_OK;
    }

    int write_at(
        jw_uoff_t   uoffset,
        const void *src_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
        if (!this->_flush()) return JWSTRM_EIO;

        jw_off_t _fpos = lseek(m_fd, 0, SEEK_CUR);
        if (lseek(m_fd, uoffset, SEEK_SET) != (jw_off_t)uoffset)
            return JWSTRM_EINVAL;

        jw_ssize_t nread = ::jw_write_full(m_fd, src_p, count);
        lseek(m_fd, _fpos, SEEK_SET);
        if (nread < 0L) return JWSTRM_EIO;
        if (out_count_p) *out_count_p = nread;
        return JWSTRM_OK;
    }

    int seek_wpos(
        jw_off_t    offset,
        int         origin,
        jw_uoff_t  *out_uoffset_p
    ) noexcept override {
        if (!this->_flush()) return JWSTRM_EIO;
        jw_off_t _off = lseek(m_fd, offset, origin);
        if (_off < 0L) return JWSTRM_EINVAL;
        if (out_uoffset_p) *out_uoffset_p = _off;
        return JWSTRM_OK;
    }

    int truncate(
        jw_size_t   length,
        jw_size_t  *out_length_p
    ) noexcept override {
        if (!this->_flush()) return JWSTRM_EIO;
        if (ftruncate(m_fd, length) < 0) return JWSTRM_EIO;
        if (out_length_p) *out_length_p = length;
        return JWSTRM_OK;
    }

    int flush() noexcept override {
        return (!this->_flush()) ? JWSTRM_EIO : JWSTRM_OK;
    }

    int sync() noexcept override {
        return jw_fsync(m_fd);
    }

    // ITextOutputStream
    int _strm_vprintf(
        const char *fmt,
        va_list     args
    ) noexcept override {
        m_fmtbuf.reset();
        int ret = m_fmtbuf._buf_vprintf(fmt, args);
        if (ret < 0) return -1;

        jw_size_t nwritten = 0UL;
        ret = this->write(m_fmtbuf.data(), ret, &nwritten);
        if (ret) return -1;

        return (int)nwritten;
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
};

static CInputFileStreamImpl     s_stdin_ifstrm(STDIN_FILENO);
static COutputFileStreamImpl    s_stdout_ofstrm(STDOUT_FILENO);
static COutputFileStreamImpl    s_stderr_ofstrm(STDERR_FILENO);

JW_EXTERN_C {
    JW_EXPORT IInputStream     *jwstrm_g_stdin_ifstrm_p     = &s_stdin_ifstrm;
    JW_EXPORT IOutputStream    *jwstrm_g_stdout_ofstrm_p    = &s_stdout_ofstrm;
    JW_EXPORT IOutputStream    *jwstrm_g_stderr_ofstrm_p    = &s_stderr_ofstrm;

    JW_EXPORT ITextInputStream     *jwstrm_g_stdin_txtstrm_p    = &s_stdin_ifstrm;
    JW_EXPORT ITextOutputStream    *jwstrm_g_stdout_txtstrm_p   = &s_stdout_ofstrm;
    JW_EXPORT ITextOutputStream    *jwstrm_g_stderr_txtstrm_p   = &s_stderr_ofstrm;
}

JW_EXTERN_C JW_EXPORT
int jwstrm_open_ifstream(
    const char *filename,
    int         oflag,
    stream_t  **out_strm_pp
) JW_NOEXCEPT {
    if (!filename || !out_strm_pp) return JWSTRM_EINVAL;
    auto strm_p = ::new (std::nothrow) CInputFileStreamImpl(filename, oflag);
    if (!strm_p || !strm_p->is_open()) {
        ::delete strm_p;
        return JWSTRM_ERR;
    }
    *out_strm_pp = strm_p;
    return JWSTRM_OK;
}

JW_EXTERN_C JW_EXPORT
int jwstrm_open_ifstream_fd(
    jw_file_desc_t      fd,
    stream_t          **out_strm_pp
) JW_NOEXCEPT {
    if (!out_strm_pp) return JWSTRM_EINVAL;
    auto strm_p = ::new (std::nothrow) CInputFileStreamImpl(fd);
    if (!strm_p || !strm_p->is_open()) {
        ::delete strm_p;
        return JWSTRM_ERR;
    }
    *out_strm_pp = strm_p;
    return JWSTRM_OK;
}

JW_EXTERN_C JW_EXPORT
int jwstrm_open_ofstream(
    const char     *filename,
    int             oflag,
    stream_t      **out_strm_pp
) JW_NOEXCEPT {
    if (!filename || !out_strm_pp) return JWSTRM_EINVAL;
    auto strm_p = ::new (std::nothrow) COutputFileStreamImpl(filename, oflag);
    if (!strm_p || !strm_p->is_open()) {
        ::delete strm_p;
        return JWSTRM_ERR;
    }
    *out_strm_pp = strm_p;
    return JWSTRM_OK;
}

JW_EXTERN_C JW_EXPORT
int jwstrm_open_ofstream_fd(
    jw_file_desc_t      fd,
    stream_t          **out_strm_pp
) JW_NOEXCEPT {
    if (!out_strm_pp) return JWSTRM_EINVAL;
    auto strm_p = ::new (std::nothrow) COutputFileStreamImpl(fd);
    if (!strm_p || !strm_p->is_open()) {
        ::delete strm_p;
        return JWSTRM_ERR;
    }
    *out_strm_pp = strm_p;
    return JWSTRM_OK;
}


}