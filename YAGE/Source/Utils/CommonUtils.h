#pragma once
#include <string>
#include <memory>
#include <cstdlib>
#ifdef __GNUG__
    #include <cxxabi.h>
#endif

namespace YAGE::Utils {
using std::string;
using std::shared_ptr;
using std::weak_ptr;

/*====-------------- Memory --------------====*/

template<typename T>
bool same(shared_ptr<T> sptr, weak_ptr<T> wptr) {
    return !wptr.owner_before(sptr) && !sptr.owner_before(wptr);
}

/*====-------------- RTTI --------------====*/

#ifdef __GNUG__
inline std::string demangle(const char* name) {
    int         status    = 0;
    char*       demangled = abi::__cxa_demangle(name, nullptr, nullptr, &status);
    std::string result    = (status == 0 && demangled) ? demangled : name;
    free(demangled);
    return result;
}
#else
inline std::string demangle(const char* name) {
    return name;
}
#endif

}  // namespace YAGE::Utils
