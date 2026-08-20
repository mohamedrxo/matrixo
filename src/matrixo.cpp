#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>
#include <vector>
#include <stdexcept>

namespace py = pybind11;

class Matrixo {
private:
    size_t rows;
    size_t cols;
    std::vector<double> data; // Stores our matrix data flat in memory

public:
    // Constructor: Initializes a matrix with zeros
    Matrixo(size_t r, size_t c) : rows(r), cols(c), data(r * c, 0.0) {}

    // Get value at row, col
    double get(size_t r, size_t c) const {
        if (r >= rows || c >= cols) throw std::out_of_range("Index out of bounds");
        return data[r * cols + c];
    }

    // Set value at row, col
    void set(size_t r, size_t c, double value) {
        if (r >= rows || c >= cols) throw std::out_of_range("Index out of bounds");
        data[r * cols + c] = value;
    }

    // Multiply every element by a scalar (Example of C++ speed)
    void scale(double factor) {
        for (double &val : data) {
            val *= factor;
        }
    }

    // This MAGIC function shares raw memory with Python/NumPy without copying!
    py::buffer_info get_buffer_info() {
        return py::buffer_info(
            data.data(),                               // Pointer to raw data
            sizeof(double),                            // Size of one element
            py::format_descriptor<double>::format(),   // Data type format
            2,                                         // Number of dimensions
            { rows, cols },                            // Shape of the matrix
            { sizeof(double) * cols, sizeof(double) }  // Strides (byte steps)
        );
    }
};

// Bind our C++ class to the Python module named 'matrixo'
PYBIND11_MODULE(matrixo, m) {
    m.doc() = "Matrixo: A high-aura C++ matrix engine for Python";

    // WE ADDED py::buffer_protocol() RIGHT HERE:
    py::class_<Matrixo>(m, "Matrix", py::buffer_protocol())
        .def(py::init<size_t, size_t>(), py::arg("rows"), py::arg("cols"))
        .def("get", &Matrixo::get)
        .def("set", &Matrixo::set)
        .def("scale", &Matrixo::scale)
        // This links the Buffer Protocol so NumPy understands Matrixo natively
        .def_buffer(&Matrixo::get_buffer_info);
}