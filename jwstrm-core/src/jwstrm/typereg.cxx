#include <jwstrm/stream_iface.h>
#include <jwobj/registry.hxx>

#define _JWSTRM_INIT_TYPEID(Type) \
    JW_EXTERN_C JW_EXPORT const jwcxx::type_id_t _JWSTRM_TYPEID_NAME(Type) = jw_typeid_of(Type);

namespace jwstrm {
    _JWSTRM_TYPE_LIST(_JWSTRM_INIT_TYPEID)
}

