#include <h5pp/h5pp.h>
#include <stdexcept>
#include <string>
#include <vector>

int main() {
    unsigned major, minor, release;
    if(H5get_libversion(&major, &minor, &release) < 0) throw std::runtime_error("could not query HDF5 runtime version");
    if(major != H5_VERS_MAJOR || minor != H5_VERS_MINOR || release != H5_VERS_RELEASE)
        throw std::runtime_error(h5pp::format("HDF5 headers {}.{}.{} do not match runtime {}.{}.{}",
                                              H5_VERS_MAJOR, H5_VERS_MINOR, H5_VERS_RELEASE, major, minor, release));

    const std::vector<int> values = {1, 2, 3, 4};
    {
        h5pp::File file("h5pp-consumer.h5", h5pp::FileAccess::REPLACE);
        file.dataset("group/values").write(values);
        file.attribute("group/values", "unit").write(std::string("arb"));

        h5pp::DatasetCreateOptions options;
        options.h5Layout    = H5D_CHUNKED;
        options.compression = 1;
        file.dataset("compressed").create(values, options).write(values);

        h5pp::hid::h5t rowType = H5Tcreate(H5T_COMPOUND, sizeof(int));
        if(H5Tinsert(rowType, "value", 0, H5T_NATIVE_INT) < 0) throw std::runtime_error("could not create table row type");
        file.table("rows").create(rowType, "rows").write(values);
    }

    h5pp::File file("h5pp-consumer.h5", h5pp::FileAccess::READONLY);
    auto roundtrip = file.dataset("group/values").read<std::vector<int>>();
    auto unit      = file.attribute("group/values", "unit").read<std::string>();

    if(roundtrip != values) throw std::runtime_error("dataset roundtrip failed");
    if(unit != "arb") throw std::runtime_error("attribute roundtrip failed");

    auto compressed = file.dataset("compressed");
    if(compressed.getInfo().compression != 1) throw std::runtime_error("expected DEFLATE compression level 1");
    if(compressed.read<std::vector<int>>() != values) throw std::runtime_error("compressed dataset roundtrip failed");
    if(file.table("rows").read<std::vector<int>>() != values) throw std::runtime_error("table roundtrip failed");

    return 0;
}
