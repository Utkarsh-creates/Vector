NumPy NPY import
================

The v0.1.0 NPY importer supports two-dimensional, C-order, little-endian
float32 arrays.

The importer rejects unsupported array layouts and dtypes, including
Fortran-order arrays and float16/float64 or big-endian data.

Python entry point: ``vector.import_npy``.
