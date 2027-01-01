#pragma once

#include <string.h>

#if 1
// temporary placement new operator overload (should be moved into its own file later)
inline void* operator new(size_t /*not_used*/, void* ptr) noexcept
{
    return ptr;
}
#endif

namespace shd {

template<typename ValueT, typename ErrorT>
struct Result
{

};

}
