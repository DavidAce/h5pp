#pragma once
#include <atomic>
#include <hdf5.h>

#if H5_VERSION_GE(1, 14, 0)
namespace h5pp::hid {
    template<typename, bool>
    class hid_base;
}

namespace h5pp {
    // A static h5pp handle created before HDF5 initializes can outlive the
    // library. At exit, HDF5 closes the handle's ID during shutdown. When
    // the destructor later calls H5Iis_valid to check the ID, it can crash.
    //
    // We use H5atclose to ask HDF5 to set a shared flag before it closes
    // any remaining IDs. The flag stays set after shutdown so destructors
    // can skip all HDF5 calls until h5pp acquires a new ID.
    class HDF5CloseTracker {
        template<typename, bool>
        friend class hid::hid_base;

        enum class LibraryState { untracked, open, closing };
        inline static constinit std::atomic<LibraryState> libraryState{LibraryState::untracked};

        // Threads can acquire handles concurrently. Relaxed atomic operations
        // suffice because the flag carries all the information we need. No
        // other data needs to become visible when a thread reads the flag.
        static void trackLibraryClose() noexcept {
            if(libraryState.load(std::memory_order_relaxed) == LibraryState::open) return;

            // H5close removes the callbacks. After reopening, the first valid
            // ID needs a new one. Skip this step during shutdown itself.
            hbool_t closing = false;
            if(H5is_library_terminating(&closing) < 0 or closing) return;

            // Only the thread that changes the state to open calls H5atclose.
            if(libraryState.exchange(LibraryState::open, std::memory_order_relaxed) == LibraryState::open) return;

            // H5atclose saves the function for the next shutdown. If it fails,
            // let the next handle try again.
            auto onClose = [](void *) { libraryState.store(LibraryState::closing, std::memory_order_relaxed); };
            if(H5atclose(onClose, nullptr) < 0) libraryState.store(LibraryState::untracked, std::memory_order_relaxed);
        }

        static bool isClosing() noexcept {
            return libraryState.load(std::memory_order_relaxed) == LibraryState::closing;
        }
    };
}
#endif
