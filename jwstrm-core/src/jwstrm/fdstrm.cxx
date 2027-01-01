#define _JW_FILEIO_IMPL
#define _FILE_OFFSET_BITS 64
#include <jw/fileio.h>
#include <jwstrm/fdstrm.h>
#include <jwstrm/stream.h>
#include <new>

namespace jwstrm {

struct CFileDescStreamImpl final:
    public IObjectBase,
    public IInputStream,
    public IOutputStream
{
private:
    jw_file_desc_t  m_fd            = JW_INVAL_FILENO;
    bool            m_is_fd_owned   = false;

public:
    bool is_open() const noexcept { return (m_fd != JW_INVAL_FILENO); }

    CFileDescStreamImpl(const char *filename, int oflag) noexcept :
        m_fd(jw_open_file(filename, oflag)), m_is_fd_owned(true) {}

    CFileDescStreamImpl(jw_file_desc_t fd) noexcept :
        m_fd(fd), m_is_fd_owned(false) {}

    ~CFileDescStreamImpl() noexcept { 
        if (m_fd == JW_INVAL_FILENO) return;
        this->flush();
        this->sync();
        if (m_is_fd_owned && m_fd != JW_INVAL_FILENO)
            jw_close_file(m_fd);
    }

    // IObjectBase
    int destroy() noexcept override {
        ::delete static_cast<CFileDescStreamImpl*>(this);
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

        else
            return JWSTRM_ENOTSUP;

        return 0;
    }

    // IInputStream && IOutputStream
    int close() noexcept override {
        if (!m_is_fd_owned) return JWSTRM_ENOTSUP;
        if (m_fd != JW_INVAL_FILENO) {
            ::jw_close_file(m_fd);
            m_fd = JW_INVAL_FILENO;
        }
        return JWSTRM_OK;
    }

    int get_storage(
        streambuf **out_storage_pp
    ) noexcept override {
        (void)out_storage_pp;
        return JWSTRM_ENOTSUP;
    }

    // IInputStream
    int read(
        void       *dest_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
        jw_ssize_t nread = ::jw_read_full(m_fd, dest_p, count);
        if (nread < 0) return JWSTRM_EIO;
        if (out_count_p) *out_count_p = nread;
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
        return JWSTRM_OK;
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
        jw_ssize_t nread = ::jw_write_full(m_fd, src_p, count);
        if (nread < 0) return JWSTRM_EIO;
        if (out_count_p) *out_count_p = nread;
        return JWSTRM_OK;
    }

    int write_at(
        jw_uoff_t   uoffset,
        const void *src_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept override {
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
        jw_off_t _off = lseek(m_fd, offset, origin);
        if (_off < 0L) return JWSTRM_EINVAL;
        if (out_uoffset_p) *out_uoffset_p = _off;
        return JWSTRM_OK;
    }

    int truncate(
        jw_size_t   length,
        jw_size_t  *out_length_p
    ) noexcept override {
        if (ftruncate(m_fd, length) < 0) return JWSTRM_EIO;
        if (out_length_p) *out_length_p = length;
        return JWSTRM_OK;
    }

    int flush() noexcept override {
        return JWSTRM_OK;
    }

    int sync() noexcept override {
        return jw_fsync(m_fd);
    }

};

static CFileDescStreamImpl s_stdin_fdstrm(STDIN_FILENO);
static CFileDescStreamImpl s_stdout_fdstrm(STDOUT_FILENO);
static CFileDescStreamImpl s_stderr_fdstrm(STDERR_FILENO);

JW_EXTERN_C {
    JW_EXPORT istream_iface *jwstrm_g_stdin_fdstrm_p   = &s_stdin_fdstrm;
    JW_EXPORT ostream_iface *jwstrm_g_stdout_fdstrm_p  = &s_stdout_fdstrm;
    JW_EXPORT ostream_iface *jwstrm_g_stderr_fdstrm_p  = &s_stderr_fdstrm;
}

JW_EXTERN_C JW_EXPORT
int jwstrm_open_fdstrm(
    const char         *filename,
    int                 oflag,
    jwstrm_stream_t   **out_strm_pp
) JW_NOEXCEPT {
    if (!filename || !out_strm_pp) return JWSTRM_EINVAL;
    auto strm_p = ::new (std::nothrow) CFileDescStreamImpl(filename, oflag);
    if (!strm_p || !strm_p->is_open()) {
        ::delete strm_p;
        return JWSTRM_ENOMEM;
    }
    *out_strm_pp = strm_p;
    return JWSTRM_OK;
}

JW_EXTERN_C JW_EXPORT
int jwstrm_open_fdstrm_onfd(
    int                 fd,
    jwstrm_stream_t   **out_strm_pp
) JW_NOEXCEPT {
    if (!out_strm_pp) return JWSTRM_EINVAL;
    auto strm_p = ::new (std::nothrow) CFileDescStreamImpl(fd);
    if (!strm_p || !strm_p->is_open()) {
        ::delete strm_p;
        return JWSTRM_ENOMEM;
    }
    *out_strm_pp = strm_p;
    return JWSTRM_OK;
}

}
