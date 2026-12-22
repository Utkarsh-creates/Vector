
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/numpy.h>

#include "vector/core/collection.hpp"
#include "vector/core/vec_io.hpp"

namespace py = pybind11;


// --------------------------------------------------
// NumPy conversion
// --------------------------------------------------

std::vector<float> numpy_to_vector(
    py::array_t<float, py::array::c_style | py::array::forcecast> array
)
{
    if (array.ndim() != 1)
    {
        throw py::value_error(
            "Expected a 1-dimensional NumPy array."
        );
    }

    auto view = array.unchecked<1>();

    std::vector<float> values(
        static_cast<std::size_t>(view.shape(0))
    );

    for (py::ssize_t i = 0; i < view.shape(0); ++i)
    {
        values[static_cast<std::size_t>(i)] = view(i);
    }

    return values;
}


// --------------------------------------------------
// Import helper
// --------------------------------------------------

template <typename ImportFunction>
void run_import(
    ImportFunction importer,
    const std::string& filepath,
    vdb::collection& target
)
{
    std::string error;

    if (!importer(filepath, target, error))
    {
        throw std::runtime_error(error);
    }
}


// --------------------------------------------------
// Python module
// --------------------------------------------------

PYBIND11_MODULE(_vector, m)
{
    m.doc() = "Python bindings for VECTOR Core";


    // --------------------------------------------------
    // Metrics
    // --------------------------------------------------

    py::enum_<vdb::MetricType>(m, "Metric")
        .value("EUCLIDEAN", vdb::MetricType::EUCLIDEAN)
        .value("SQUARED_EUCLIDEAN", vdb::MetricType::SQUARED_EUCLIDEAN)
        .value("COSINE_SIMILARITY", vdb::MetricType::COSINE_SIMILARITY)
        .value("DOT_PRODUCT", vdb::MetricType::DOT_PRODUCT);


    // --------------------------------------------------
    // VectorRecord
    // --------------------------------------------------

    py::class_<vdb::VectorRecord>(m, "VectorRecord")
        .def_readonly("id", &vdb::VectorRecord::id)
        .def_readonly("values", &vdb::VectorRecord::values);


    // --------------------------------------------------
    // SearchResult
    // --------------------------------------------------

    py::class_<vdb::SearchResult>(m, "SearchResult")
        .def_readonly("id", &vdb::SearchResult::id)
        .def_readonly("distance", &vdb::SearchResult::distance);


    // --------------------------------------------------
    // Collection
    // --------------------------------------------------

    py::class_<vdb::collection>(m, "Collection")

        .def(
            py::init<std::size_t>(),
            py::arg("dimension")
        )

        // Automatic ID insertion.
        .def(
            "add",
            [](vdb::collection& self,
               py::array_t<float,
                   py::array::c_style | py::array::forcecast> embedding)
            {
                auto values = numpy_to_vector(embedding);

                return self.add(values);
            },
            py::arg("embedding")
        )

        // Externally supplied ID insertion.
        .def(
            "add",
            [](vdb::collection& self,
               py::array_t<float,
                   py::array::c_style | py::array::forcecast> embedding,
               std::uint64_t id)
            {
                auto values = numpy_to_vector(embedding);

                return self.add(values, id);
            },
            py::arg("embedding"),
            py::arg("id")
        )

        .def(
            "get",
            [](const vdb::collection& self, std::uint64_t id)
                -> std::optional<vdb::VectorRecord>
            {
                const auto* record = self.get(id);

                if (!record)
                    return std::nullopt;

                return *record;
            },
            py::arg("id")
        )

        .def(
            "remove",
            &vdb::collection::remove,
            py::arg("id")
        )

        .def(
            "search",
            [](const vdb::collection& self,
               py::array_t<float,
                   py::array::c_style | py::array::forcecast> query,
               std::size_t k,
               vdb::MetricType metric)
            {
                auto values = numpy_to_vector(query);

                return self.search(values, k, metric);
            },
            py::arg("query"),
            py::arg("k"),
            py::arg("metric")
        )

        .def_property_readonly(
            "dimension",
            &vdb::collection::get_dimension
        )

        .def_property_readonly(
            "size",
            &vdb::collection::size
        );


    // --------------------------------------------------
    // CSV Import
    // --------------------------------------------------

    m.def(
        "import_csv",
        [](const std::string& filepath,
           vdb::collection& target)
        {
            run_import(
                vdb::import_csv,
                filepath,
                target
            );
        },
        py::arg("filepath"),
        py::arg("collection")
    );


    // --------------------------------------------------
    // JSONL Import
    // --------------------------------------------------

    m.def(
        "import_jsonl",
        [](const std::string& filepath,
           vdb::collection& target)
        {
            run_import(
                vdb::import_jsonl,
                filepath,
                target
            );
        },
        py::arg("filepath"),
        py::arg("collection")
    );


    // --------------------------------------------------
    // NumPy Import
    // --------------------------------------------------

    m.def(
        "import_npy",
        [](const std::string& filepath,
           vdb::collection& target)
        {
            run_import(
                vdb::import_npy,
                filepath,
                target
            );
        },
        py::arg("filepath"),
        py::arg("collection")
    );


    // --------------------------------------------------
    // Raw F32 Import
    // --------------------------------------------------

    m.def(
        "import_f32",
        [](const std::string& filepath,
           vdb::collection& target)
        {
            run_import(
                vdb::import_f32,
                filepath,
                target
            );
        },
        py::arg("filepath"),
        py::arg("collection")
    );
}
