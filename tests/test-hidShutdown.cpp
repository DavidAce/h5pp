#include <h5pp/h5pp.h>

// This destructor runs after HDF5's exit handler. Keep this test in its
// own process so no other test initializes HDF5 before main.
namespace {
    h5pp::hid::h5t cached;
}

int main() {
#if H5_VERSION_GE(1, 14, 0)
    static h5pp::hid::h5t delayed;
    cached = h5pp::type::getH5Type<double>();
    if(H5close() < 0) return 1;
    cached.close();

    // A new library session must still release ordinary handles.
    auto type = h5pp::type::getH5Type<int>();
    auto id   = type.value();
    type.close();
    if(H5Iis_valid(id) != 0) return 2;
    cached = h5pp::type::getH5Type<double>();
    delayed = cached;
#endif
    static auto local = h5pp::type::getH5Type<float>();
    return 0;
}
