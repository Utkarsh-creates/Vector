Python API
==========

The package is imported as ``vector`` and is backed by a C++ extension built
with pybind11.

Top-level exports
-----------------

.. code-block:: python

   import vector

   vector.Collection
   vector.VectorRecord
   vector.SearchResult
   vector.Metric
   vector.import_csv
   vector.import_jsonl
   vector.import_npy
   vector.import_f32

The names above are the public top-level exports in v0.1.0. Full signatures,
parameter descriptions, exceptions, and return-value details should be
documented from the binding source before being treated as stable API docs.
