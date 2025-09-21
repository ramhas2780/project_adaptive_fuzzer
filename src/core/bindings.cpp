#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include "shared_memory_manager.h"

namespace py = pybind11;

PYBIND11_MODULE(fuzzer_core, m) {
    py::class_<SharedMemoryManager>(m, "SharedMemoryManager")
        .def(py::init<const std::string&, size_t>())
        .def("write", &SharedMemoryManager::write)
        .def("read", &SharedMemoryManager::read)
        .def("remove", &SharedMemoryManager::remove);
}